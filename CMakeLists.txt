cmake_minimum_required(VERSION 3.16)
project(RED_STORAGE VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(redstorage_core
    src/storage.cpp
    src/profile.cpp
    src/calculator.cpp
)
target_include_directories(redstorage_core PUBLIC src)
target_compile_options(redstorage_core PRIVATE -Wall -Wextra -Wpedantic)

add_executable(red-storage src/main.cpp)
target_link_libraries(red-storage PRIVATE redstorage_core)
target_compile_options(red-storage PRIVATE -Wall -Wextra -Wpedantic)

include(CTest)
if(BUILD_TESTING)
    add_executable(red-storage-tests tests/core_tests.cpp)
    target_link_libraries(red-storage-tests PRIVATE redstorage_core)
    target_compile_options(red-storage-tests PRIVATE -Wall -Wextra -Wpedantic)
    add_test(NAME red-storage-core COMMAND red-storage-tests)
    add_test(NAME red-storage-json-report COMMAND red-storage --json)
endif()

install(TARGETS red-storage RUNTIME DESTINATION bin)
