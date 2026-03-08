
file(GLOB_RECURSE ENGINE_SOURCES Source/*.cpp)
add_library(MintEngine
        SHARED ${ENGINE_SOURCES})

set_target_properties(MintEngine PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/Binaries/MintEngine/$<CONFIG>
        LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/Binaries/MintEngine/$<CONFIG>
        ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/Binaries/MintEngine/$<CONFIG>
        WINDOWS_EXPORT_ALL_SYMBOLS ON
)

target_compile_definitions(MintEngine
        PRIVATE MINT_BUILD_DLL
        PUBLIC MINT_PLATFORM_WINDOWS)

target_include_directories(MintEngine
        PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Source
        PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/Include)