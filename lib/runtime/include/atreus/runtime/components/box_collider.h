#pragma once

#include "atreus/runtime/component.h"
#include "atreus/runtime/components/transform.h"

class BoxCollider : public Component
{
public:
  BoxCollider(Vec2 half_extents) : half_extents(half_extents)
  {
  }

  void start() override
  {
    transform = owner->get_component<Transform>();
  }

  AABB get_bounds() const
  {
    return {transform->position - half_extents, transform->position + half_extents};
  }

  Transform *transform    = nullptr;
  Vec2       half_extents = {};
};