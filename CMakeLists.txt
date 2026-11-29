cmake_minimum_required(VERSION 3.16)
project(Lab4_Explicit LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SDK_DIR "C:/Projects/MatrixAnalysis_SDK")

add_executable(Lab4_Explicit main.cpp)

add_custom_command(TARGET Lab4_Explicit POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${SDK_DIR}/bin/MatrixAnalysis.dll"
        "$<TARGET_FILE_DIR:Lab4_Explicit>/MatrixAnalysis.dll"
)