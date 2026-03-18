cmake_minimum_required(VERSION 3.16)
find_package(GTest REQUIRED)

add_executable(test_pid test_pid.cpp)
target_link_libraries(test_pid PRIVATE eae_core GTest::gtest GTest::gtest_main)
add_test(NAME PIDTest COMMAND test_pid)

add_executable(test_state_machine test_state_machine.cpp)
target_link_libraries(test_state_machine PRIVATE eae_core GTest::gtest GTest::gtest_main)
add_test(NAME StateMachineTest COMMAND test_state_machine)

add_executable(test_safety test_safety.cpp)
target_link_libraries(test_safety PRIVATE eae_core GTest::gtest GTest::gtest_main)
add_test(NAME SafetyTest COMMAND test_safety)