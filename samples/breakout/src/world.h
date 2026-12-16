#pragma once

#include "components/ball_controller.h"
#include "components/paddle_controller.h"

#include <atreus/runtime/components/camera.h>
#include <atreus/runtime/game_object.h>

struct World
{
  GameObject *camera;
  Camera     *camera_component;

  GameObject     *ball;
  BallController *ball_controller;

  GameObject       *paddle;
  PaddleController *paddle_controller;
};
