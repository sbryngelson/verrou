/* On macOS fpclassify() calls these libc functions, but a valgrind tool is not
   linked with the libc. */
#include <math.h>
#include <stdint.h>

int __fpclassifyf(float x) {
  union { float f; uint32_t u; } v = {.f = x};
  const uint32_t e = (v.u >> 23) & 0xffu;
  const uint32_t m = v.u & 0x7fffffu;
  if (e == 0xffu) return m ? FP_NAN : FP_INFINITE;
  if (e == 0) return m ? FP_SUBNORMAL : FP_ZERO;
  return FP_NORMAL;
}

int __fpclassifyd(double x) {
  union { double d; uint64_t u; } v = {.d = x};
  const uint64_t e = (v.u >> 52) & 0x7ffull;
  const uint64_t m = v.u & 0xfffffffffffffull;
  if (e == 0x7ffull) return m ? FP_NAN : FP_INFINITE;
  if (e == 0) return m ? FP_SUBNORMAL : FP_ZERO;
  return FP_NORMAL;
}
