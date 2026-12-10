if (WIN32)
  set(platform_dir win32)
elseif(UNIX)
  set(platform_dir unix)
endif()

file(GLOB_RECURSE PLATFORM_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/${platform_dir}/src/*.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/src/generic/src/*.cpp")

add_library(Atreus.Platform.Headers INTERFACE)
target_include_directories(Atreus.Platform.Headers INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(Atreus.Platform.Headers INTERFACE Atreus.Common.Headers)

add_library(Atreus.Platform.Objects OBJECT ${PLATFORM_SOURCES})
target_link_libraries(Atreus.Platform.Objects PUBLIC Atreus.Platform.Headers PRIVATE Tracy::TracyClient)
target_compile_definitions(Atreus.Platform.Objects PRIVATE ATREUS_BUILDING ATREUS_PROFILING)

if (WIN32)
  target_link_libraries(Atreus.Platform.Objects PRIVATE user32 dbghelp)
elseif(UNIX)
  find_package(X11 REQUIRED)
  target_link_libraries(Atreus.Platform.Objects PRIVATE X11)
endif()