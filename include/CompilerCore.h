#pragma once
#include <cstdint>
#include <string>

// This function takes in the MLIR and outputs the ptr to the compiled function
uintptr_t compileMLIRAndGetPtr(const std::string &mlirText,
                               const std::string &funcName,
                               const std::string &runtimeLibPath, 
                               std::string &errMsg);