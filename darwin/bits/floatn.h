/* Stand-in for the glibc header on macOS arm64, where clang has no IEEE
   binary128 type. long double is binary64 there: this alias only lets the
   shared interflop headers compile. No binary128 function is called by the
   backends for float and double operations. */
#ifndef VERROU_DARWIN_FLOATN_H
#define VERROU_DARWIN_FLOATN_H

#define _Float128 long double

#endif
