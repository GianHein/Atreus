#pragma once

#include <Atreus/Runtime/Component.h>
#include <Atreus/Runtime/Components/SpriteRenderer.h>
#include <Atreus/Runtime/Components/Transform.h>
#include <Atreus/Runtime/GameObject.h>

class PaddleController : public Component
{
public:
  PaddleController()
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

    transform->position.x += direction * SPEED * context.delta_time;

    f32 max_x = 16 - sprite_renderer->size.x / 2;
    if (transform->position.x < 0.0f + sprite_renderer->size.x / 2)
      transform->position.x = 0.0f + sprite_renderer->size.x / 2;
    if (transform->position.x > max_x) transform->position.x = max_x;
  }

  const f32       SPEED           = 5;
  Transform      *transform       = nullptr;
  SpriteRenderer *sprite_renderer = nullptr;
};