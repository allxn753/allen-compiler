import ctypes
import os
import sys

build_dir = os.path.abspath("build")
sys.path.insert(0, build_dir)

import allen_compiler_cpp

ext = ".dylib" if sys.platform == "darwin" else ".so"
rt_path = os.path.join(build_dir, f"libqubit_runtime{ext}")

mlir_string = """
module {
    func.func private @__qubit_NOT(memref<2xi64>)
    func.func private @__qubit_test(memref<2xi64>) -> i64

    func.func @qubit_transform(%a : memref<2xi64>) -> i64 {
        func.call @__qubit_NOT(%a) : (memref<2xi64>) -> ()
        %res = func.call @__qubit_test(%a) : (memref<2xi64>) -> (i64)
        func.return %res : i64
    }
}
"""

ptr = allen_compiler_cpp.compile_and_get_ptr(mlir_string, "qubit_transform", rt_path)

QubitArray = ctypes.c_int64 * 2
arr = QubitArray(0, 1)
arr_ptr = ctypes.cast(arr, ctypes.POINTER(ctypes.c_int64))

fn = ctypes.CFUNCTYPE(
    ctypes.c_int64,
    ctypes.POINTER(ctypes.c_int64),
    ctypes.POINTER(ctypes.c_int64),
    ctypes.c_int64,
    ctypes.c_int64,
    ctypes.c_int64,
)(ptr)

result = fn(arr_ptr, arr_ptr, 0, 2, 1)

print(f"Mutated array after __qubit_NOT: {list(arr)}")
print(f"Result from __qubit_test: {result}")