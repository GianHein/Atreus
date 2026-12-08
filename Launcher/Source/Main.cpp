#include "Launcher.h"

#include <cstdio>

bool launcher_init(Launcher *launcher)
{
  if (!file_log_sink_init(&launcher->log_file))
  {
    ATR_LOG_FATAL("Failed to initialize file log sink");
    return false;
  }

  if (!app_library_create_copy(launcher, &launcher->app_library.last_modified_time))
  {
    ATR_LOG_FATAL("Failed to create copy of %s%s", launcher->app_name, library_extension());
    return false;
  }

  char executable_directory[1024];
  if (!path_get_executable(executable_directory, sizeof(executable_directory)) ||
      !path_get_directory(executable_directory, executable_directory, sizeof(executable_directory)))
    strcpy(executable_directory, ".");

  char app_library_path[1024];
  if (!path_format(
          app_library_path,
          sizeof(app_library_path),
          "%s/%s-%lld%s",
          executable_directory,
          launcher->app_name,
          launcher->app_library.last_modified_time,
          library_extension()
      ))
    return false;

  if (!file_exists(app_library_path))
  {
    ATR_LOG_FATAL("Application library '%s' does not exist", app_library_path);
    return false;
  }

  launcher->app_library.handle = library_open(app_library_path);
  if (launcher->app_library.handle == nullptr)
  {
    ATR_LOG_FATAL("Failed to load application library '%s'", app_library_path);
    return false;
  }

  launcher->app_library.api = app_library_resolve_api(&launcher->app_library);
  if (launcher->app_library.api == nullptr)
  {
    ATR_LOG_FATAL("Failed to resolve application API from library '%s'", app_library_path);
    return false;
  }

  WindowDesc window_desc = {};
  window_desc.title      = "Atreus Launcher";
  window_desc.width      = 1920;
  window_desc.height     = 1080;

  launcher->window = window_create(window_desc);
  if (launcher->window == nullptr) return false;

  launcher->renderer = create_renderer2d(launcher->window);
  if (launcher->renderer == nullptr) return false;

  input_init(&launcher->input);

  // TODO: pass an application- and frame-arena to the application context instead of the default
  // allocator

  launcher->app_context.window         = launcher->window;
  launcher->app_context.renderer       = launcher->renderer;
  launcher->app_context.allocator      = default_allocator();
  launcher->app_context.input          = &launcher->input;
  launcher->app_context.delta_time     = FIXED_DELTA_TIME;
  launcher->app_context.alpha          = 0.0;
  launcher->app_context.quit_requested = false;
  launcher->app_context.state =
      mem_alloc_zeroed(default_allocator(), launcher->app_library.api->state_size);

  if (launcher->app_context.state == nullptr)
  {
    ATR_LOG_FATAL(
        "Failed to allocate application state of size %zu", launcher->app_library.api->state_size
    );
    return false;
  }

  if (launcher->app_library.api->init) launcher->app_library.api->init(&launcher->app_context);
  launcher->app_initialized = true;

  return true;
}

void launcher_run(Launcher *launcher)
{
  bool        quit = false;
  WindowEvent window_event;

  f64 current_time = time_now_seconds();
  f64 accumulator  = 0.0;
  u64 tick_count   = 0;

  while (!quit)
  {
    f64 now        = time_now_seconds();
    f64 frame_time = now - current_time;

    if (frame_time >= 0.25) frame_time = 0.25;
    current_time = now;

    accumulator += frame_time;

    window_pump_messages();
    while (window_poll_event(launcher->window, &window_event))
    {
      input_handle_event(&launcher->input, window_event);
      if (window_event.type == WindowEventType::CloseRequested)
      {
        quit                                 = true;
        launcher->app_context.quit_requested = true;
      }
    }

    while (accumulator >= FIXED_DELTA_TIME)
    {
      launcher->app_library.api->update(&launcher->app_context);
      input_clear_transients(&launcher->input);

      if (tick_count % 100 == 0)
        if (app_library_modified(launcher)) app_library_reload(launcher);

      accumulator -= FIXED_DELTA_TIME;
      tick_count++;
    }

    if (application_should_quit()) quit = true;

    launcher->app_context.alpha = accumulator / FIXED_DELTA_TIME;

    begin_frame2d(launcher->renderer);

    RenderView2D render_view = launcher->app_library.api->render(&launcher->app_context);

    end_frame2d(launcher->renderer, render_view);
  }
}

void launcher_shutdown(Launcher *launcher)
{
  if (launcher->app_initialized && launcher->app_library.api->shutdown)
  {
    launcher->app_library.api->shutdown(&launcher->app_context);
    launcher->app_initialized = false;
  }

  if (launcher->app_context.state != nullptr)
  {
    mem_free(
        default_allocator(), launcher->app_context.state, launcher->app_library.api->state_size
    );
    launcher->app_context.state = nullptr;
  }

  if (launcher->app_library.handle != nullptr)
  {
    library_close(launcher->app_library.handle);
    launcher->app_library.handle = nullptr;
  }

  if (launcher->renderer != nullptr) destroy_renderer2d(launcher->renderer);
  if (launcher->window != nullptr) window_destroy(launcher->window);

  app_library_delete_copy(launcher, launcher->app_library.last_modified_time);

  if (launcher->log_file != INVALID_FILE_HANDLE)
  {
    log_remove_sink(file_log_sink, &launcher->log_file);
    file_close(&launcher->log_file);
  }
}

int main(int argc, char const *argv[])
{
  if (argc <= 1)
  {
    printf("Atreus v0.1.0\nUsage: %s <application>\n", argv[0]);
    return 1;
  }

  Launcher launcher = {};
  launcher.app_name = argv[1];

  bool initialized_successfully = launcher_init(&launcher);
  if (initialized_successfully) launcher_run(&launcher);
  launcher_shutdown(&launcher);

  return initialized_successfully ? 0 : 1;
}