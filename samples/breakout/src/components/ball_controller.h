#pragma once

#include <atreus/math.h>
#include <atreus/runtime/component.h>
#include <atreus/runtime/components/sprite_renderer.h>
#include <atreus/runtime/components/transform.h>
#include <atreus/runtime/game_object.h>

class BallController : public Component
{
public:
  BallController()
  {
  }

  void start() override
  {
    transform = owner->get_component<Transform>();
  }

  void update(const ApplicationContext &context) override
  {
    transform->position += velocity * context.delta_time;
  }

  void launch(Vec2 launch_velocity)
  {
    velocity = launch_velocity;
  }

  void stop()
  {
    velocity = {0, 0};
  }

  void bounce(Vec2 normal)
  {
    f32 dot_product = dot(velocity, normal);

    if (dot_product < 0.0f)
    {
      velocity -= normal * 2.0f * dot_product;
    }
  }

  void bounce_off_paddle(f32 offset)
  {
    constexpr f32 max_angle = 60.0f * PI / 180.0f;

    offset = clamp(offset, -1, 1);

    f32 angle = offset * max_angle;
    f32 speed = magnitude(velocity);

    velocity = Vec2(sin(angle) * speed, cos(angle) * speed);
  }

  Vec2       velocity  = {};
  Transform *transform = nullptr;
};