cmake_minimum_required(VERSION 3.16)
project(Shoot_em_up_2D_SDL3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Scanne automatiquement tous les sources et headers du dossier et des sous-dossiers
file(GLOB_RECURSE MES_FICHIERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.hpp"
)

# Évite d'aspirer les fichiers temporaires générés par Visual Studio ou CMake
list(FILTER MES_FICHIERS EXCLUDE REGEX "/(build|out|x64|Debug|Release|\\.vs|CMakeFiles)/")

add_executable(${PROJECT_NAME} ${MES_FICHIERS})
target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")

find_package(SDL3 REQUIRED)
find_package(SDL3_image REQUIRED)

target_link_libraries(Shoot_em_up_2D_SDL3 PRIVATE SDL3::SDL3 SDL3_image::SDL3_image)

add_custom_target(copie_assets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_CURRENT_SOURCE_DIR}/assets"
    "${CMAKE_CURRENT_BINARY_DIR}/assets"
)
add_dependencies(${PROJECT_NAME} copie_assets)

if(WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE winmm)
endif()