cmake_minimum_required(VERSION 3.13)

project(redis-starter-cpp)

file(GLOB_RECURSE SOURCE_FILES src/*.cpp)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)

# ---- ASIO SETUP (header-only) ----
add_library(asio INTERFACE)

target_include_directories(asio INTERFACE
    /path/to/asio/include   # 🔥 CHANGE THIS
)

target_compile_definitions(asio INTERFACE
    ASIO_STANDALONE
)

# ---- EXECUTABLE ----
add_executable(redis ${SOURCE_FILES})

target_link_libraries(redis PRIVATE
    asio
    Threads::Threads
)