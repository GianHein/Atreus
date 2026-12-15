#include "snapshot.h"

void snapshot_capture(BreakoutSnapshot *snapshot, World *world)
{
  snapshot->paddle_x = world->paddle->transform->position.x;
}

void snapshot_restore(BreakoutSnapshot *snapshot, World *world)
{
  world->paddle->transform->position.x = snapshot->paddle_x;
}