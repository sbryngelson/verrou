/* Stand-in for the glibc header on macOS arm64, where clang has no IEEE
   binary128 type. long double is binary64 there: this alias only lets the
   shared interflop headers compile, and must not be used for computations.
   The only computation in binary128 (round_binary_denormal in the VPREC
   backend) has its own version for macOS. */
#ifndef VERROU_DARWIN_FLOATN_H
#define VERROU_DARWIN_FLOATN_H

#define _Float128 long double

#endif
