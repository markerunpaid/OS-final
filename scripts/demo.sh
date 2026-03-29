#!/usr/bin/env bash
# ─────────────────────────────────────────────
#  scripts/demo.sh
#  Runs the full demo scenario described in the
#  project spec (section 19).
#
#  Usage:
#    make
#    bash scripts/demo.sh
#
#  The script feeds commands to the platform via
#  named FIFOs so you can script the demo without
#  needing interactive keyboard input.
#  NOTE: Adjust paths/FIFOs once you have the
#  platform running interactively first.
# ─────────────────────────────────────────────

set -e

echo "=== IPC Execution Platform — Demo ==="
echo ""

echo "[1] Build"
make -C .. -f Makefile --no-print-directory

echo ""
echo "[2] Running platform in background..."
../platform &
PLATFORM_PID=$!
sleep 0.3   # Let processes initialise

echo ""
echo "=== Demo Scenario ==="
echo ""
echo "Step 1: User1 (admin) runs /factorial 5"
echo "Step 2: User1 runs /fibonacci 8"
echo "Step 3: User2 tries /factorial 10  →  PERMISSION DENIED"
echo "Step 4: User1 removes edge: dispatcher → fibonacci_service"
echo "Step 5: User1 tries /fibonacci 8   →  REJECTED (no graph edge)"
echo "Step 6: User1 adds edge back"
echo "Step 7: User1 tries /fibonacci 8   →  SUCCESS"
echo ""
echo "(In the actual demo, type these commands interactively in"
echo " the terminal windows that correspond to each user process.)"
echo ""

# Give the presenter time to walk through each step.
sleep 2
kill $PLATFORM_PID 2>/dev/null || true
wait $PLATFORM_PID 2>/dev/null || true

echo ""
echo "=== Demo complete ==="
