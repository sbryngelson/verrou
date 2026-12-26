/*
  Interposition of the libm on macOS (included by interlibmath.cxx).

  With the two-level namespace of macOS, a function defined by a library of
  DYLD_INSERT_LIBRARIES does not replace the function of the same name of the libm.
  The replacements are named vr_interp_* (see VR_FCT), and given to dyld in the section
  __interpose. dyld does not apply them to the library which defines them: here the
  address of sin is always the address of the function of the libm.

  long double is binary64: the *l functions are replaced by the double functions.
*/

#define VR_LIST_REAL(DO)						\
  DO(acos) DO(acosh) DO(asin) DO(asinh) DO(atan) DO(atanh) DO(cbrt) DO(erf) DO(exp) \
  DO(exp2) DO(expm1) DO(log) DO(log10) DO(log1p) DO(log2) DO(tgamma) DO(lgamma) \
  DO(sin) DO(sinh) DO(cos) DO(cosh) DO(sqrt) DO(tan) DO(tanh)		\
  DO(atan2) DO(hypot) DO(pow) DO(fdim) DO(fma)

// cpow is not in the list : interlibmath.cxx declares it with one argument
#define VR_LIST_COMPLEX(DO)						\
  DO(cexp) DO(clog) DO(csqrt) DO(csin) DO(ccos) DO(ctan) DO(casin) DO(cacos) DO(catan) \
  DO(csinh) DO(ccosh) DO(ctanh) DO(casinh) DO(cacosh) DO(catanh)

// Only the double version exists in the libm of macOS
#define VR_LIST_BESSEL(DO) DO(j0) DO(j1) DO(y0) DO(y1) DO(jn) DO(yn)

// Address of a function of the libm, whatever its overloads in C++
#define VR_REAL(SYMBOL) vr_real_##SYMBOL
#define VR_DECL(SYMBOL) extern "C" void VR_REAL(SYMBOL)() __asm__("_" #SYMBOL);
#define VR_DECL_ALL(FCT) VR_DECL(FCT##f) VR_DECL(FCT) VR_DECL(FCT##l)
VR_LIST_REAL(VR_DECL_ALL)
VR_LIST_COMPLEX(VR_DECL_ALL)
VR_LIST_BESSEL(VR_DECL)
VR_DECL(__exp10)
VR_DECL(__exp10f)
VR_DECL(__sincos_stret)
VR_DECL(__sincosf_stret)

// The missing float versions are needed by --float=yes
#define VR_FLOAT_BESSEL(FCT)						\
  static float vr_float_##FCT(float a){return (float)((double(*)(double))&VR_REAL(FCT))((double)a);}
#define VR_FLOAT_BESSELN(FCT)						\
  static float vr_float_##FCT(int n, float a){return (float)((double(*)(int,double))&VR_REAL(FCT))(n,(double)a);}
VR_FLOAT_BESSEL(j0)
VR_FLOAT_BESSEL(j1)
VR_FLOAT_BESSEL(y0)
VR_FLOAT_BESSEL(y1)
VR_FLOAT_BESSELN(jn)
VR_FLOAT_BESSELN(yn)

void* darwin_libm_symbol(const char* name){
  static const struct{ const char* name; void* address;} symbolTab[]={
#define VR_SYMBOL(FCT) {#FCT, (void*)&VR_REAL(FCT)},
#define VR_SYMBOL_ALL(FCT) VR_SYMBOL(FCT##f) VR_SYMBOL(FCT) VR_SYMBOL(FCT##l)
#define VR_SYMBOL_BESSEL(FCT) {#FCT "f", (void*)&vr_float_##FCT}, VR_SYMBOL(FCT) {#FCT "l", (void*)&VR_REAL(FCT)},
    VR_LIST_REAL(VR_SYMBOL_ALL)
    VR_LIST_COMPLEX(VR_SYMBOL_ALL)
    VR_LIST_BESSEL(VR_SYMBOL_BESSEL)
    {"exp10f",(void*)&VR_REAL(__exp10f)},
    {"exp10", (void*)&VR_REAL(__exp10)},
    {"exp10l",(void*)&VR_REAL(__exp10)},
    // never called, see VR_LIST_COMPLEX
    {"cpowf", (void*)&abort},
    {"cpow",  (void*)&abort},
    {"cpowl", (void*)&abort}
  };
  for(size_t i=0; i< sizeof(symbolTab)/sizeof(symbolTab[0]); i++){
    if(strcmp(symbolTab[i].name, name)==0){
      return symbolTab[i].address;
    }
  }
  return NULL;
}

// clang replaces the calls to sin(x) and cos(x) by one call to these functions:
// the results are returned in two registers
struct vr_sincos_t{ double sin; double cos;};
struct vr_sincosf_t{ float sin; float cos;};
extern "C"{
  vr_sincos_t vr_interp_sincos_stret(double x){
    vr_sincos_t res;
    res.sin=VR_FCT(sin)(x);
    res.cos=VR_FCT(cos)(x);
    return res;
  }
  vr_sincosf_t vr_interp_sincosf_stret(float x){
    vr_sincosf_t res;
    res.sin=VR_FCT(sinf)(x);
    res.cos=VR_FCT(cosf)(x);
    return res;
  }
}

struct vr_interpose_t{ void* replacement; void* replacee;};
__attribute__((used, section("__DATA,__interpose")))
static const vr_interpose_t vr_interposeTab[]={
#define VR_INTERPOSE(REPLACEMENT, SYMBOL) {(void*)&REPLACEMENT, (void*)&VR_REAL(SYMBOL)},
#define VR_INTERPOSE_REAL(FCT)			\
  VR_INTERPOSE(vr_interp_##FCT##f, FCT##f)	\
  VR_INTERPOSE(vr_interp_##FCT, FCT)		\
  VR_INTERPOSE(vr_interp_##FCT, FCT##l)
#define VR_INTERPOSE_DOUBLE(FCT) VR_INTERPOSE(vr_interp_##FCT, FCT)
  VR_LIST_REAL(VR_INTERPOSE_REAL)
  VR_LIST_COMPLEX(VR_INTERPOSE_REAL)
  VR_LIST_BESSEL(VR_INTERPOSE_DOUBLE)
  VR_INTERPOSE(vr_interp_exp10f, __exp10f)
  VR_INTERPOSE(vr_interp_exp10, __exp10)
  VR_INTERPOSE(vr_interp_sincosf_stret, __sincosf_stret)
  VR_INTERPOSE(vr_interp_sincos_stret, __sincos_stret)
};
