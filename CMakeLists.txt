cmake_minimum_required(VERSION 3.21)

project(app LANGUAGES C)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
FetchContent_Declare(rayclay
    GIT_REPOSITORY https://github.com/impizulu/rayclay.git
    GIT_TAG        v1.1
    GIT_SHALLOW    TRUE)
FetchContent_MakeAvailable(rayclay)

add_executable(app src/main.c)
set_target_properties(app PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON)
target_include_directories(app PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(app PRIVATE rayclay::rayclay)
target_compile_options(app PRIVATE $<$<C_COMPILER_ID:MSVC>:/utf-8>)
# On Linux RayClay builds its network profile only for x86-64 with GCC or Clang. Without it
# the app still links and a request fails, saying so. On other systems this changes nothing.
if(NOT TARGET rayclay_netprofile)
    target_compile_definitions(app PRIVATE RC_NO_NET)
endif()
add_custom_target(assets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_CURRENT_SOURCE_DIR}/assets $<TARGET_FILE_DIR:app>/assets
    VERBATIM)
add_dependencies(app assets)
