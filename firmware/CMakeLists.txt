# Project-level file: describes the whole firmware project.
# The order of these lines matters to ESP-IDF.
cmake_minimum_required(VERSION 3.16)

# Defines the ESP-IDF build commands, including idf_component_register.
include($ENV{IDF_PATH}/tools/cmake/project.cmake)

# Only build main and the components it depends on.
idf_build_set_property(MINIMAL_BUILD ON)

project(language_pen)
