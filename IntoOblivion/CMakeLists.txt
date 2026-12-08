cmake_minimum_required(VERSION 3.24)
project(IntoOblivion CXX)


# This repository is beside CommonLibraries.
get_filename_component(IOX_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)
get_filename_component(CODAPHELA_ROOT "${IOX_ROOT}/.." ABSOLUTE)
set(COMMON_DIR "${CODAPHELA_ROOT}/CommonLibraries/Libraries")

include("${COMMON_DIR}/../CMake/Codaphela.cmake")

codaphela_options(ONLY_64 "${COMMON_DIR}" "${IOX_ROOT}/Libraries" "${VULKAN_INCLUDE_DIR}")

codaphela_solution("${CMAKE_CURRENT_SOURCE_DIR}/IntoOblivion.sln"
	PROGRAMS IntoOblivion
	REFERENCE IntoOblivion=IntoOblivionRef)
