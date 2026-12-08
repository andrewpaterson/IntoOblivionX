cmake_minimum_required(VERSION 3.24)
project(TestIntoOblivionLib CXX)


get_filename_component(CODAPHELA_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../../.." ABSOLUTE)
set(COMMON_DIR "${CODAPHELA_ROOT}/CommonLibraries/Libraries")
set(IOX_LIBRARIES_DIR "${CODAPHELA_ROOT}/IntoOblivionX/Libraries")

include("${COMMON_DIR}/../CMake/Codaphela.cmake")

codaphela_options("${COMMON_DIR}" "${IOX_LIBRARIES_DIR}" "${VULKAN_INCLUDE_DIR}")

codaphela_solution("${CMAKE_CURRENT_SOURCE_DIR}/TestIntoOblivionLib.sln" TESTS TestIntoOblivionLib)
