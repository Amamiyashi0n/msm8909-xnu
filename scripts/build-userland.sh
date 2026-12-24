#!/usr/bin/env bash
# Build armv7k Darwin userland runtime (dyld, libSystem, dylibs, PIE apps, launchd, sysinfo)
# and synchronize the 335-page mockfs payload into xnu-10063/bsd/kern/bsd_init.c.
set -euo pipefail

# shellcheck source=lib/common.sh
source "$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/lib/common.sh"

sweep_stray_caches
init_stage
load_toolchain

COMMON_DYN_FLAGS=(
  -target armv7-apple-ios10.0 -marm -Oz -fno-jump-tables -ffixed-r9
  -ffreestanding -fno-stack-protector -fno-builtin -mno-unaligned-access
  -mno-implicit-float -Xclang -target-feature -Xclang -neon -Wno-inline-asm
)
COMMON_STAT_FLAGS=(
  -target armv7k-apple-ios10.0 -marm -Oz -fno-jump-tables
  -ffreestanding -fno-stack-protector -fno-builtin -mno-unaligned-access
  -mno-implicit-float -Xclang -target-feature -Xclang -neon
)

echo "[1/4] Building userland dynamic runtime (dyld, libSystem, dylibs, PIE daemons) in ephemeral stage..."
clang "${COMMON_DYN_FLAGS[@]}" -fPIC -c "${USERLAND_DIR}/dyld/dyld.c" -o "${STAGE_DIR}/dyld.o"
ld -arch armv7 -platform_version ios 10.0 10.0 -dylinker -dylinker_install_name /usr/lib/dyld \
  -seg1addr 0x00400000 -e __dyld_start -segalign 0x1000 \
  -o "${STAGE_DIR}/dyld.macho" "${STAGE_DIR}/dyld.o" 2>/dev/null
check_no_blx "dyld" "${STAGE_DIR}/dyld.macho"

clang "${COMMON_DYN_FLAGS[@]}" -fPIC -c "${USERLAND_DIR}/libSystem/libsys.c" -o "${STAGE_DIR}/libsys.o"
ld -arch armv7 -platform_version ios 10.0 10.0 -dylib \
  -install_name /usr/lib/system/libsystem_kernel.dylib \
  -no_encryption -no_warn_inits -segalign 0x1000 \
  -o "${STAGE_DIR}/libSystem.B.dylib" "${STAGE_DIR}/libsys.o" 2>/dev/null
python3 -c '
import sys
p = sys.argv[1]
b = bytearray(open(p, "rb").read())
old = b"/usr/lib/system/libsystem_kernel.dylib"
new = b"/usr/lib/libSystem.B.dylib" + b"\x00" * (len(old) - len(b"/usr/lib/libSystem.B.dylib"))
assert old in b, "install_name marker not found"
open(p, "wb").write(b.replace(old, new, 1))
' "${STAGE_DIR}/libSystem.B.dylib"
check_no_blx "libSystem.B.dylib" "${STAGE_DIR}/libSystem.B.dylib"

clang "${COMMON_DYN_FLAGS[@]}" -fPIC -c "${USERLAND_DIR}/dylibs/libui431.c" -o "${STAGE_DIR}/libui431.o"
ld -arch armv7 -platform_version ios 10.0 10.0 -dylib -install_name /tmp/libui431.dylib \
  -no_encryption -segalign 0x1000 \
  -o "${STAGE_DIR}/libui431.dylib" "${STAGE_DIR}/libui431.o" "${STAGE_DIR}/libSystem.B.dylib" 2>/dev/null
check_no_blx "libui431.dylib" "${STAGE_DIR}/libui431.dylib"

clang "${COMMON_DYN_FLAGS[@]}" -fPIC -c "${USERLAND_DIR}/dylibs/libplug433.c" -o "${STAGE_DIR}/libplug433.o"
ld -arch armv7 -platform_version ios 10.0 10.0 -dylib -install_name /tmp/libplug433.dylib \
  -no_encryption -segalign 0x1000 \
  -o "${STAGE_DIR}/libplug433.dylib" "${STAGE_DIR}/libplug433.o" "${STAGE_DIR}/libSystem.B.dylib" 2>/dev/null
check_no_blx "libplug433.dylib" "${STAGE_DIR}/libplug433.dylib"

PIE_APPS=(
  "dyn_app:dyn_app.c"
  "spawn_worker:spawn_worker.c"
  "xpc_srv433:xpc_srv.c"
  "gcd_xpc434:gcd_xpc.c"
  "evt_xpc435:evt_xpc.c"
  "kdbg_wi436:kdbg_wi.c"
  "cfrun_coal437:cfrun_coal.c"
  "evlink_jet438:evlink_jet.c"
  "wl_necp439:wl_necp.c"
 "sec_necp440:sec_necp.c"
	"sbx_pers441:sbx_pers.c"
	"pf_bpf442:pf_bpf.c"
	"utun_xattr443:utun_xattr.c"
	"route_icmp444:route_icmp.c"
	"psynch_mcast445:psynch_mcast.c"
	"vfsat_peer446:vfsat_peer.c"
	"link_fifo447:link_fifo.c"
	"vm_swap448:vm_swap.c"
	"sysv_bind449:sysv_bind.c"
	"spw_vfp450:spw_vfp.c"
	"fse_vlan451:fse_vlan.c"
	"rr_gif452:rr_gif.c"
	"pflog_bond453:pflog_bond.c"
	"ipsec_zone454:ipsec_zone.c"
	"pktap_ah455:pktap_ah.c"
	"esp6_fd456:esp6_fd.c"
	"raw6_port457:raw6_port.c"
	"icmp6_pset458:icmp6_pset.c"
	"exc_pmtu459:exc_pmtu.c"
	"psem_msf460:psem_msf.c"
	"tkn_qos461:tkn_qos.c"
	"tcp_pol462:tcp_pol.c"
	"nag_kev463:nag_kev.c"
	"vch_trk464:vch_trk.c"
	"clk_pset465:clk_pset.c"
	"dbg_zone466:dbg_zone.c"
	"ipc_space467:ipc_space.c"
	"kdbg_ext468:kdbg_ext.c"
	"vm32_sae469:vm32_sae.c"
	"vm32_shmk470:vm32_shmk.c"
	"sky_psynch471:sky_psynch.c"
	"sky_mux472:sky_mux.c"
	"sky_flow473:sky_flow.c"
	"sky_dual474:sky_dual.c"
	"drv_e2e475:drv_e2e.c"
	"soc_full476:soc_full.c"
	"hw_bench477:hw_bench.c"
	"subsys_full478:subsys_full.c"
	"soc_golden479:soc_golden.c"
	"cdev32_e2e480:cdev32_e2e.c"
	"drv_diag481:drv_diag.c"
	"iomap_e2e482:iomap_e2e.c"
	"board48_e2e483:board48_e2e.c"
	"gpt_slice56_e2e484:gpt_slice56_e2e.c"
	"full64_vfs_e2e485:full64_vfs_e2e.c"
	"gpt_all29_e2e486:gpt_all29_e2e.c"
	"spmi13_cdev88_e2e487:spmi13_cdev88_e2e.c"
	"fw_vfs5_cdev96_e2e488:fw_vfs5_cdev96_e2e.c"
	"full108_fam168_e2e489:full108_fam168_e2e.c"
	"cdev128_splash_e2e490:cdev128_splash_e2e.c"
	"livehw8_fb0_e2e491:livehw8_fb0_e2e.c"
	"dtb325_smp4_gic_e2e492:dtb325_smp4_gic_e2e.c"
	"sp29_pwr_gcc_e2e493:sp29_pwr_gcc_e2e.c"
	"bvw4_vfs12_spark_e2e494:bvw4_vfs12_spark_e2e.c"
	"spmi_tsens_tlmm_usb_e2e495:spmi_tsens_tlmm_usb_e2e.c"
	"apcs_rng_vfs5_pon_e2e496:apcs_rng_vfs5_pon_e2e.c"
	"gic_gdt_pmic_hud_e2e497:gic_gdt_pmic_hud_e2e.c"
	"dram_blsp_vfsd_membar_e2e498:dram_blsp_vfsd_membar_e2e.c"
	"pinmux_elf32_mdp_grid_e2e499:pinmux_elf32_mdp_grid_e2e.c"
	"soc500_capstone_all_drivers_e2e500:soc500_capstone_all_drivers_e2e.c"
	"usb_tsens5_gcc16_hud_e2e501:usb_tsens5_gcc16_hud_e2e.c"
	"sdcc_apcs4_spmi12_hud_e2e502:sdcc_apcs4_spmi12_hud_e2e.c"
	"qgic8_wdt_vfs5_hud_e2e503:qgic8_wdt_vfs5_hud_e2e.c"
	"smem_rpm_bimc_smmu_hud_e2e504:smem_rpm_bimc_smmu_hud_e2e.c"
	"hmi8_gpt8_disp_hud_e2e505:hmi8_gpt8_disp_hud_e2e.c"
  "mmgpu8_nvram8_bam_hud_e2e506:mmgpu8_nvram8_bam_hud_e2e.c"
  "pmic8_pin8_smp_pmu_hud_e2e507:pmic8_pin8_smp_pmu_hud_e2e.c"
  "acsu8_gpt8aux_soc_hud_e2e508:acsu8_gpt8aux_soc_hud_e2e.c"
  "clk8_gpt29t_soc80_hud_e2e509:clk8_gpt29t_soc80_hud_e2e.c"
  "soc510_all18_cdev128_cap_e2e510:soc510_all18_cdev128_cap_e2e.c"
  "fam168_vfs5_shm30_hud_e2e511:fam168_vfs5_shm30_hud_e2e.c"
  "smp8_rail16_shm31_hud_e2e512:smp8_rail16_shm31_hud_e2e.c"
  "blsp8_tlmm8_shm32_hud_e2e513:blsp8_tlmm8_shm32_hud_e2e.c"
  "usb8_gcc16_tsens_shm33_e2e514:usb8_gcc16_tsens_shm33_e2e.c"
  "smem8_disp8_mdss_shm34_e2e515:smem8_disp8_mdss_shm34_e2e.c"
  "gpt8_vfs8_emmc_shm35_e2e516:gpt8_vfs8_emmc_shm35_e2e.c"
  "irq8_dma8_pwr_shm36_e2e517:irq8_dma8_pwr_shm36_e2e.c"
  "cdev8_shm8_smp_shm37_e2e518:cdev8_shm8_smp_shm37_e2e.c"
  "dtb8_pmic8_clk_shm38_e2e519:dtb8_pmic8_clk_shm38_e2e.c"
)

build_one_pie() {
  local bin="$1" src="$2"
  clang "${COMMON_DYN_FLAGS[@]}" -fPIE -c "${USERLAND_DIR}/apps/${src}" -o "${STAGE_DIR}/${bin}.o"
  ld -arch armv7 -platform_version ios 10.0 10.0 -execute -pie -no_encryption -segalign 0x1000 \
    -o "${STAGE_DIR}/${bin}" "${STAGE_DIR}/${bin}.o" "${STAGE_DIR}/libui431.dylib" "${STAGE_DIR}/libSystem.B.dylib" 2>/dev/null
  check_no_blx "${bin}" "${STAGE_DIR}/${bin}"
}
PIE_PIDS=()
for item in "${PIE_APPS[@]}"; do
  build_one_pie "${item%%:*}" "${item#*:}" &
  PIE_PIDS+=("$!")
  if (( ${#PIE_PIDS[@]} >= 12 )); then
    for p in "${PIE_PIDS[@]}"; do wait "$p"; done
    PIE_PIDS=()
  fi
done
for p in "${PIE_PIDS[@]}"; do wait "$p"; done

python3 "${USERLAND_DIR}/tools/gen_inc.py" "${STAGE_DIR}"

echo "[2/4] Building PID 1 launchd & sysinfo suite and syncing 335-page mockfs..."
clang "${COMMON_STAT_FLAGS[@]}" -c "${USERLAND_DIR}/init/launchd.c" -o "${STAGE_DIR}/launchd.o"
ld -arch armv7k -platform_version ios 10.0 10.0 -static -e __start -segalign 0x1000 -pagezero_size 0x4000 \
  -o "${STAGE_DIR}/launchd.macho" "${STAGE_DIR}/launchd.o" 2>/dev/null
check_no_blx "launchd" "${STAGE_DIR}/launchd.macho"

clang "${COMMON_STAT_FLAGS[@]}" -I"${STAGE_DIR}" -I"${USERLAND_DIR}/dylibs" \
  -c "${USERLAND_DIR}/init/sysinfo.c" -o "${STAGE_DIR}/sysinfo.o"
ld -arch armv7k -platform_version ios 10.0 10.0 -static -e __start -segalign 0x1000 -pagezero_size 0x4000 \
  -o "${STAGE_DIR}/sysinfo.macho" "${STAGE_DIR}/sysinfo.o" 2>/dev/null
check_no_blx "sysinfo" "${STAGE_DIR}/sysinfo.macho"

python3 "${USERLAND_DIR}/tools/embed_multibin.py" "${STAGE_DIR}" "${XNU_SRC}/bsd/kern/bsd_init.c"
