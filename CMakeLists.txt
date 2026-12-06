##########################
## Initialisation
##########################

cmake_minimum_required(VERSION 3.17)
project(iot_solar_monitor_aurora LANGUAGES CXX)

##########################
## Configuration
##########################
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # Automatically generate compile_commands.json

###########################
## Dependencies
###########################
find_package(PkgConfig REQUIRED)
pkg_check_modules(GPIOD REQUIRED libgpiod)

##########################
## libabbaurora
##########################
# add_subdirectory(lib/libabbaurora) # deosn't work because no CMakeLists.txt in libabbaurora

file(GLOB_RECURSE ABBAURORA_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/lib/libabbaurora/src/*.cpp"
)
add_library(libabbaurora STATIC ${ABBAURORA_SOURCES})
target_include_directories(
    libabbaurora PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/lib/libabbaurora/include"
    ${GPIOD_INCLUDE_DIRS}
)

target_link_libraries(
    libabbaurora PUBLIC
    ${GPIOD_LIBRARIES}
)

##########################
## iot_solar_monitor_aurora
##########################
file(GLOB_RECURSE PROJECT_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

# Remove executable source files from the list of sources to avoid multiple/conflicting definitions
list(FILTER PROJECT_SOURCES EXCLUDE REGEX ".*/main.*\\.cpp$")

##########################
## Rock4CP
##########################
add_executable(
    iot_solar_monitor_aurora_rock4cp src/main_rock4cp.cpp
    ${PROJECT_SOURCES}
)

target_include_directories(
    iot_solar_monitor_aurora_rock4cp PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_link_libraries(
    iot_solar_monitor_aurora_rock4cp PRIVATE
    libabbaurora
)

##########################
## Arduino Due
##########################
# add_executable(iot_solar_monitor_aurora_due src/main_due.cpp)

##########################
## ESP01s
##########################
# add_executable(iot_solar_monitor_aurora_due src/main_esp01s.cpp)
