cmake_minimum_required(VERSION 3.14)
project(lab5_variant11)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Подключаем GTest 
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/heads/main.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Исходные файлы
set(SOURCE_FILES 
    src/main.cpp 
    src/memory_resource.hpp 
    src/dynamic_array.hpp
)

# Основная программа
add_executable(lab5_app ${SOURCE_FILES})
target_include_directories(lab5_app PRIVATE src)

# Тесты
add_executable(lab5_tests tests/test_lab5.cpp)
target_include_directories(lab5_tests PRIVATE src)
target_link_libraries(lab5_tests gtest_main)


enable_testing()
include(GoogleTest)
gtest_discover_tests(lab5_tests)