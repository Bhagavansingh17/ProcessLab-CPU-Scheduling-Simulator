cmake_minimum_required(VERSION 3.14)

add_executable(test_fcfs test_fcfs.cpp)
target_link_libraries(test_fcfs PRIVATE processlab_core)
add_test(NAME FCFS_Tests COMMAND test_fcfs)

add_executable(test_sjf test_sjf.cpp)
target_link_libraries(test_sjf PRIVATE processlab_core)
add_test(NAME SJF_Tests COMMAND test_sjf)

add_executable(test_srtf test_srtf.cpp)
target_link_libraries(test_srtf PRIVATE processlab_core)
add_test(NAME SRTF_Tests COMMAND test_srtf)

add_executable(test_round_robin test_round_robin.cpp)
target_link_libraries(test_round_robin PRIVATE processlab_core)
add_test(NAME RoundRobin_Tests COMMAND test_round_robin)

add_executable(test_priority test_priority.cpp)
target_link_libraries(test_priority PRIVATE processlab_core)
add_test(NAME Priority_Tests COMMAND test_priority)

add_executable(test_metrics test_metrics.cpp)
target_link_libraries(test_metrics PRIVATE processlab_core)
add_test(NAME Metrics_Tests COMMAND test_metrics)
