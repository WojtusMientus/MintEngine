cmake_minimum_required(VERSION 3.20)
project(MintEngine)

add_compile_options($<$<CXX_COMPILER_ID:MSVC>:/utf-8>)

set(CMAKE_CXX_STANDARD 20)

add_subdirectory(Engine)
add_subdirectory(Sandbox)

