#include "Launcher.h"

#include <cstdarg>
#include <cstdio>

bool path_format(char *buffer, usize buffer_size, const char *format, ...)
{
  va_list args;
  va_start(args, format);
  int result = vsnprintf(buffer, buffer_size, format, args);
  va_end(args);

  bool is_valid = result >= 0 && static_cast<usize>(result) < buffer_size;

  if (!is_valid)
  {
    buffer[0] = '\0';
    ATR_LOG_ERROR(
        "Path formatting failed: buffer size %zu is too small for format '%s'", buffer_size, format
    );
  }

  return is_valid;
}

void file_log_sink(void *user, LogLevel level, const char *message)
{
  FileHandle *log_file = static_cast<FileHandle *>(user);

  if (log_file->handle != nullptr)
  {
    char     buffer[2048];
    DateTime date_time = time_get_local_date();

    sprintf(
        buffer,
        "[%04u-%02u-%02u %02u:%02u:%02u.%03u][%s]%s\n",
        date_time.year,
        date_time.month,
        date_time.day,
        date_time.hour,
        date_time.minute,
        date_time.second,
        date_time.millisecond,
        log_level_name(level),
        message
    );

    file_write(*log_file, FileSeekOrigin::End, 0, buffer, strlen(buffer), nullptr);
  }
}

bool file_log_sink_init(FileHandle *out_log_file)
{
  i64  unix_now = time_unix_milliseconds();
  char executable_directory[1024];

  if (!path_get_executable(executable_directory, sizeof(executable_directory)) ||
      !path_get_directory(executable_directory, executable_directory, sizeof(executable_directory)))
    strcpy(executable_directory, ".");

  char log_file_path[1024];

  if (!path_format(log_file_path, sizeof(log_file_path), "%s/Logs", executable_directory))
    return false;

  if (!directory_create(log_file_path)) return false;

  if (!path_format(
          log_file_path, sizeof(log_file_path), "%s/Logs/%lld.log", executable_directory, unix_now
      ))
    return false;

  FileHandle log_file = {};

  if (!file_open(log_file_path, FileAccessMode::Write, FileOpenMode::OpenAlways, &log_file))
  {
    ATR_LOG_ERROR("Failed to open log file '%s' for writing", log_file_path);
    return false;
  }

  if (!log_add_sink(file_log_sink, out_log_file))
  {
    ATR_LOG_ERROR("Failed to add file log sink");
    return false;
  }

  *out_log_file = log_file;
  return true;
}

bool app_library_modified(Launcher *launcher)
{
  char executable_directory[1024];
  if (!path_get_executable(executable_directory, sizeof(executable_directory)) ||
      !path_get_directory(executable_directory, executable_directory, sizeof(executable_directory)))
    strcpy(executable_directory, ".");

  char lock_path[1024];
  if (!path_format(
          lock_path, sizeof(lock_path), "%s/%s.lock", executable_directory, launcher->app_name
      ))
    return false;

  if (file_exists(lock_path)) return false;

  char app_library_path[1024];
  if (!path_format(
          app_library_path,
          sizeof(app_library_path),
          "%s/%s%s",
          executable_directory,
          launcher->app_name,
          library_extension()
      ))
    return false;

  i64 modified_time = 0;

  if (!file_modified_time(app_library_path, &modified_time)) return false;
  return modified_time != launcher->app_library.last_modified_time;
}

bool app_library_reload(Launcher *launcher)
{
  ApplicationLibrary old_library = launcher->app_library;
  ApplicationLibrary new_library = {};

  if (!app_library_create_copy(launcher, &new_library.last_modified_time))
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
          new_library.last_modified_time,
          library_extension()
      ))
  {
    app_library_delete_copy(launcher, new_library.last_modified_time);
    return false;
  }

  if (!file_exists(app_library_path))
  {
    app_library_delete_copy(launcher, new_library.last_modified_time);
    ATR_LOG_FATAL("Application library '%s' does not exist", app_library_path);
    return false;
  }

  new_library.handle = library_open(app_library_path);
  if (new_library.handle == nullptr)
  {
    app_library_delete_copy(launcher, new_library.last_modified_time);
    ATR_LOG_FATAL("Failed to load application library '%s'", app_library_path);
    return false;
  }

  new_library.api = app_library_resolve_api(&new_library);
  if (new_library.api == nullptr)
  {
    library_close(new_library.handle);
    app_library_delete_copy(launcher, new_library.last_modified_time);
    ATR_LOG_FATAL("Failed to resolve application API from library '%s'", app_library_path);
    return false;
  }

  if (old_library.api->state_size != new_library.api->state_size)
  {
    if (old_library.api->shutdown) old_library.api->shutdown(&launcher->app_context);

    mem_free(default_allocator(), launcher->app_context.state, old_library.api->state_size);
    launcher->app_context.state =
        mem_alloc_zeroed(default_allocator(), new_library.api->state_size);

    if (new_library.api->init) new_library.api->init(&launcher->app_context);
  }
  else
  {
    if (old_library.api->unload) old_library.api->unload(&launcher->app_context);
    if (new_library.api->reload) new_library.api->reload(&launcher->app_context);
  }

  library_close(old_library.handle);
  app_library_delete_copy(launcher, old_library.last_modified_time);

  launcher->app_library = new_library;
  return true;
}

const ApplicationAPI *app_library_resolve_api(ApplicationLibrary *app_library)
{
  GetApplicationApiFn api_fn =
      (GetApplicationApiFn)library_symbol(app_library->handle, ATR_APPLICATION_ENTRY_NAME);

  if (api_fn == nullptr)
  {
    ATR_LOG_ERROR("Failed to resolve application entry point '%s'", ATR_APPLICATION_ENTRY_NAME);
    return nullptr;
  }

  const ApplicationAPI *api = api_fn();
  if (api == nullptr)
  {
    ATR_LOG_ERROR("Application entry point '%s' returned null API", ATR_APPLICATION_ENTRY_NAME);
    return nullptr;
  }

  if (api->api_version != ATR_APPLICATION_API_VERSION)
  {
    ATR_LOG_ERROR(
        "Application API version mismatch, application was built with incompatible v%u, expected v%u",
        api->api_version,
        ATR_APPLICATION_API_VERSION
    );
    return nullptr;
  }

  if (api->update == nullptr || api->render == nullptr)
  {
    ATR_LOG_ERROR(
        "Application API is missing required function pointers. Update and Render must be provided (update: %s, render: %s)",
        api->update == nullptr ? "null" : "valid",
        api->render == nullptr ? "null" : "valid"
    );
    return nullptr;
  }

  return api;
}

bool app_library_create_copy(Launcher *launcher, i64 *out_modified_time)
{
  char executable_directory[1024];

  if (!path_get_executable(executable_directory, sizeof(executable_directory)) ||
      !path_get_directory(executable_directory, executable_directory, sizeof(executable_directory)))
    strcpy(executable_directory, ".");

  char app_library_path[1024];
  char app_library_copy_path[1024];
  i64  app_library_modified_time = 0;

  if (!path_format(
          app_library_path,
          sizeof(app_library_path),
          "%s/%s%s",
          executable_directory,
          launcher->app_name,
          library_extension()
      ))
    return false;

  if (!file_modified_time(app_library_path, &app_library_modified_time)) return false;

  if (!path_format(
          app_library_copy_path,
          sizeof(app_library_copy_path),
          "%s/%s-%lld%s",
          executable_directory,
          launcher->app_name,
          app_library_modified_time,
          library_extension()
      ))
    return false;

  if (!file_copy(app_library_path, app_library_copy_path)) return false;
  *out_modified_time = app_library_modified_time;

  return true;
}

void app_library_delete_copy(Launcher *launcher, i64 copy_creation_time)
{
  char executable_directory[1024];

  if (!path_get_executable(executable_directory, sizeof(executable_directory)) ||
      !path_get_directory(executable_directory, executable_directory, sizeof(executable_directory)))
    strcpy(executable_directory, ".");

  char app_library_copy_path[1024];

  path_format(
      app_library_copy_path,
      sizeof(app_library_copy_path),
      "%s/%s-%lld%s",
      executable_directory,
      launcher->app_name,
      copy_creation_time,
      library_extension()
  );

  file_delete(app_library_copy_path);
}