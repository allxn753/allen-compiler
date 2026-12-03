#include <cstdint>
#include <cstdio>

// Just a test function 
extern "C" int64_t __qubit_test(
    int64_t *allocated_ptr,
    int64_t *aligned_ptr,
    int64_t offset,
    int64_t size0,
    int64_t stride0
) {
    int64_t *data = aligned_ptr + offset;
    return data[0] * 100 + 7;
}

// taking in an array with 2 elements representing a qubit state and applying NOT
extern "C" void __qubit_NOT(
    int64_t *allocated_ptr,
    int64_t *aligned_ptr,
    int64_t offset,
    int64_t size0,
    int64_t stride0
) {
    int64_t *data = aligned_ptr + offset;
    int64_t temp = data[0];
    data[0] = data[1 * stride0];
    data[1 * stride0] = temp;

}