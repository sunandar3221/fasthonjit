import subprocess
import sys
import time
import os

if len(sys.argv) < 2:
    print("Usage: python run_ci_tests.py <fasthonjit_binary>")
    sys.exit(1)

BIN = sys.argv[1]
IS_WIN = os.name == "nt"

def run_cmd(cmd):
    t0 = time.perf_counter()
    res = subprocess.run(cmd, capture_output=True, text=True)
    dt = time.perf_counter() - t0
    return res.returncode, res.stdout, res.stderr, dt

def test_parity(script):
    print(f"\n=== Testing {script} (JIT vs VM vs AOT) ===")
    rc_jit, out_jit, err_jit, t_jit = run_cmd([BIN, script])
    if rc_jit != 0:
        print(f"JIT FAILED ({rc_jit}):\n{err_jit}")
        sys.exit(1)

    rc_vm, out_vm, err_vm, t_vm = run_cmd([BIN, "--no-jit", script])
    if rc_vm != 0:
        print(f"VM FAILED ({rc_vm}):\n{err_vm}")
        sys.exit(1)

    aot_out_bin = "ci_aot_test.exe" if IS_WIN else "./ci_aot_test"
    rc_build, _, err_build, t_build = run_cmd([BIN, "build", script, "-o", aot_out_bin])
    if rc_build != 0:
        print(f"AOT BUILD FAILED ({rc_build}):\n{err_build}")
        sys.exit(1)

    rc_aot, out_aot, err_aot, t_aot = run_cmd([aot_out_bin])
    if os.path.exists(aot_out_bin):
        os.remove(aot_out_bin)
    if rc_aot != 0:
        print(f"AOT RUN FAILED ({rc_aot}):\n{err_aot}")
        sys.exit(1)

    if out_jit != out_vm:
        print("MISMATCH JIT vs VM!")
        print("--- JIT ---\n" + out_jit)
        print("--- VM ---\n" + out_vm)
        sys.exit(1)

    if out_jit != out_aot:
        print("MISMATCH JIT vs AOT!")
        print("--- JIT ---\n" + out_jit)
        print("--- AOT ---\n" + out_aot)
        sys.exit(1)

    print(f"PASS! Timing: JIT={t_jit:.4f}s | VM={t_vm:.4f}s | AOT_run={t_aot:.4f}s (build={t_build:.2f}s)")
    print(out_jit.strip())

test_parity("tests/test_bugs_and_syntax.fsn")
test_parity("tests/test_perf_ci.fsn")

for smoke in [
    "tests/test_all_features.fsn",
    "tests/test_v2_features.fsn",
    "tests/test_parser_stress.fsn",
    "tests/test_variable_multiline_end.fsn",
]:
    rc, _, err, dt = run_cmd([BIN, smoke])
    if rc != 0:
        print(f"SMOKE TEST {smoke} FAILED:\n{err}")
        sys.exit(1)
    print(f"SMOKE PASS: {smoke} ({dt:.4f}s)")

print("\nALL CI TESTS PASSED!")
