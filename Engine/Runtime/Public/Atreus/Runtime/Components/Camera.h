#pragma once

#include "Atreus/Log.h"
#include "Atreus/Math.h"
#include "Atreus/Runtime/Component.h"
#include "Atreus/Runtime/Components/Transform.h"
#include "Atreus/Runtime/GameObject.h"
#include "Atreus/Types.h"

class Camera : public Component
{
public:
  Camera(Vec2 dimensions, f32 zoom)
      : dimensions(dimensions), zoom(zoom), previous_dimensions(dimensions), previous_zoom(zoom)
  {
  }

  void start() override
  {
    transform = owner->get_component<Transform>();
    ATR_ASSERT(transform != nullptr, "Camera requires a Transform");
  }

  void update(const ApplicationContext &context) override
  {
    previous_dimensions = dimensions;
    previous_zoom       = zoom;
  }

  Camera2D interpolate(f32 alpha)
  {
    f32       interpolated_zoom       = lerp(previous_zoom, zoom, alpha);
    Transform interpolated_transform  = transform->interpolate(alpha);
    Vec2      interpolated_dimensions = Vec2{
        lerp(previous_dimensions.x, dimensions.x, alpha),
        lerp(previous_dimensions.y, dimensions.y, alpha)
    };

    Vec2 view_size = Vec2{
        interpolated_dimensions.x / interpolated_zoom, interpolated_dimensions.y / interpolated_zoom
    };

    Mat3 view_projection =
        mat3_scale({2.0f / view_size.x, 2.0f / view_size.y}) *
        mat3_rotation(interpolated_transform.rotation) *
        mat3_translation({-interpolated_transform.position.x, -interpolated_transform.position.y});

    return Camera2D{view_projection};
  }

  Transform *transform = nullptr;
  Vec2       dimensions;
  f32        zoom;

private:
  const f32 SPEED    = 10.f;
  const f32 MIN_ZOOM = 0.1f;
  const f32 MAX_ZOOM = 20.0f;

  Vec2 previous_dimensions = {16, 9};
  f32  previous_zoom       = 1.0f;
};