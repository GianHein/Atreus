#include "snapshot.h"

void snapshot_capture(BreakoutSnapshot *snapshot, World *world)
{
  snapshot->paddle_x = world->paddle->get_component<Transform>()->position.x;
}

void snapshot_restore(BreakoutSnapshot *snapshot, World *world)
{
  world->paddle->get_component<Transform>()->position.x = snapshot->paddle_x;
}