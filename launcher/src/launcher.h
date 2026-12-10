#pragma once

#include <atreus/log.h>
#include <atreus/platform/file.h>
#include <atreus/platform/system.h>
#include <atreus/runtime/application.h>
#include <atreus/types.h>

constexpr f64 FIXED_DELTA_TIME = 0.01; // 100Hz fixed simulation step

struct ApplicationLibrary
{
  Library              *handle;
  const ApplicationAPI *api;
  i64                   last_modified_time;
};

struct Launcher
{
  FileHandle log_file;

  InputState  input;
  Window     *window;
  Renderer2D *renderer;

  const char        *app_name;
  bool               app_initialized;
  ApplicationLibrary app_library;
  ApplicationContext app_context;
};

// Launcher.cpp

bool path_format(char *buffer, usize buffer_size, const char *format, ...);

void file_log_sink(void *user, LogLevel level, const char *message);
bool file_log_sink_init(FileHandle *out_log_file);

bool                  app_library_modified(Launcher *launcher);
bool                  app_library_reload(Launcher *launcher);
const ApplicationAPI *app_library_resolve_api(ApplicationLibrary *app_library);
bool                  app_library_create_copy(Launcher *launcher, i64 *out_modified_time);
void                  app_library_delete_copy(Launcher *launcher, i64 copy_creation_time);

// Main.cpp

bool launcher_init(Launcher *launcher);
void launcher_run(Launcher *launcher);
void launcher_shutdown(Launcher *launcher);