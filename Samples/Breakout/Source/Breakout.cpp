#include "Components/PaddleController.h"

#include <Atreus/Log.h>
#include <Atreus/Math.h>
#include <Atreus/Platform/File.h>
#include <Atreus/Platform/System.h>
#include <Atreus/Runtime/Application.h>
#include <Atreus/Runtime/Components/Camera.h>
#include <Atreus/Runtime/Components/SpriteRenderer.h>
#include <Atreus/Runtime/Components/Transform.h>
#include <Atreus/Runtime/GameObject.h>

constexpr u32 ASPECT_RATIO_WIDTH  = 16;
constexpr u32 ASPECT_RATIO_HEIGHT = 12;
constexpr u32 ROWS                = 2;
constexpr u32 COLS                = 8;

struct BreakoutState
{
  GameObject camera;
  GameObject paddle;
  GameObject ball;
  bool       bricks[ROWS * COLS];
};

static void setup_world(BreakoutState *state)
{
  // Camera
  state->camera.init();
  state->camera.add_component<Transform>({Vec2{8, 6}, 0.0f, 1.0f});
  state->camera.add_component<Camera>({Vec2{ASPECT_RATIO_WIDTH, ASPECT_RATIO_HEIGHT}, 1.0});
  state->camera.start();

  // Paddle
  state->paddle.init();
  state->paddle.add_component<Transform>({Vec2{8, 1}, 0.0f, 1.0f});
  state->paddle.add_component<SpriteRenderer>({Vec2{2, 0.25f}, Color{1, 1, 1, 1}});
  state->paddle.add_component<PaddleController>({ASPECT_RATIO_WIDTH, ASPECT_RATIO_HEIGHT});
  state->paddle.start();

  // Ball
  state->ball.init();
  state->ball.add_component<Transform>({Vec2{8, 3}, 0.0f, 1.0f});
  state->ball.add_component<SpriteRenderer>({Vec2{0.25f, 0.25f}, Color{1, 0, 0, 1}});
  // state->paddle.add_component<BallController>();
  state->ball.start();
}

static void destroy_world(BreakoutState *state)
{
  state->paddle.shutdown();
  state->ball.shutdown();
  state->camera.shutdown();
}

static void init(ApplicationContext *context)
{
  BreakoutState *state = (BreakoutState *)context->state;

  setup_world(state);

  ATR_LOG_INFO("Successfully initialized Breakout");
}

static void reload(ApplicationContext *context)
{
  BreakoutState *state = (BreakoutState *)context->state;

  setup_world(state);

  SpriteRenderer *ball_renderer = state->ball.get_component<SpriteRenderer>();
  ball_renderer->color          = {0, 0, 1, 1};
}

static void unload(ApplicationContext *context)
{
  BreakoutState *state = (BreakoutState *)context->state;

  destroy_world(state);
}

static void shutdown(ApplicationContext *context)
{
  BreakoutState *state = (BreakoutState *)context->state;

  destroy_world(state);

  ATR_LOG_INFO("Successfully shut down Breakout");
}

static void update(ApplicationContext *context)
{
  BreakoutState *state = (BreakoutState *)context->state;

  state->paddle.update(*context);
  state->ball.update(*context);
  state->camera.update(*context);

  if (input_key_pressed(context->input, KeyCode::Escape)) context->quit_requested = true;
}

static RenderView2D render(ApplicationContext *context)
{
  BreakoutState *state    = (BreakoutState *)context->state;
  Renderer2D    *renderer = context->renderer;

  clear(renderer, {0, 0, 0, 1});

  state->camera.render(*renderer, context->alpha);
  state->paddle.render(*renderer, context->alpha);
  state->ball.render(*renderer, context->alpha);

  u32 frame_width, frame_height;
  window_get_client_size(context->window, &frame_width, &frame_height);

  f32 viewport_width  = min(frame_width, frame_height * ASPECT_RATIO_WIDTH / ASPECT_RATIO_HEIGHT);
  f32 viewport_height = viewport_width / ASPECT_RATIO_WIDTH * ASPECT_RATIO_HEIGHT;

  return {
      state->camera.get_component<Camera>()->interpolate(context->alpha),
      {.position =
           {.x = ((f32)frame_width - viewport_width) / 2,
            .y = ((f32)frame_height - viewport_height) / 2},
       .size = {.x = viewport_width, .y = viewport_height}}
  };
}

ATR_MODULE_EXPORT const ApplicationAPI *atreus_application_api()
{
  static const ApplicationAPI api = {
      ATR_APPLICATION_API_VERSION,
      sizeof(BreakoutState),
      unload,
      reload,
      init,
      shutdown,
      update,
      render
  };
  return &api;
}