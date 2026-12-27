# Verrou on macOS (Apple silicon)

Upstream Valgrind does not support macOS on arm64. This port uses the
[macOS fork](https://github.com/LouisBrunner/valgrind-macos), with a few fixes
which are commits of its `verrou-port` branch.

## Build

Verrou is a tool of Valgrind: both are built together. This repository goes in the
directory `verrou/` of the Valgrind tree, which already contains the Verrou patches.

    brew install autoconf automake m4 gcc
    git clone -b verrou-port https://github.com/sbryngelson/valgrind-macos.git verrou-macos
    cd verrou-macos
    git clone -b macos-arm64 https://github.com/sbryngelson/verrou.git verrou
    ./autogen.sh
    ./configure --enable-only64bit --with-verrou-denorm-hack=all --prefix=$PWD/inst
    make -j6 && make install

Requirements: the command line tools (`xcode-select --install`) or Xcode, and
autoconf, automake and m4 from Homebrew. If `xcrun --show-sdk-version` fails,
select a complete Xcode with `DEVELOPER_DIR`.

`--with-verrou-denorm-hack=all` is not the default (`float`). Without it, a product of
two `double` which underflows becomes NaN about half of the time with the `random`
rounding modes. The part for `double` is described as experimental in `README.md`.

Tested on an M5 Pro (macOS 27.3) and an M1 Pro (macOS 27.3.1).

Optional: GCC (`brew install gcc`). clang has no 128-bit floating-point type on
macOS, so the files which need it are compiled with GCC. Without GCC, the
`mcaquad` backend and `--libm=instrumented` are not available. `configure` looks
for `gcc-12` to `gcc-17`; another one can be given with `VERROU_QUAD_CC`.

## Use

    source inst/env.sh
    verrou --rounding-mode=random ./program
    verrou_dd_line --nruns=6 --num-threads=4 ./ddRun.sh ./ddCmp.py

Compile the program with `-g`. The first run of a program also creates its
`.dSYM` directory.

## Differences with Linux

- `libsystem_m` (libm) and `libsystem_c` are excluded by default. The `printf` and
  `strtod` of macOS use floating-point operations, so without this exclusion the
  displayed results are perturbed too. `--libm=manual_exclude` removes it.
- With `--libm=instrumented`, the libm functions are replaced with the interposition
  of dyld. `long double` is `double` on this platform: `sinl` is counted and
  instrumented as `sin`. It is available for arm64 programs, not for the arm64e
  programs of the system (`/bin`, `/usr/bin`).
- Clang fuses `a*b+c` into an FMA by default. Use `-ffp-contract=off` to compare
  with a build without FMA.
- Valgrind does not decode the SME and AMX instructions. They are hidden from the
  program, so that Accelerate (BLAS, LAPACK, and NumPy which uses them) selects its
  NEON code: Verrou perturbs this code, not the one used outside of Valgrind. A
  program which executes SME instructions without a test of the CPU stops with
  SIGILL.
- `python3` (Homebrew and `/usr/bin`) is a launcher which starts another program.
  Use `--trace-children=yes`, or the interpreter of a `uv` environment.
- As on Linux, the core of NumPy (`_multiarray_umath`: `np.sum`, `a+b`, `np.exp`,
  ...) is excluded by default; the BLAS and LAPACK calls are perturbed. To perturb
  it too, use `--libm=manual_exclude --exclude=FILE` with these lines in `FILE`
  (separated by a tabulation):

      *	*/libsystem_m.dylib
      *	*/libsystem_c.dylib

- The code running on the GPU (Metal) is not instrumented.
