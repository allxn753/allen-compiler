#include "CompilerCore.h"
#include <pybind11/pybind11.h>
#include <stdexcept>

namespace py = pybind11;

PYBIND11_MODULE(allen_compiler_cpp, m) {
    m.def("compile_and_get_ptr",
          [](const std::string &mlirText,
             const std::string &funcName,
             const std::string &runtimePath) {
              std::string errMsg;
              uintptr_t ptr = compileMLIRAndGetPtr(mlirText, funcName, runtimePath, errMsg);
              if (ptr == 0) {
                  throw std::runtime_error("JIT Compilation Error: " + errMsg);
              }
              return ptr;
          });
}