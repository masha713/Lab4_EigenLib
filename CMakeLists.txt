cmake_minimum_required(VERSION 3.16)
project(Lab4_Implicit LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SDK_DIR "C:/Projects/MatrixAnalysis_SDK")

add_executable(Lab4_Implicit main.cpp)

target_include_directories(Lab4_Implicit PRIVATE "${SDK_DIR}/include")
target_link_libraries(Lab4_Implicit PRIVATE "${SDK_DIR}/lib/MatrixAnalysis.lib")

add_custom_command(TARGET Lab4_Implicit POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${SDK_DIR}/bin/MatrixAnalysis.dll"
        "$<TARGET_FILE_DIR:Lab4_Implicit>/MatrixAnalysis.dll"
)