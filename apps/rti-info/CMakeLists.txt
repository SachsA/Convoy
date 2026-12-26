add_executable(rti-info main.cpp)
target_link_libraries(rti-info PRIVATE convoy::hlacore convoy::warnings)
