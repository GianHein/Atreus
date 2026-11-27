#pragma once

#include "Atreus/Math.h"
#include "Atreus/Runtime/Component.h"
#include "Atreus/Types.h"

class Transform : public Component
{
public:
  Transform(Vec2 position, Vec2 size, f32 scale) : position(position), size(size), scale(scale)
  {
  }

  void update(const ApplicationContext &context) override
  {
    previous_position = position;
    previous_size     = size;
    previous_scale    = scale;
  }

  Transform interpolate(f32 alpha)
  {
    return {
        previous_position + (position - previous_position) * alpha,
        previous_size + (size - previous_size) * alpha,
        previous_scale + (scale - previous_scale) * alpha
    };
  }

  Vec2 position;
  Vec2 size;
  f32  scale;

private:
  Vec2 previous_position;
  Vec2 previous_size;
  f32  previous_scale;
};
