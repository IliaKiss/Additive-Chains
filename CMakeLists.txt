cmake_minimum_required(VERSION 3.12)
project(Chains)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W4 /Zc:__cplusplus")
else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Og -Wall -Wextra -g")
endif()

set(SRC_DIR src)

include_directories(
        ${SRC_DIR}
        ${SRC_DIR}/data_export
        ${SRC_DIR}/MMethod
    )
    
file(GLOB SOURCES
        "${SRC_DIR}/*.cpp"
        "${SRC_DIR}/data_export/*.cpp"
        "${SRC_DIR}/MMethod/*.cpp"
    )
    
add_executable(app ${SOURCES})
target_compile_features(app PRIVATE cxx_std_20)