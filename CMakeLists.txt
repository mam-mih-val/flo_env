cmake_minimum_required(VERSION 3.18)
project(flo_env LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(ROOT CONFIG REQUIRED COMPONENTS Tree RIO MathMore Geom ROOTDataFrame)
include(FetchContent)

set(QnTools_BUILD_TESTS OFF CACHE BOOL "Build upstream tests")
FetchContent_Declare(qntools GIT_REPOSITORY https://github.com/FlowNICA/QnTools.git
  GIT_TAG master GIT_SHALLOW TRUE)
# Only the headers are needed from Eigen.
FetchContent_Declare(eigen GIT_REPOSITORY https://gitlab.com/libeigen/eigen.git
  GIT_TAG 5.0.0 GIT_SHALLOW TRUE SOURCE_SUBDIR unused)
FetchContent_MakeAvailable(qntools eigen)

set(base "${qntools_SOURCE_DIR}/include/base/QnTools")
include_directories("${CMAKE_CURRENT_SOURCE_DIR}" "${base}" ${ROOT_INCLUDE_DIRS})
ROOT_GENERATE_DICTIONARY(G__Calculator src/correlation.h src/functions.h src/fitter.h
  LINKDEF src/CalculatorLinkDef.h)
add_library(Calculator SHARED src/correlation.cc src/functions.cc src/fitter.cc G__Calculator.cxx)
target_link_libraries(Calculator PUBLIC QnTools::Base ROOT::Tree ROOT::RIO ROOT::MathMore)

set(headers "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}/src"
  "${eigen_SOURCE_DIR}" "${base}" "${qntools_SOURCE_DIR}/include/correction/QnTools")
foreach(dir . common correction correlation toymc)
  list(APPEND headers "${qntools_SOURCE_DIR}/src/dataframe/${dir}")
endforeach()
add_library(flow_tools INTERFACE)
target_include_directories(flow_tools INTERFACE ${headers})
target_link_libraries(flow_tools INTERFACE Calculator QnTools::Correction ROOT::Geom ROOT::ROOTDataFrame)
add_executable(flo src/main.cpp)
target_link_libraries(flo PRIVATE flow_tools)
list(JOIN headers "\", \"" cling_paths)
target_compile_definitions(flo PRIVATE CLING_PATHS="${cling_paths}"
  CALCULATOR_LIB="$<TARGET_FILE:Calculator>" CORRECTION_LIB="$<TARGET_FILE:QnToolsCorrection>")
enable_testing()
add_test(NAME smoke COMMAND flo ${CMAKE_CURRENT_SOURCE_DIR}/tests/smoke.C "two words" "a\"b" "")

add_test(NAME macro_paths COMMAND flo ${CMAKE_CURRENT_SOURCE_DIR}/tests/macro_paths.cc
  "/scratch1/example/flo_env/batch/bmn_jam2_md2/093.list"
  "/scratch1/example/flo_env/calib/efficiency/efficiency_pT_y.2026.12.14.root"
  "/scratch1/example/flo_env/calib/geometry/full_geometry.root")

if(EXISTS "${PROJECT_SOURCE_DIR}/.git")
  execute_process(COMMAND git rev-parse --verify HEAD
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
    OUTPUT_VARIABLE FLO_CONFIGURED_REVISION OUTPUT_STRIP_TRAILING_WHITESPACE)
endif()
configure_file(src/revision.sh.in "${PROJECT_BINARY_DIR}/revision.sh" @ONLY)

# Slurm opens the log before the job script starts.
file(MAKE_DIRECTORY "${PROJECT_SOURCE_DIR}/batch/log")
foreach(stage fill correlations)
  configure_file(src/run.sh.in "${PROJECT_SOURCE_DIR}/batch/run_${stage}.sh" @ONLY)
endforeach()
configure_file(src/process.in "${PROJECT_SOURCE_DIR}/process" @ONLY)
