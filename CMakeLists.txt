cmake_minimum_required(VERSION 3.16)
project(ClinicDSA LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_executable(clinic
    main.cpp
    core/clinic_engine.cpp
    core/hash_table.cpp
    core/binary_heap.cpp
    core/indexed_heap.cpp
    core/trie.cpp
    core/appointment_scheduler.cpp
    persistence/storage.cpp
    presentation/cli.cpp
)
target_include_directories(clinic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
if(MSVC)
  target_compile_options(clinic PRIVATE /W4)
else()
  target_compile_options(clinic PRIVATE -Wall -Wextra -Wpedantic)
endif()
