add_library(EigenLib SHARED
    src/EigenLib.cpp
)

target_compile_definitions(EigenLib PRIVATE EIGENLIB_EXPORTS)

target_include_directories(EigenLib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(EigenLib PUBLIC cxx_std_20)