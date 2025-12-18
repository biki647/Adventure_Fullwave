# ADVENTURE_FullWave（日本語）

## ビルド要件

- CMake 3.16+ と C コンパイラ（GCC/Clang）。
- ADVENTURE IO が `ADV_ROOT` にインストール済み（既定: `$HOME/ADVENTURE`）。
  - ヘッダ: `$(ADV_ROOT)/include`（`Adv/AdvDocument.h` を含む）。
  - ライブラリ: `$(ADV_ROOT)/lib/libAdvBase.a`, `libAdvDocIO.a`, `libAdvFileIO.a`。
- MPI ビルド時（並列/階層）は MPI C ツールチェーン（`mpicc`）。

## 構成とビルド（シングルモード）

```bash
mkdir -p build && cd build
cmake .. \
  -DCMAKE_BUILD_TYPE=Release \
  -DBUILD_PARALLEL=OFF -DBUILD_HIERARCHICAL=OFF \
  -DADV_ROOT=/path/to/ADVENTURE   # 既定は $HOME/ADVENTURE
cmake --build . -j
```

生成物（`build/`）: `adv_makefem`, `adv_makeUCD`, `adv_makepml`, `adv_chpch`, `adv_fullwave-s` ほか静的ライブラリ。

## 並列 / 階層ビルド（MPI）

```bash
cmake -S . -B build \
  -DBUILD_PARALLEL=ON -DBUILD_HIERARCHICAL=ON \
  -DADV_ROOT=/path/to/ADVENTURE
cmake --build build -j
```

`adv_fullwave-p` および/または `adv_fullwave-h` を生成（MPI 必須）。

## インストール

既定では `$(ADV_ROOT)/bin` にインストールします。

```bash
cmake --install build
# インストール先を変える場合
cmake -S . -B build -DCMAKE_INSTALL_PREFIX=/opt/ADVENTURE
cmake --build build -j && cmake --install build
```

## 設定メモ

- ADVENTURE の場所は `-DADV_ROOT=/custom/path` で変更可能。
- ADVENTURE 側で追加のシステムライブラリが必要な場合は、
  `-DADV_EXTRA_LIBS="-lz -lpthread"` のように指定してください。
- MPI を使わないビルドでは `-DBUILD_PARALLEL=OFF -DBUILD_HIERARCHICAL=OFF` を推奨。
