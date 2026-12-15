#pragma once

#include "constants.h"
#include "world.h"

#include <atreus/math.h>
#include <atreus/types.h>

struct BreakoutSnapshot
{
  f32  paddle_x;
  bool bricks_alive[MAX_BRICKS];
};

void snapshot_capture(BreakoutSnapshot *snapshot, World *world);
void snapshot_restore(BreakoutSnapshot *snapshot, World *world);