#pragma once

#include <atreus/math.h>
#include <atreus/types.h>

// Game World
constexpr f32  WORLD_WIDTH  = 1600;
constexpr f32  WORLD_HEIGHT = 900;
constexpr Vec2 WORLD_SIZE   = {WORLD_WIDTH, WORLD_HEIGHT};

// Paddle
constexpr f32   PADDLE_WIDTH  = 250;
constexpr f32   PADDLE_HEIGHT = 25;
constexpr Vec2  PADDLE_SIZE   = {PADDLE_WIDTH, PADDLE_HEIGHT};
constexpr f32   PADDLE_Y      = 50 + 0.5 * PADDLE_HEIGHT;
constexpr Color PADDLE_COLOR  = {1, 1, 1, 1};
constexpr f32   PADDLE_SPEED  = 750;

// Ball
constexpr f32   BALL_WIDTH           = 25;
constexpr f32   BALL_HEIGHT          = 25;
constexpr Vec2  BALL_SIZE            = {BALL_WIDTH, BALL_HEIGHT};
constexpr Vec2  BALL_START_POSITION  = {WORLD_WIDTH / 2, PADDLE_Y + 100};
constexpr Color BALL_COLOR           = {1, 0, 0, 1};
constexpr Vec2  BALL_LAUNCH_VELOCITY = Vec2(300, 500);

// Bricks
constexpr u32 BRICK_COLS   = 8;
constexpr u32 BRICK_ROWS   = 4;
constexpr u32 MAX_BRICKS   = BRICK_ROWS * BRICK_COLS;
constexpr f32 BRICK_MARGIN = 25;
constexpr f32 BRICK_GAP    = 25;
constexpr f32 BRICK_HEIGHT = 25;
constexpr f32 BRICK_WIDTH =
    (WORLD_WIDTH - (2 * BRICK_MARGIN) - ((BRICK_COLS - 1) * BRICK_GAP)) / BRICK_COLS;