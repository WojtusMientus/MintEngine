
add_executable(Sandbox Source/Sandbox.cpp)

set_target_properties(Sandbox PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/Binaries/Sandbox
)

target_link_libraries(Sandbox PRIVATE MintEngine)

target_compile_definitions(Sandbox PRIVATE
        TEST_ENGINE_ROOT="${CMAKE_SOURCE_DIR}")