file(GLOB_RECURSE BREAKOUT_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.cpp")

add_library(Breakout MODULE ${BREAKOUT_SOURCES})
set_target_properties(Breakout PROPERTIES PREFIX "")
target_link_libraries(Breakout PUBLIC Atreus)

# Lock file so we don't hot-reload mid-build
add_custom_command(TARGET Breakout PRE_LINK
  COMMAND ${CMAKE_COMMAND} -E touch "$<TARGET_FILE_DIR:Breakout>/Breakout.lock"
  VERBATIM)

add_custom_command(TARGET Breakout POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E rm -f "$<TARGET_FILE_DIR:Breakout>/Breakout.lock"
  VERBATIM)

if(MSVC)
  set_target_properties(Breakout PROPERTIES PDB_NAME "Breakout-$([System.DateTime]::Now.ToString('yyyyMMddHHmmss'))")

  add_custom_command(TARGET Breakout PRE_LINK
    COMMAND ${CMAKE_COMMAND} -DDIR=$<TARGET_FILE_DIR:Breakout> -DNAME=Breakout -P ${PROJECT_SOURCE_DIR}/CMake/DeletePdbs.cmake
  VERBATIM)
endif()