cmake_minimum_required(VERSION 3.16)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(esp32_nat_repeater)

# note:
# to keep it single-level, we do everything here.
# in a real idf repo you would move sources into main/ and use idf_component_register there.
