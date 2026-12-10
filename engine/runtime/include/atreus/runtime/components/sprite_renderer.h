#pragma once

#include "atreus/graphics/renderer2d.h"
#include "atreus/log.h"
#include "atreus/math.h"
#include "atreus/runtime/component.h"
#include "atreus/runtime/components/transform.h"
#include "atreus/runtime/game_object.h"
#include "atreus/types.h"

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
