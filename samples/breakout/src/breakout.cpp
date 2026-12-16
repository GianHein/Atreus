#include "components/ball_controller.h"
#include "components/paddle_controller.h"
#include "constants.h"
#include "snapshot.h"
#include "world.h"

#include <atreus/runtime/application.h>
#include <atreus/runtime/components/box_collider.h>
#include <atreus/runtime/components/camera.h>
#include <atreus/runtime/components/sprite_renderer.h>
#include <atreus/runtime/components/transform.h>
#include <atreus/runtime/game_object.h>

namespace
{
  struct BreakoutState
  {
    GameObject objects[MAX_BRICKS + 3]; // bricks + camera, paddle, ball
    u32        object_count;

    World            world;
    BreakoutSnapshot snapshot;
  };

  void handle_boundary_collisions(BreakoutState *state)
  {
    Transform      *transform  = state->world.ball->get_component<Transform>();
    BoxCollider    *collider   = state->world.ball->get_component<BoxCollider>();
    BallController *controller = state->world.ball->get_component<BallController>();

    AABB bounds = collider->get_bounds();
    AABB world  = AABB(Vec2(0, 0), Vec2(WORLD_WIDTH, WORLD_HEIGHT));

    if (bounds.min.x < world.min.x) // left
    {
      transform->position.x += world.min.x - bounds.min.x;
      controller->bounce(Vec2(1, 0));
    }
    else if (bounds.max.x > world.max.x) // right
    {
      transform->position.x -= bounds.max.x - world.max.x;
      controller->bounce(Vec2(-1, 0));
    }

    if (bounds.min.y < world.min.y) // bottom
    {
      controller->stop();
      transform->position = BALL_START_POSITION;
    }
    else if (bounds.max.y > world.max.y) // top
    {
      transform->position.y += world.max.y - bounds.max.y;
      controller->bounce(Vec2(0, -1));
    }
  }

  void scene_setup(BreakoutState *state)
  {
    GameObject *camera = &state->objects[0];
    camera->init();
    camera->add_component<Transform>(Transform(WORLD_SIZE / 2, 0.0f, 1.0f));
    camera->add_component<Camera>(Camera(WORLD_SIZE, 1.0f));
    camera->start();
    state->world.camera           = camera;
    state->world.camera_component = camera->get_component<Camera>();
    state->object_count++;

    GameObject *paddle = &state->objects[1];
    paddle->init();
    paddle->add_component<Transform>(Transform(Vec2(WORLD_WIDTH / 2, PADDLE_Y), 0.0f, 1.0f));
    paddle->add_component<SpriteRenderer>(SpriteRenderer(PADDLE_SIZE, PADDLE_COLOR));
    paddle->add_component<BoxCollider>(BoxCollider(PADDLE_SIZE / 2));
    paddle->add_component<PaddleController>(
        PaddleController(WORLD_WIDTH, WORLD_HEIGHT, PADDLE_SPEED)
    );
    paddle->start();
    state->world.paddle            = paddle;
    state->world.paddle_controller = paddle->get_component<PaddleController>();
    state->object_count++;

    GameObject *ball = &state->objects[2];
    ball->init();
    ball->add_component<Transform>(Transform(BALL_START_POSITION, 0, 1));
    ball->add_component<SpriteRenderer>(SpriteRenderer(BALL_SIZE, BALL_COLOR));
    ball->add_component<BoxCollider>(BoxCollider(BALL_SIZE / 2));
    ball->add_component<BallController>(BallController());
    ball->start();
    state->world.ball            = ball;
    state->world.ball_controller = ball->get_component<BallController>();
    state->object_count++;

    for (u32 i = 0; i < MAX_BRICKS; ++i)
    {
      GameObject *object = &state->objects[state->object_count++];

      u32 row = i / BRICK_COLS;
      u32 col = i % BRICK_COLS;

      object->init();
      object->add_component<Transform>(Transform(
          Vec2(
              BRICK_MARGIN + ((col + 1) * 0.5 * BRICK_WIDTH) +
                  (col * (BRICK_GAP + 0.5 * BRICK_WIDTH)),
              WORLD_HEIGHT - BRICK_MARGIN - ((row + 1) * 0.5 * BRICK_HEIGHT) -
                  (row * (BRICK_GAP + 0.5 * BRICK_HEIGHT))
          ),
          0.0f,
          1.0f
      ));
      object->add_component<SpriteRenderer>(
          SpriteRenderer(Vec2(BRICK_WIDTH, BRICK_HEIGHT), Color(1, 1, 1, 1))
      );
      object->start();
    }
  }

  void scene_teardown(BreakoutState *state)
  {
    for (u32 i = state->object_count; i-- > 0;)
    {
      GameObject *object = &state->objects[i];
      object->shutdown();
      state->object_count--;
    }
  }

  void init(ApplicationContext *context)
  {
    BreakoutState *state = (BreakoutState *)context->state;
    scene_setup(state);
  }

  void shutdown(ApplicationContext *context)
  {
    BreakoutState *state = (BreakoutState *)context->state;
    scene_teardown(state);
  }

  void unload(ApplicationContext *context)
  {
    BreakoutState *state = (BreakoutState *)context->state;

    snapshot_capture(&state->snapshot, &state->world);
    scene_teardown(state);
  }

  void reload(ApplicationContext *context)
  {
    BreakoutState *state = (BreakoutState *)context->state;

    scene_setup(state);
    snapshot_restore(&state->snapshot, &state->world);
  }

  void update(ApplicationContext *context)
  {
    BreakoutState *state = (BreakoutState *)context->state;

    handle_boundary_collisions(state);

    if (input_key_down(context->input, KeyCode::Escape)) application_request_quit();

    if (input_key_down(context->input, KeyCode::Space))
      state->world.ball_controller->launch(Vec2(150, 250));

    for (u32 i = 0; i < state->object_count; ++i)
    {
      GameObject *object = &state->objects[i];
      object->update(*context);
    }

    if (input_key_down(context->input, KeyCode::R))
    {
      state->world.ball_controller->stop();
      state->world.ball->get_component<Transform>()->position = BALL_START_POSITION;
    }
  }

  RenderView2D render(ApplicationContext *context)
  {
    BreakoutState *state = (BreakoutState *)context->state;

    clear(context->renderer, Color(0, 0, 0, 1));

    for (u32 i = 0; i < state->object_count; ++i)
    {
      GameObject *object = &state->objects[i];
      object->render(*context->renderer, context->alpha);
    }

    RenderView2D view = {};
    view.camera       = state->world.camera_component->interpolate(context->alpha);

    u32 width = 0, height = 0;
    window_get_client_size(context->window, &width, &height);

    f32 viewport_width  = min(width, height * WORLD_WIDTH / WORLD_HEIGHT);
    f32 viewport_height = viewport_width / WORLD_WIDTH * WORLD_HEIGHT;

    view.viewport = Viewport(
        {((f32)width - viewport_width) / 2, ((f32)height - viewport_height) / 2},
        {viewport_width, viewport_height}
    );
    return view;
  }

  const ApplicationAPI application_api = {
      ATR_APPLICATION_API_VERSION,
      sizeof(BreakoutState),
      unload,
      reload,
      init,
      shutdown,
      update,
      render
  };
}

ATR_MODULE_EXPORT const ApplicationAPI *atreus_application_api()
{
  return &application_api;
}