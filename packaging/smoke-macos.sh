#!/bin/bash
# Runs the bundled binaries on the architecture of this machine.
# Usage: smoke-macos.sh <P4.app> <repository root>
set -euo pipefail

bin=$(cd "$1/Contents/MacOS" && pwd)
data=$(cd "$2/tests/data_lyap" && pwd)
work=$(mktemp -d)
cd "$work"
uname -m

# MPFR rounds correctly, so every architecture must print the same digits
"$bin/lyapunov_mpf" "$data/in_mpf.txt" out.txt MAPLE
diff "$data/expected_mpf.txt" out.txt

# the window must come up and stay up
HOME="$work" "$bin/p4" > p4.log 2>&1 &
pid=$!
sleep 10
if ! kill -0 "$pid" 2>/dev/null; then
    cat p4.log
    echo "p4 did not stay running"
    exit 1
fi
kill "$pid"
echo "smoke test passed"
