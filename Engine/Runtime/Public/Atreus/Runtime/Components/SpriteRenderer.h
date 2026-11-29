#pragma once

#include "Atreus/Graphics/Renderer2D.h"
#include "Atreus/Log.h"
#include "Atreus/Math.h"
#include "Atreus/Runtime/Component.h"
#include "Atreus/Runtime/Components/Transform.h"
#include "Atreus/Runtime/GameObject.h"
#include "Atreus/Types.h"

class SpriteRenderer : public Component
{
public:
  SpriteRenderer(Vec2 size, Color color) : size(size), color(color)
  {
  }

  void start() override
  {
    transform = owner->get_component<Transform>();
    ATR_ASSERT(transform != nullptr, "QuadRenderer requires a Transform");
  }

  void render(Renderer2D &renderer, f32 alpha) override
  {
    Transform interpolated_transform = transform->interpolate(alpha);

    draw_quad(
        &renderer,
        interpolated_transform.position - size * interpolated_transform.scale / 2,
        size * interpolated_transform.scale,
        color
    );
  }

  Vec2       size;
  Color      color;
  Transform *transform = nullptr;
};
