add_executable(Launcher Source/Main.cpp Source/Launcher.cpp)
target_include_directories(Launcher PRIVATE Source/)
target_link_libraries(Launcher PRIVATE Atreus)