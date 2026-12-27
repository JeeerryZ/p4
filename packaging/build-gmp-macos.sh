#!/bin/bash
# Builds and tests static GMP and MPFR for the architecture of this machine.
# Built natively, so that "make check" tests what will be shipped.
# Usage: build-gmp-macos.sh <install prefix>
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
arch=$(uname -m)
triple=$arch
[ "$arch" = arm64 ] && triple=aarch64
# The generic triple keeps GMP from tuning itself for the CPU of this machine,
# which older Macs may not have.
# On Intel the assembly routines of GMP 6.3.0, configured this way, abort or
# loop in "make check" with Apple clang: use the C code there.
asm=
[ "$arch" = x86_64 ] && asm=--disable-assembly
target="--build=$triple-apple-darwin --host=$triple-apple-darwin"
cc="clang -mmacosx-version-min=12.0"

mkdir gmp
(cd gmp &&
    ../gmp-6.3.0/configure --prefix="$prefix" --disable-shared --with-pic \
        $asm $target CC="$cc" CFLAGS=-O2 &&
    make -j"$jobs" && make check -j"$jobs" && make install)

mkdir mpfr
(cd mpfr &&
    ../mpfr-4.2.2/configure --prefix="$prefix" --disable-shared --with-pic \
        --with-gmp="$prefix" $target CC="$cc" CFLAGS=-O2 &&
    make -j"$jobs" && make check -j"$jobs" && make install)
