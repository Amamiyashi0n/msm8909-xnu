#!/usr/bin/env bash
# Artifact status, milestone archival/pruning, and cache hygiene operations.
set -euo pipefail

# shellcheck source=lib/common.sh
source "$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/lib/common.sh"

cmd_status() {
  sweep_stray_caches
  echo "=== MSM8909 XNU-10063 Workspace Status ==="
  echo -n "Fastboot Device : "
  "${FASTBOOT}" devices 2>/dev/null | tr '\n' ' '; echo ""
  if [ -f "${LATEST_IMG}" ]; then
    echo "Latest Image    : $(sha256sum "${LATEST_IMG}" | awk '{print $1}') ($(du -h "${LATEST_IMG}" | awk '{print $1}'))"
  else
    echo "Latest Image    : (not built)"
  fi
  local ms_cnt
  ms_cnt="$(find "${MILESTONE_DIR}" -maxdepth 1 -name "xnu-boot-*-verified.img" 2>/dev/null | wc -l)"
  echo "Milestone Imgs  : ${ms_cnt} archived in artifacts/milestones/ ($(du -sh "${MILESTONE_DIR}" 2>/dev/null | awk '{print $1}'))"
  echo "Rescue Imgs     : $(du -sh "${RESCUE_DIR}" 2>/dev/null | awk '{print $1}') in artifacts/rescue/"
  echo "XNU BUILD Cache : $(du -sh "${XNU_SRC}/BUILD" 2>/dev/null | awk '{print $1}' || echo '0B') (incremental kernel objects)"
  local tmp_leaks
  tmp_leaks="$(find /tmp -maxdepth 1 \( -name "msm-xnu-stage.*" -o -name "xnu*log" -o -name "make_*.log" -o -name "dyld_*" -o -name "libsys_*" -o -name "sysinfo_*" -o -name "launchd_*" -o -name "xnuloader*" \) 2>/dev/null | wc -l)"
  echo "/tmp Leak Count : ${tmp_leaks} files"
}

cmd_prune_milestones() {
  local keep="${1:-${MAX_MILESTONE_IMGS}}"
  mkdir -p "${MILESTONE_DIR}"
  mapfile -t imgs < <(ls -1v "${MILESTONE_DIR}"/xnu-boot-*-verified.img 2>/dev/null || true)
  local total="${#imgs[@]}"
  if [ "${total}" -gt "${keep}" ]; then
    local del_cnt=$((total - keep))
    for ((i = 0; i < del_cnt; i++)); do
      echo "Pruning older milestone binary (hash preserved in SHA256SUMS): ${imgs[$i]}"
      rm -f "${imgs[$i]}"
    done
  fi
}

cmd_archive() {
  local m_id="${1:-}"
  test -n "${m_id}" || { echo "Usage: ./xnu.sh archive <MILESTONE_NUM> [--prune]" >&2; exit 1; }
  test -f "${LATEST_IMG}" || { echo "[ERROR] Build image first" >&2; exit 1; }
  mkdir -p "${MILESTONE_DIR}"
  local dst="${MILESTONE_DIR}/xnu-boot-${m_id}-verified.img"
  cp -f "${LATEST_IMG}" "${dst}"
  local sum_line
  sum_line="$(cd "${MILESTONE_DIR}" && sha256sum "xnu-boot-${m_id}-verified.img")"
  touch "${MILESTONE_DIR}/SHA256SUMS"
  grep -v "xnu-boot-${m_id}-verified.img" "${MILESTONE_DIR}/SHA256SUMS" > "${MILESTONE_DIR}/SHA256SUMS.tmp" || true
  echo "${sum_line}" >> "${MILESTONE_DIR}/SHA256SUMS.tmp"
  sort -k2 "${MILESTONE_DIR}/SHA256SUMS.tmp" > "${MILESTONE_DIR}/SHA256SUMS"
  rm -f "${MILESTONE_DIR}/SHA256SUMS.tmp"
  echo "Archived: ${sum_line}"
  if [ "${2:-}" = "--prune" ]; then
    cmd_prune_milestones "${MAX_MILESTONE_IMGS}"
  fi
}

cmd_clean() {
  local deep="${1:-}"
  echo "Sweeping ephemeral /tmp XNU artifacts, __pycache__, and legacy probe outputs..."
  rm -rf /tmp/msm-xnu-stage.* /tmp/xnuloader10063 2>/dev/null || true
  find "${ROOT_DIR}" -name "__pycache__" -type d -exec rm -rf {} + 2>/dev/null || true
  rm -rf "${UNIXNU_DIR}/out/probe"* 2>/dev/null || true
  if [ "${deep}" = "--deep" ]; then
    echo "Deep-cleaning XNU kernel BUILD directory (${XNU_SRC}/BUILD)..."
    rm -rf "${XNU_SRC}/BUILD"
  fi
  echo "Clean complete."
}

action="${1:-status}"
shift || true
case "${action}" in
  status) cmd_status ;;
  archive) cmd_archive "${1:-}" "${2:-}" ;;
  prune) cmd_prune_milestones "${1:-${MAX_MILESTONE_IMGS}}" ;;
  clean) cmd_clean "${1:-}" ;;
  *) echo "Usage: scripts/manage-artifacts.sh {status|archive|prune|clean}" >&2; exit 1 ;;
esac
