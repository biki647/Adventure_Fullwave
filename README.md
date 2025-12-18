# ADVENTURE_FullWave

## Build Requirements

- CMake 3.16+ and a C compiler (GCC/Clang).
- ADVENTURE IO installed at `ADV_ROOT` (default: `$HOME/ADVENTURE`).
  - Headers: `$(ADV_ROOT)/include` (must contain `Adv/AdvDocument.h`).
  - Libraries: `$(ADV_ROOT)/lib/libAdvBase.a`, `libAdvDocIO.a`, `libAdvFileIO.a`.
- Optional for MPI builds: an MPI C toolchain (`mpicc`).

## Configure and Build (Single Mode)

```bash
mkdir -p build && cd build
cmake .. \
  -DCMAKE_BUILD_TYPE=Release \
  -DBUILD_PARALLEL=OFF -DBUILD_HIERARCHICAL=OFF \
  # optionally override ADVENTURE location
  -DADV_ROOT=/path/to/ADVENTURE

cmake --build . -j
```

Outputs (in `build/`): `adv_makefem`, `adv_makeUCD`, `adv_makepml`, `adv_chpch`, `adv_fullwave-s` and static libs.

## Parallel / Hierarchical Builds (MPI)

```bash
cmake -S . -B build \
  -DBUILD_PARALLEL=ON -DBUILD_HIERARCHICAL=ON \
  -DADV_ROOT=/path/to/ADVENTURE
cmake --build build -j
```

Produces `adv_fullwave-p` and/or `adv_fullwave-h` (MPI required).

## Install Binaries

By default installs to `$(ADV_ROOT)/bin`.

```bash
cmake --install build
# or choose a different prefix
cmake -S . -B build -DCMAKE_INSTALL_PREFIX=/opt/ADVENTURE
cmake --build build -j && cmake --install build
```

## Configuration Notes

- Change ADVENTURE path: pass `-DADV_ROOT=/custom/path` at configure time.
- If your ADVENTURE build needs extra system libs, add them via
  `-DADV_EXTRA_LIBS="-lz -lpthread"`.
