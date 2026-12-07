#!/usr/bin/env bash
# Preflight environment & repository health check (./xnu.sh doctor).
set -euo pipefail

# shellcheck source=lib/common.sh
source "$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/lib/common.sh"

ok=0
fail=0

check_path() {
  local label="$1"
  local path="$2"
  if [ -e "${path}" ]; then
    echo "  [OK]   ${label}: ${path}"
    ok=$((ok + 1))
  else
    echo "  [FAIL] ${label}: MISSING (${path})" >&2
    fail=$((fail + 1))
  fi
}

echo "=== MSM8909 XNU-10063 Preflight Doctor ==="
check_path "Toolchain Env" "${TOOLCHAIN_ENV}"
check_path "Fastboot" "${FASTBOOT}"
check_path "Stock Boot Ref" "${STOCK_BOOT_REF}"
check_path "XNU Kernel Tree" "${XNU_SRC}"
check_path "Loader Repo" "${UNIXNU_DIR}"
check_path "Userland Tree" "${USERLAND_DIR}"
check_path "900e Reset Tool" "${ROOT_DIR}/.agent/aboot-restore/sahara_reset_900e.py"

if [ -f "${TOOLCHAIN_ENV}" ]; then
  load_toolchain
  for tool in clang ld llvm-objdump python3 make flex bison m4; do
    if command -v "${tool}" >/dev/null 2>&1; then
      echo "  [OK]   Tool '${tool}': $(command -v "${tool}")"
      ok=$((ok + 1))
    else
      echo "  [FAIL] Tool '${tool}': NOT IN PATH" >&2
      fail=$((fail + 1))
    fi
  done
fi

echo "--- Device & Cache Hygiene ---"
if [ -x "${FASTBOOT}" ]; then
  devs="$("${FASTBOOT}" devices 2>/dev/null | tr '\n' ' ' || true)"
  echo "  Fastboot Devices : ${devs:-(none detected)}"
fi
tmp_leaks="$(find /tmp -maxdepth 1 \( -name "msm-xnu-stage.*" -o -name "xnu*log" -o -name "make_*.log" -o -name "dyld_*" -o -name "libsys_*" -o -name "sysinfo_*" -o -name "launchd_*" -o -name "xnuloader*" \) 2>/dev/null | wc -l)"
echo "  /tmp Leak Count  : ${tmp_leaks} files"
echo "  XNU BUILD Cache  : $(du -sh "${XNU_SRC}/BUILD" 2>/dev/null | awk '{print $1}' || echo '0B')"

echo "--- Git Worktree Hygiene ---"
dirty=0
for g in $(find "${ROOT_DIR}" -maxdepth 3 -name ".git" | sort); do
  d="$(dirname "${g}")"
  st="$(git -C "${d}" status --porcelain 2>/dev/null || true)"
  if [ -n "${st}" ]; then
    rel="${d#${ROOT_DIR}}"
    rel="${rel#/}"
    echo "  [DIRTY] ${rel:-.}"
    dirty=$((dirty + 1))
  fi
done
if [ "${dirty}" -eq 0 ]; then
  echo "  [OK]   All nested git repos are clean."
fi

echo "=== Summary: ${ok} checks passed, ${fail} failed ==="
test "${fail}" -eq 0
