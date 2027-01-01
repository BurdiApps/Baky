# initialize CMake
cmake_minimum_required(VERSION 3.20)

# we are doing a C++ project called BakyAPI
project(BakyAPI VERSION 0.1.0 LANGUAGES CXX)

# yes we want to code with C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# this lets CMake download and use external libraries
include(FetchContent)


# ==========================================
# Crow REST API Framework
# ==========================================

# we want Crow's source code from GitHub
# we are using version 1.3.5 because it works with our Asio setup
FetchContent_Declare(
    crow
    GIT_REPOSITORY https://github.com/CrowCpp/Crow.git
    GIT_TAG v1.3.5
)

# download Crow and make it available to our project
FetchContent_MakeAvailable(crow)


# ==========================================
# Catch2 Testing Framework
# ==========================================

# we want Catch2 so we can write automated C++ tests
# this will help us check if our code works as expected
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.8.1
)

# CMake will download and make Catch2 available for testing
FetchContent_MakeAvailable(Catch2)


# ==========================================
# Shared Application Code
# ==========================================

# create a library for code that our API and tests will both use
# this way we don't have to write the same code twice
add_library(baky_core STATIC
    src/api/HealthRoutes.cpp
)

# tell CMake where our header files are located
# PUBLIC means anything using baky_core can also find these headers
target_include_directories(baky_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# connect Crow to our shared library
# PUBLIC means programs using baky_core can also use Crow
target_link_libraries(baky_core
    PUBLIC Crow::Crow
)


# ==========================================
# Main API Executable
# ==========================================

# build our main API executable using main.cpp
add_executable(baky_api
    src/main.cpp
)

# connect our shared application code to the API
target_link_libraries(baky_api
    PRIVATE baky_core
)

# ==========================================
# Automated Tests
# ==========================================

# enable testing with CTest
enable_testing()

# create our test executable
add_executable(baky_tests
    tests/api/test_health_routes.cpp
)

# connect our application code and Catch2
target_link_libraries(baky_tests
    PRIVATE
        baky_core
        Catch2::Catch2WithMain
)

# register our tests with CTest
add_test(
    NAME baky_tests
    COMMAND baky_tests
)
