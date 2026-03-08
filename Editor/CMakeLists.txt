
add_executable(Editor Source/EditorEngine.cpp)

set_target_properties(Editor PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/Binaries/Editor
)

target_link_libraries(Editor
        PRIVATE MintEngine)