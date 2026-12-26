add_library(hlacore STATIC src/rti_info.cpp src/wide_string.cpp)
add_library(convoy::hlacore ALIAS hlacore)
target_include_directories(hlacore PUBLIC include)
target_link_libraries(hlacore
    PUBLIC  OpenRTI::rti1516e
    PRIVATE convoy::warnings
)

if(CONVOY_BUILD_TESTS)
    add_executable(hlacore_tests tests/rti_info_test.cpp tests/wide_string_test.cpp)
    target_link_libraries(hlacore_tests PRIVATE convoy::hlacore convoy::warnings GTest::gtest_main)
    gtest_discover_tests(hlacore_tests)
endif()
