#pragma once

#include "Atreus/Math.h"
#include "Atreus/Runtime/Component.h"
#include "Atreus/Types.h"

class Transform : public Component
{
public:
  Transform(Vec2 position, f32 rotation, f32 scale)
      : position(position), rotation(rotation), scale(scale), previous_position(position),
        previous_rotation(rotation), previous_scale(scale)
  {
  }

  void update(const ApplicationContext &context) override
  {
    previous_position = position;
    previous_scale    = scale;
    previous_rotation = rotation;
  }

  Transform interpolate(f32 alpha)
  {
    return {
        previous_position + (position - previous_position) * alpha,
        previous_rotation + (rotation - previous_rotation) * alpha,
        previous_scale + (scale - previous_scale) * alpha
    };
  }

  Vec2 position;
  f32  rotation;
  f32  scale;

private:
  Vec2 previous_position;
  f32  previous_rotation;
  f32  previous_scale;
};
