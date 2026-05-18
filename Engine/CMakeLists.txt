
file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS Source/*.cpp)

add_library(MintEngine
        STATIC ${ENGINE_SOURCES}
        Source/Core/Utilities/Time.cpp)

set_target_properties(MintEngine PROPERTIES
        ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/Binaries/MintEngine/$<CONFIG>
)

target_include_directories(MintEngine
        PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Source
        PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/Include
        PUBLIC ${CMAKE_SOURCE_DIR}/Dependencies)

target_precompile_headers(MintEngine PRIVATE Include/Core/MintPCH.h)

target_compile_definitions(MintEngine PRIVATE
        ENGINE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}")

target_compile_definitions(MintEngine PUBLIC
        $<$<CONFIG:Debug>:MT_DEBUG>
        $<$<CONFIG:Release>:MT_RELEASE>
)

# GLFW
target_include_directories(MintEngine PUBLIC
        ${CMAKE_SOURCE_DIR}/Dependencies/glfw/Include)
target_link_directories(MintEngine PUBLIC
        ${CMAKE_SOURCE_DIR}/Dependencies/glfw/Lib)

# GLAD
add_library(glad STATIC
        ${CMAKE_SOURCE_DIR}/Dependencies/glad/Source/glad.c
)

target_include_directories(glad PUBLIC
        ${CMAKE_SOURCE_DIR}/Dependencies/glad/Include)

# ImGui
file(GLOB_RECURSE IMGUI_SOURCES ${CMAKE_SOURCE_DIR}/Dependencies/imgui/Source/*.cpp)
add_library(imgui STATIC
        ${IMGUI_SOURCES})
target_include_directories(imgui PUBLIC
        ${CMAKE_SOURCE_DIR}/Dependencies/imgui/Include
        ${CMAKE_SOURCE_DIR}/Dependencies/glfw/Include)
target_link_directories(imgui PUBLIC
        ${CMAKE_SOURCE_DIR}/Dependencies/glfw/Lib)

# GLM
target_include_directories(MintEngine PUBLIC
        ${CMAKE_SOURCE_DIR}/Dependencies/glm)

# STBI
target_include_directories(MintEngine PRIVATE
        ${CMAKE_SOURCE_DIR}/Dependencies/stbi)

#ASSIMP
target_include_directories(MintEngine PUBLIC
        ${CMAKE_SOURCE_DIR}/Dependencies/assimp/include)
target_link_directories(MintEngine PUBLIC
        ${CMAKE_SOURCE_DIR}/Dependencies/assimp/lib)

#YAML
target_include_directories(MintEngine PUBLIC
        ${CMAKE_SOURCE_DIR}/Dependencies/yaml/Include)
target_link_directories(MintEngine PUBLIC
        ${CMAKE_SOURCE_DIR}/Dependencies/yaml/Lib)

target_compile_definitions(MintEngine PUBLIC YAML_CPP_STATIC_DEFINE)


target_link_libraries(MintEngine PUBLIC glfw3 glad imgui assimp-vc143-mtd zlibstaticd yaml-cppd)