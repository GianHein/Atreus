#pragma once

#include "components/paddle_controller.h"

#include <atreus/math.h>
#include <atreus/runtime/components/camera.h>
#include <atreus/types.h>

struct World
{
  Camera           *camera;
  PaddleController *paddle;
};
