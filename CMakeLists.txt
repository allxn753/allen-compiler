cmake_minimum_required(VERSION 3.24)
project(allen_compiler LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

find_package(LLVM REQUIRED CONFIG)
find_package(MLIR REQUIRED CONFIG)
find_package(pybind11 REQUIRED CONFIG)

list(APPEND CMAKE_MODULE_PATH "${MLIR_CMAKE_DIR}")
list(APPEND CMAKE_MODULE_PATH "${LLVM_CMAKE_DIR}")
include(TableGen)
include(AddLLVM)
include(AddMLIR)

# 1. C++ Runtime Shared Library
add_library(qubit_runtime SHARED runtime/runtime.cpp)
set_target_properties(qubit_runtime PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)

# 2. Core MLIR/LLVM Library (No RTTI/Exceptions to match pre-built MLIR)
add_library(compiler_core STATIC src/CompilerCore.cpp)
target_include_directories(compiler_core PUBLIC
    ${LLVM_INCLUDE_DIRS}
    ${MLIR_INCLUDE_DIRS}
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_compile_definitions(compiler_core PRIVATE ${LLVM_DEFINITIONS})
target_compile_options(compiler_core PRIVATE -fno-rtti -fno-exceptions)

if (TARGET LLVM)
    set(LLVM_LINK_LIBS LLVM)
else()
    llvm_map_components_to_libnames(LLVM_LINK_LIBS core native orcjit support)
endif()

target_link_libraries(compiler_core PUBLIC
    MLIRIR
    MLIRParser
    MLIRPass
    MLIRTransforms
    MLIRExecutionEngine
    MLIRFuncDialect
    MLIRArithDialect
    MLIRLLVMDialect
    MLIRArithToLLVM
    MLIRFuncToLLVM
    MLIRReconcileUnrealizedCasts
    MLIRBuiltinToLLVMIRTranslation
    MLIRLLVMToLLVMIRTranslation
    ${LLVM_LINK_LIBS}
)

# 3. Pybind11 Module (RTTI & Exceptions ON by default)
pybind11_add_module(allen_compiler_cpp src/PyBridge.cpp)
target_include_directories(allen_compiler_cpp PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(allen_compiler_cpp PRIVATE compiler_core)
set_target_properties(allen_compiler_cpp PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)