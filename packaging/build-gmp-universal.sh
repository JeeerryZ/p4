#!/bin/bash
# Builds static universal (x86_64 + arm64) GMP and MPFR for the macOS release.
# Usage: build-gmp-universal.sh <install prefix>
set -euo pipefail

prefix=$(mkdir -p "$1" && cd "$1" && pwd)
work=$(mktemp -d)
cd "$work"

# The code ends up inside the shipped lyapunov_mpf: versions and hashes are
# pinned.  Change both together.
fetch() {
    curl -fsSL --retry 3 -o "$2" "https://ftp.gnu.org/gnu/$1/$2"
    echo "$3  $2" | shasum -a 256 -c -
    tar -xf "$2"
}
fetch gmp gmp-6.3.0.tar.xz a3c2b80201b89e68616f4ad30bc66aee4927c3ce50e33929ca819d5c43538898
fetch mpfr mpfr-4.2.2.tar.xz b67ba0383ef7e8a8563734e2e889ef5ec3c3b898a01d00fa0a6869ad81c6ce01

jobs=$(sysctl -n hw.logicalcpu)
for arch in arm64 x86_64; do
    triple=$arch
    [ "$arch" = arm64 ] && triple=aarch64
    cc="clang -arch $arch -mmacosx-version-min=12.0"
    out="$work/$arch"

    mkdir "gmp-$arch"
    (cd "gmp-$arch" &&
        ../gmp-6.3.0/configure --prefix="$out" --disable-shared --with-pic \
            --build=aarch64-apple-darwin --host="$triple-apple-darwin" \
            CC="$cc" CC_FOR_BUILD=clang CFLAGS=-O2 &&
        make -j"$jobs" && make check -j"$jobs" && make install)

    mkdir "mpfr-$arch"
    (cd "mpfr-$arch" &&
        ../mpfr-4.2.2/configure --prefix="$out" --disable-shared --with-pic \
            --with-gmp="$out" \
            --build=aarch64-apple-darwin --host="$triple-apple-darwin" \
            CC="$cc" CFLAGS=-O2 &&
        make -j"$jobs" && make check -j"$jobs" && make install)
done

mkdir -p "$prefix/lib"
cp -R "$work/arm64/include" "$prefix/"
for lib in libgmp.a libmpfr.a; do
    lipo -create "$work/arm64/lib/$lib" "$work/x86_64/lib/$lib" -output "$prefix/lib/$lib"
    lipo "$prefix/lib/$lib" -verify_arch x86_64 arm64
done
