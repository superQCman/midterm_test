cmake_minimum_required(VERSION 3.10)
project(Transformer LANGUAGES CXX)

# 设置基本路径
set(SIMULATOR_ROOT $ENV{SIMULATOR_ROOT})
set(BENCHMARK_ROOT ${SIMULATOR_ROOT}/benchmark/CNN)

# 打印路径进行调试
message(STATUS "SIMULATOR_ROOT = ${SIMULATOR_ROOT}")
message(STATUS "BENCHMARK_ROOT = ${BENCHMARK_ROOT}")

# 设置编译选项
set(CMAKE_CXX_STANDARD 17)  # 使用C++17以适配PyTorch
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -g")
# set(CMAKE_C_COMPILER "/home/qc/gcc-9.4.0/bin/gcc")
# set(CMAKE_CXX_COMPILER "/home/qc/gcc-9.4.0/bin/g++")

# 添加包含目录
include_directories(${SIMULATOR_ROOT}/interchiplet/includes)
include_directories(${SIMULATOR_ROOT}/snipersim/include)

# 设置C++库路径
set(INTERCHIPLET_C_LIB "${SIMULATOR_ROOT}/interchiplet/lib/libinterchiplet_c.a")
set(SNIPERSIM_LIB "${SIMULATOR_ROOT}/snipersim/lib/libcarbon_sim.a")

# 设置输出目录 - 匹配makefile中的结构
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# C++ PyTorch目标
add_executable(CNN cnn.cpp)
target_link_libraries(CNN ${TORCH_LIBRARIES} ${INTERCHIPLET_C_LIB} pthread)
target_include_directories(CNN PUBLIC third_party/CLI11/include)

add_executable(dram dram.cpp)
target_link_libraries(dram ${INTERCHIPLET_C_LIB} pthread)
target_include_directories(dram PUBLIC ${SIMULATOR_ROOT}/interchiplet/includes)

add_custom_target(run
    COMMAND ${SIMULATOR_ROOT}/interchiplet/bin/interchiplet ${CMAKE_CURRENT_SOURCE_DIR}/cnn.yml -w 2
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Running cnn with interchiplet"
)

add_custom_target(clean_target
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}/obj
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}/cuobj
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}/proc_*
    COMMAND ${CMAKE_COMMAND} -E remove -f bench.txt delayInfo.txt buffer* message_record.txt
    COMMAND ${CMAKE_COMMAND} -E remove -f *.log
    COMMENT "Cleaning all generated files"
)