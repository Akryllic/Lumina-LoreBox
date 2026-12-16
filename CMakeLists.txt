if(NOT DEFINED ENV{COMMONLIB_SSE_FOLDER})
  message(FATAL_ERROR "Missing COMMONLIB_SSE_FOLDER environment variable")
endif()

include(cmake/lib/copyOutputs.cmake)

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")

cmake_minimum_required(VERSION 3.21)

set(AUTHOR_NAME "Apodeictic")
set(PRODUCT_NAME "LuminaLoreBox")
project(${PRODUCT_NAME} VERSION 1.0.0.0 LANGUAGES CXX)

if(NOT DEFINED MOD_FOLDER)
  set(MOD_FOLDER "C:/Lumina/mods/Lumina - LoreBox")
endif()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION ON)

configure_file(
  ${CMAKE_CURRENT_SOURCE_DIR}/cmake/version.rc.in
  ${CMAKE_CURRENT_BINARY_DIR}/version.rc
  @ONLY)

set(RESOURCE_FILE ${CMAKE_CURRENT_BINARY_DIR}/version.rc)
set(RESOURCE_OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/version.res)

add_custom_command(
  OUTPUT ${RESOURCE_OUTPUT}
  COMMAND rc /fo ${RESOURCE_OUTPUT} ${RESOURCE_FILE}
  DEPENDS ${RESOURCE_FILE}
)

add_custom_target(Resource ALL DEPENDS ${RESOURCE_OUTPUT})

set(ENABLE_SKYRIM_SE ON CACHE BOOL " " FORCE)
set(ENABLE_SKYRIM_AE ON CACHE BOOL " " FORCE)
set(ENABLE_SKYRIM_VR ON CACHE BOOL " " FORCE)
set(BUILD_TESTS OFF CACHE BOOL " " FORCE)

add_subdirectory("$ENV{COMMONLIB_SSE_FOLDER}" ${CMAKE_CURRENT_BINARY_DIR}/_deps/clib-build)
get_target_property(COMMONLIB_SRC_DIR CommonLibSSE SOURCE_DIR)

set(headers
  include/Events.h
  include/Forms.h
  include/PCH.h
  include/PlayerSnapshot.h
  include/TooltipBuilder.h
  include/Translator.h
  include/logger.h
)

set(sources
  ${CMAKE_CURRENT_BINARY_DIR}/version.rc
  src/Events.cpp
  src/Forms.cpp
  src/PlayerSnapshot.cpp
  src/Translator.cpp
  src/builders/ArcaneSynergyTooltips.cpp
  src/builders/ArcheryAmmoTooltips.cpp
  src/builders/ArmorGearTooltips.cpp
  src/builders/MeleeTooltips.cpp
  src/plugin.cpp
)

source_group(
  TREE ${CMAKE_CURRENT_SOURCE_DIR}
  FILES ${headers} ${sources}
)

include(${COMMONLIB_SRC_DIR}/cmake/CommonLibSSE.cmake)

add_commonlibsse_plugin(
  ${PROJECT_NAME}
  AUTHOR ${AUTHOR_NAME}
  SOURCES ${headers} ${sources}
)

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_23)
target_precompile_headers(${PROJECT_NAME} PRIVATE include/PCH.h)
target_include_directories(
  ${PROJECT_NAME}
  PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(IS_DIRECTORY "${MOD_FOLDER}")
  copyOutputs("${MOD_FOLDER}")
else()
  message(WARNING "MOD_FOLDER not found, the build will not deploy: ${MOD_FOLDER}")
endif()
