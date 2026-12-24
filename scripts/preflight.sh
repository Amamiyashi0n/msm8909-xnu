#!/usr/bin/env bash
# Preflight environment, .agent policy & repository layout health check (./xnu.sh doctor).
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
check_path "Userland / iOS Tree" "${IOS_DIR}"
check_path "900e Reset Tool" "${ROOT_DIR}/boot/aboot-restore/sahara_reset_900e.py"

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

# Check 16: Zero-Manual-Reset & Repo-Hygiene Policy Guard (7/7 docs across .agent/ and docs/)
missing_policy=0
for doc in .agent/README.md .agent/context.md docs/architecture-and-abi.md docs/progress.md docs/aboot-fastboot-restore.md docs/history-bringup/NEXT-SESSION.md docs/history-bringup/PROGRESS.md; do
  p="${ROOT_DIR}/${doc}"
  if [ ! -f "${p}" ] || ! grep -q "尽量不要我进行手动重启操作" "${p}" || ! grep -Eq "乱放|仓库文件" "${p}"; then
    echo "  [FAIL] ${doc} missing zero-manual-reset or repo-hygiene mandate" >&2
    missing_policy=$((missing_policy + 1))
  fi
done
if [ "${missing_policy}" -eq 0 ]; then
  echo "  [OK]   Policy Guard: 7/7 docs (.agent/ + docs/) enforce zero-manual-reset & repo rules"
  ok=$((ok + 1))
else
  fail=$((fail + 1))
fi

# Check 17: Repository Layout Hygiene Guard (no misplaced/stray files)
stray_root="$(find "${ROOT_DIR}" -maxdepth 1 -type f ! -name "xnu.sh" ! -name "Makefile" ! -name "README.md" ! -name ".gitignore" ! -name ".gitmodules" 2>/dev/null || true)"
stray_junk="$(find "${ROOT_DIR}/.agent" "${ROOT_DIR}/docs" "${ROOT_DIR}/scripts" "${IOS_DIR}" "${ROOT_DIR}/boot" "${ROOT_DIR}/artifacts" -not -path '*/.git/*' \( -name "*.bak" -o -name "*.orig" -o -name "*.tmp" -o -name "*.o" -o -name "*.macho" -o -name ".agent-tmp" \) 2>/dev/null || true)"
if [ -z "${stray_root}" ] && [ -z "${stray_junk}" ] && [ ! -e "${ROOT_DIR}/.agent-tmp" ]; then
  echo "  [OK]   Repo Layout Hygiene: 0 misplaced root files, 0 stray scratch/backup files"
  ok=$((ok + 1))
else
  echo "  [FAIL] Repo Layout Hygiene: stray files detected: ${stray_root} ${stray_junk}" >&2
  fail=$((fail + 1))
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
for g in $(find "${ROOT_DIR}" -maxdepth 4 -name ".git" | sort); do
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
