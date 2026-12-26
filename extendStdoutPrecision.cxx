#include <stdio.h>
#include <iostream>
#include <iomanip>
#include <unistd.h>
#include <sys/time.h>
#include <dlfcn.h>

#ifdef __APPLE__
// No __libc_start_main on macOS: the constructors of the inserted libraries run
// after the initialization of the C++ library and before main.
__attribute__((constructor)) static void extendStdoutPrecision(void){
  std::cout << std::setprecision(17);
}
#else
extern "C" {
  int __libc_start_main(
			int (*main)(int, char **, char **),
			int argc, char **argv,
			int (*init)(int, char **, char **),
			void (*fini)(void),
			void (*rtld_fini)(void),
			void (*stack_end)){
    std::cout << std::setprecision(17);
    typeof(&__libc_start_main)  startMainPtr = (typeof(&__libc_start_main))dlsym(RTLD_NEXT, "__libc_start_main");
    return startMainPtr(main, argc, argv, init, fini, rtld_fini, stack_end);
  }
}
#endif

/*
extern "C" {
  typedef void(*VoidFuncPtr)();
  void _ZNSt8ios_base4InitC1Ev(void){
   VoidFuncPtr  startIOBasePtr = (VoidFuncPtr)dlsym(RTLD_NEXT, "_ZNSt8ios_base4InitC1Ev");
   if(startIOBasePtr!=NULL){
     startIOBasePtr();
     std::cout << std::setprecision(17);
   }
  }
  }*/
