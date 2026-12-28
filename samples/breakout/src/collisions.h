#pragma once

#include <atreus/math.h>
#include <atreus/types.h>

struct Collision
{
  bool hit    = false;
  Vec2 normal = {};
  f32  depth  = 0;
};

inline Collision check_collision(const AABB &a, const AABB &b)
{
  if (!aabb_intersects(a, b)) return {};

  f32 left   = a.max.x - b.min.x;
  f32 right  = b.max.x - a.min.x;
  f32 top    = a.max.y - b.min.y;
  f32 bottom = b.max.y - a.min.y;

  Collision result = {true, {-1, 0}, left};

  if (right < result.depth)
  {
    result.normal = {1, 0};
    result.depth  = right;
  }

  if (top < result.depth)
  {
    result.normal = {0, -1};
    result.depth  = top;
  }

  if (bottom < result.depth)
  {
    result.normal = {0, 1};
    result.depth  = bottom;
  }

  return result;
}