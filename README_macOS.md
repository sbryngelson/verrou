# Verrou on macOS (Apple silicon)

Upstream Valgrind does not support macOS on arm64. This port uses the
[macOS fork](https://github.com/LouisBrunner/valgrind-macos), with a few fixes
which are commits of its `verrou-port` branch.

## Build

From the root of the patched Valgrind tree, which contains this directory as `verrou/`:

    ./autogen.sh
    ./configure --enable-only64bit --prefix=$PWD/inst
    make -j6 && make install

Requirements: Xcode, and autoconf and automake from Homebrew. If `xcrun
--show-sdk-version` fails, select a complete Xcode with `DEVELOPER_DIR`.

## Use

    source inst/env.sh
    verrou --rounding-mode=random ./program
    verrou_dd_line --nruns=6 --num-threads=4 ./ddRun.sh ./ddCmp.py

Compile the program with `-g`. The first run of a program also creates its
`.dSYM` directory.

## Differences with Linux

- `--libm=instrumented` is refused: there is no type wider than `double` to
  compute the rounding error of the libm functions.
- The `mcaquad` backend is not available (no quadmath). `verrou`, `vprec` and
  `checkdenorm` are.
- `libsystem_m` (libm) and `libsystem_c` are excluded by default. The `printf` and
  `strtod` of macOS use floating-point operations, so without this exclusion the
  displayed results are perturbed too. `--libm=manual_exclude` removes it.
- Clang fuses `a*b+c` into an FMA by default. Use `-ffp-contract=off` to compare
  with a build without FMA.
- Programs which use the SME instructions stop with SIGILL. This concerns
  Accelerate (BLAS, LAPACK) for matrices which are not small, so also the NumPy
  wheels for macOS 14 and later. Use OpenBLAS; for NumPy:

      uv pip install --python-platform aarch64-apple-darwin numpy
