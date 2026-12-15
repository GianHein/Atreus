#pragma once

#include <atreus/runtime/component.h>
#include <atreus/runtime/components/sprite_renderer.h>
#include <atreus/runtime/components/transform.h>
#include <atreus/runtime/game_object.h>

class PaddleController : public Component
{
public:
  PaddleController(u32 aspect_ratio_width, u32 aspect_ratio_height, f32 speed)
      : aspect_ratio_width(aspect_ratio_width), aspect_ratio_height(aspect_ratio_height),
        speed(speed)
  {
  }

  void start() override
  {
    transform       = owner->get_component<Transform>();
    sprite_renderer = owner->get_component<SpriteRenderer>();
  }

  void update(const ApplicationContext &context) override
  {
    f32 direction = 0.0f;

    if (input_key_down(context.input, KeyCode::A)) direction -= 1.0;
    if (input_key_down(context.input, KeyCode::D)) direction += 1.0;

    transform->position.x += direction * speed * context.delta_time;

    transform->position.x = clamp(
        transform->position.x,
        sprite_renderer->size.x / 2.0f,
        aspect_ratio_width - sprite_renderer->size.x / 2.0f
    );

    transform->position.y = clamp(
        transform->position.y,
        sprite_renderer->size.y / 2.0f,
        aspect_ratio_height - sprite_renderer->size.y / 2.0f
    );
  }

  f32             speed           = 0;
  Transform      *transform       = nullptr;
  SpriteRenderer *sprite_renderer = nullptr;

private:
  u32 aspect_ratio_width;
  u32 aspect_ratio_height;
};