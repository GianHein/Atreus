add_executable(Launcher src/main.cpp src/launcher.cpp)
target_include_directories(Launcher PRIVATE src/)
target_link_libraries(Launcher PRIVATE Atreus)