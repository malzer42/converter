cmake_minimum_required(VERSION 3.16)

project(converter LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

file(GLOB_RECURSE CONVERTER_SOURCES
    "src/*.c"
)

list(REMOVE_ITEM CONVERTER_SOURCES
    "${PROJECT_SOURCE_DIR}/src/main.c"
)

add_library(converterlib STATIC
    ${CONVERTER_SOURCES}
)

target_include_directories(converterlib
    PUBLIC
    ${PROJECT_SOURCE_DIR}/include
)

add_executable(converter
    src/main.c
)

find_library(ARGON2_LIBRARY
    NAMES argon2
    REQUIRED
)

 
target_link_libraries(converter
    PRIVATE
    converterlib
    ${ARGON2_LIBRARY}
)
    

set_target_properties(converter PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/bin
)

install(TARGETS converter
    RUNTIME DESTINATION bin
)


add_executable(generate_hash
    tools/generate_hash.c
)

target_link_libraries(generate_hash
    PRIVATE
    ${ARGON2_LIBRARY}
)
