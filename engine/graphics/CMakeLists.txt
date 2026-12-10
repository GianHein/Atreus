include(atreus_shaders)

if (WIN32)
  set(platform_dir win32)
elseif(UNIX)
  set(platform_dir unix)
endif()

file(GLOB GRAPHICS_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/src/opengl/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/opengl/context/${platform_dir}/*.cpp"
)

add_library(Atreus.Graphics.Headers INTERFACE)
target_include_directories(Atreus.Graphics.Headers INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(Atreus.Graphics.Headers INTERFACE Atreus.Common.Headers Atreus.Platform.Headers)

add_library(Atreus.Graphics.Objects OBJECT ${GRAPHICS_SOURCES})
target_include_directories(Atreus.Graphics.Objects PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/opengl")
target_link_libraries(Atreus.Graphics.Objects PUBLIC Atreus.Graphics.Headers PRIVATE Tracy::TracyClient)
target_compile_definitions(Atreus.Graphics.Objects PRIVATE ATREUS_BUILDING ATREUS_PROFILING)

atreus_embed_shaders(Atreus.Graphics.Objects
  "${CMAKE_CURRENT_SOURCE_DIR}/src/opengl/shaders/quad.vertex.glsl"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/opengl/shaders/quad.fragment.glsl"
)

if (WIN32)
  target_link_libraries(Atreus.Graphics.Objects PRIVATE opengl32 gdi32 $<BUILD_INTERFACE:glad>)
elseif(UNIX)
  find_package(X11 REQUIRED)
  find_package(OpenGL REQUIRED COMPONENTS OpenGL GLX)
  target_link_libraries(Atreus.Graphics.Objects PRIVATE X11 OpenGL::OpenGL OpenGL::GLX $<BUILD_INTERFACE:glad>)
endif()