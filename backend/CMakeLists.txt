# initialize CMake
cmake_minimum_required(VERSION 3.20)

# we are doing a C++ project called BakyAPI
project(BakyAPI VERSION 0.1.0 LANGUAGES CXX)

# yes we want to code with the newest c++ 20 
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#connecting crow by making dependencies available
include(FetchContent)

# we want Crow's source code
FetchContent_Declare(
    crow
    GIT_REPOSITORY https://github.com/CrowCpp/Crow.git
    GIT_TAG v1.3.5
    )

FetchContent_MakeAvailable(crow)

#build the executable on main
add_executable(baky_api
    src/main.cpp
)

#important! connect crow to the executable
target_link_libraries(baky_api 
    PRIVATE Crow::Crow
)


