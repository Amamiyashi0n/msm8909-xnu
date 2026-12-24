#!/usr/bin/env python3
import os
import struct
import sys

stage = sys.argv[1]

def lz4_raw_decode(src, cap=40960):
    dst = bytearray()
    si = 0
    slen = len(src)
    while si < slen and len(dst) < cap:
        tok = src[si]; si += 1
        lit = tok >> 4
        if lit == 15:
            while si < slen:
                s = src[si]; si += 1
                lit += s
                if s != 255:
                    break
        if lit > 0:
            dst.extend(src[si:si + lit])
            si += lit
        if si + 1 >= slen:
            break
        off = src[si] | (src[si + 1] << 8)
        si += 2
        assert 0 < off <= len(dst), ('bad lz4 off', off, len(dst))
        mlen = (tok & 0x0f) + 4
        if mlen == 19:
            while si < slen:
                s = src[si]; si += 1
                mlen += s
                if s != 255:
                    break
        mp = len(dst) - off
        for _ in range(mlen):
            dst.append(dst[mp])
            mp += 1
    return bytes(dst)

def zrle_encode(raw):
    raw_b = bytes(raw)
    n = len(raw_b)
    out = bytearray()
    head = [-1] * 16384
    prev = [-1] * n
    anchor = 0
    i = 0
    limit = n - 5

    def find_best(pos):
        if pos >= limit:
            return 0, 0
        h = ((int.from_bytes(raw_b[pos:pos+4], 'little') * 2654435761) >> 18) & 0x3fff
        cur = head[h]
        best_len = 3
        best_ref = -1
        steps = 0
        max_m = n - pos
        b4 = raw_b[pos:pos+4]
        while cur >= 0 and (pos - cur) <= 0xffff and steps < 64:
            if raw_b[cur:cur+4] == b4:
                ml = 4
                while ml < max_m and raw_b[cur + ml] == raw_b[pos + ml]:
                    ml += 1
                if ml > best_len:
                    best_len = ml
                    best_ref = cur
                    if ml >= 128:
                        break
            cur = prev[cur]
            steps += 1
        return (best_len, best_ref) if best_ref >= 0 else (0, -1)

    def insert_pos(pos):
        if pos < limit:
            h = ((int.from_bytes(raw_b[pos:pos+4], 'little') * 2654435761) >> 18) & 0x3fff
            prev[pos] = head[h]
            head[h] = pos

    while i < limit:
        mlen, ref = find_best(i)
        insert_pos(i)
        if mlen >= 4:
            if (i + 1) < limit:
                mlen2, ref2 = find_best(i + 1)
                if mlen2 > mlen + 1:
                    i += 1
                    insert_pos(i)
                    mlen, ref = mlen2, ref2
            lit_len = i - anchor
            l_tok = 15 if lit_len >= 15 else lit_len
            m_rem = mlen - 4
            m_tok = 15 if m_rem >= 15 else m_rem
            out.append((l_tok << 4) | m_tok)
            if lit_len >= 15:
                rem = lit_len - 15
                while rem >= 255:
                    out.append(255); rem -= 255
                out.append(rem)
            if lit_len > 0:
                out.extend(raw_b[anchor:i])
            off = i - ref
            out.append(off & 0xff)
            out.append((off >> 8) & 0xff)
            if m_rem >= 15:
                rem = m_rem - 15
                while rem >= 255:
                    out.append(255); rem -= 255
                out.append(rem)
            end_i = i + mlen
            step_i = i + 1
            while step_i < min(end_i, limit):
                insert_pos(step_i)
                step_i += 1
            i = end_i
            anchor = i
        else:
            i += 1
    lit_len = n - anchor
    if lit_len > 0 or len(out) == 0:
        l_tok = 15 if lit_len >= 15 else lit_len
        out.append(l_tok << 4)
        if lit_len >= 15:
            rem = lit_len - 15
            while rem >= 255:
                out.append(255); rem -= 255
            out.append(rem)
        if lit_len > 0:
            out.extend(raw_b[anchor:n])
    dec = lz4_raw_decode(out)
    assert dec == raw_b, ('lz4 mismatch', len(dec), len(raw_b))
    return out

def lz4_raw_decode_dict(src, dict_raw, cap=73728):
    dst = bytearray(dict_raw)
    dlen = len(dst)
    si = 0
    slen = len(src)
    while si < slen and len(dst) < cap:
        tok = src[si]; si += 1
        lit = tok >> 4
        if lit == 15:
            while si < slen:
                s = src[si]; si += 1
                lit += s
                if s != 255:
                    break
        if lit > 0:
            dst.extend(src[si:si + lit])
            si += lit
        if si + 1 >= slen:
            break
        off = src[si] | (src[si + 1] << 8)
        si += 2
        assert 0 < off <= len(dst), ('bad dict lz4 off', off, len(dst))
        mlen = (tok & 0x0f) + 4
        if mlen == 19:
            while si < slen:
                s = src[si]; si += 1
                mlen += s
                if s != 255:
                    break
        mp = len(dst) - off
        for _ in range(mlen):
            dst.append(dst[mp])
            mp += 1
    return bytes(dst[dlen:])

def zrle_encode_dict(raw, dict_raw):
    dict_b = bytes(dict_raw)
    target_b = bytes(raw)
    raw_b = dict_b + target_b
    dlen = len(dict_b)
    n = len(raw_b)
    assert n <= 73728, ('combo exceeds 72KB g_zrle_buf', n)
    out = bytearray()
    head = [-1] * 16384
    prev = [-1] * n
    limit = n - 5

    def insert_pos(pos):
        if pos < limit:
            h = ((int.from_bytes(raw_b[pos:pos+4], 'little') * 2654435761) >> 18) & 0x3fff
            prev[pos] = head[h]
            head[h] = pos

    def find_best(pos):
        if pos >= limit:
            return 0, 0
        h = ((int.from_bytes(raw_b[pos:pos+4], 'little') * 2654435761) >> 18) & 0x3fff
        cur = head[h]
        best_len = 3
        best_ref = -1
        steps = 0
        max_m = n - pos
        b4 = raw_b[pos:pos+4]
        while cur >= 0 and (pos - cur) <= 0xffff and steps < 128:
            if raw_b[cur:cur+4] == b4:
                ml = 4
                while ml < max_m and raw_b[cur + ml] == raw_b[pos + ml]:
                    ml += 1
                if ml > best_len:
                    best_len = ml
                    best_ref = cur
                    if ml >= 256:
                        break
            cur = prev[cur]
            steps += 1
        return (best_len, best_ref) if best_ref >= 0 else (0, -1)

    for p in range(dlen):
        insert_pos(p)

    anchor = dlen
    i = dlen
    while i < limit:
        mlen, ref = find_best(i)
        insert_pos(i)
        if mlen >= 4:
            if (i + 1) < limit:
                mlen2, ref2 = find_best(i + 1)
                if mlen2 > mlen + 1:
                    i += 1
                    insert_pos(i)
                    mlen, ref = mlen2, ref2
            lit_len = i - anchor
            l_tok = 15 if lit_len >= 15 else lit_len
            m_rem = mlen - 4
            m_tok = 15 if m_rem >= 15 else m_rem
            out.append((l_tok << 4) | m_tok)
            if lit_len >= 15:
                rem = lit_len - 15
                while rem >= 255:
                    out.append(255); rem -= 255
                out.append(rem)
            if lit_len > 0:
                out.extend(raw_b[anchor:i])
            off = i - ref
            out.append(off & 0xff)
            out.append((off >> 8) & 0xff)
            if m_rem >= 15:
                rem = m_rem - 15
                while rem >= 255:
                    out.append(255); rem -= 255
                out.append(rem)
            end_i = i + mlen
            step_i = i + 1
            while step_i < min(end_i, limit):
                insert_pos(step_i)
                step_i += 1
            i = end_i
            anchor = i
        else:
            i += 1
    lit_len = n - anchor
    if lit_len > 0 or len(out) == 0:
        l_tok = 15 if lit_len >= 15 else lit_len
        out.append(l_tok << 4)
        if lit_len >= 15:
            rem = lit_len - 15
            while rem >= 255:
                out.append(255); rem -= 255
            out.append(rem)
        if lit_len > 0:
            out.extend(raw_b[anchor:n])
    dec = lz4_raw_decode_dict(out, dict_b)
    assert dec == target_b, ('dict lz4 mismatch', len(dec), len(target_b))
    return out

def patch_v7k(name):
    p = os.path.join(stage, name)
    b = bytearray(open(p, 'rb').read())
    struct.pack_into('<I', b, 8, 12)
    open(p, 'wb').write(b)
    return b

dy = patch_v7k('dyld.macho')
ncmds = struct.unpack_from('<I', dy, 16)[0]
off = 28
found_aii = False
for _ in range(ncmds):
    cmd, sz = struct.unpack_from('<II', dy, off)
    if cmd == 1:
        segname = dy[off+8:off+24].split(b'\x00', 1)[0]
        nsects = struct.unpack_from('<I', dy, off + 48)[0]
        for k in range(nsects):
            so = off + 56 + k * 68
            sname = dy[so:so+16].split(b'\x00', 1)[0]
            ssz = struct.unpack_from('<I', dy, so + 36)[0]
            if segname == b'__DATA' and sname == b'__all_image_info':
                assert ssz >= 176, ('__all_image_info too small', ssz)
                found_aii = True
    if cmd in (0x22, 0x80000022):
        rsz = struct.unpack_from('<I', dy, off + 12)[0]
        assert rsz == 0, ('dyld has non-zero rebase_size!', rsz)
    off += sz
assert found_aii

patch_v7k('libSystem.B.dylib')
ui = patch_v7k('libui431.dylib')
ap = patch_v7k('dyn_app')
sw = patch_v7k('spawn_worker')
pl = patch_v7k('libplug433.dylib')
xp = patch_v7k('xpc_srv433')
gx = patch_v7k('gcd_xpc434')
ev = patch_v7k('evt_xpc435')
kw = patch_v7k('kdbg_wi436')
cf = patch_v7k('cfrun_coal437')
ej = patch_v7k('evlink_jet438')
wn = patch_v7k('wl_necp439')
sn = patch_v7k('sec_necp440')
sp441 = patch_v7k('sbx_pers441')
pb442 = patch_v7k('pf_bpf442')
ux443 = patch_v7k('utun_xattr443')
ri444 = patch_v7k('route_icmp444')
pm445 = patch_v7k('psynch_mcast445')
vp446 = patch_v7k('vfsat_peer446')
lf447 = patch_v7k('link_fifo447')
vs448 = patch_v7k('vm_swap448')
sb449 = patch_v7k('sysv_bind449')
sv450 = patch_v7k('spw_vfp450')
fv451 = patch_v7k('fse_vlan451')
rg452 = patch_v7k('rr_gif452')
pb453 = patch_v7k('pflog_bond453')
iz454 = patch_v7k('ipsec_zone454')
pa455 = patch_v7k('pktap_ah455')
ef456 = patch_v7k('esp6_fd456')
rp457 = patch_v7k('raw6_port457')
ip458 = patch_v7k('icmp6_pset458')
ep459 = patch_v7k('exc_pmtu459')
pm460 = patch_v7k('psem_msf460')
tq461 = patch_v7k('tkn_qos461')
tp462 = patch_v7k('tcp_pol462')
nk463 = patch_v7k('nag_kev463')
vt464 = patch_v7k('vch_trk464')
cp465 = patch_v7k('clk_pset465')
dz466 = patch_v7k('dbg_zone466')
is467 = patch_v7k('ipc_space467')
ke468 = patch_v7k('kdbg_ext468')
vs469 = patch_v7k('vm32_sae469')
vs470 = patch_v7k('vm32_shmk470')
sp471 = patch_v7k('sky_psynch471')
sm472 = patch_v7k('sky_mux472')
sf473 = patch_v7k('sky_flow473')
sd474 = patch_v7k('sky_dual474')
de475 = patch_v7k('drv_e2e475')
sf476 = patch_v7k('soc_full476')
hb477 = patch_v7k('hw_bench477')
sf478 = patch_v7k('subsys_full478')
sg479 = patch_v7k('soc_golden479')
assert len(sg479) <= 32768, ('soc_golden479 exceeds 32KB /tmp cap', len(sg479))
ce480 = patch_v7k('cdev32_e2e480')
assert len(ce480) <= 32768, ('cdev32_e2e480 exceeds 32KB /tmp cap', len(ce480))
dd481 = patch_v7k('drv_diag481')
assert len(dd481) <= 32768, ('drv_diag481 exceeds 32KB /tmp cap', len(dd481))
im482 = patch_v7k('iomap_e2e482')
assert len(im482) <= 32768, ('iomap_e2e482 exceeds 32KB /tmp cap', len(im482))
bd483 = patch_v7k('board48_e2e483')
assert len(bd483) <= 32768, ('board48_e2e483 exceeds 32KB /tmp cap', len(bd483))
gs484 = patch_v7k('gpt_slice56_e2e484')
assert len(gs484) <= 32768, ('gpt_slice56_e2e484 exceeds 32KB /tmp cap', len(gs484))
fv485 = patch_v7k('full64_vfs_e2e485')
assert len(fv485) <= 32768, ('full64_vfs_e2e485 exceeds 32KB /tmp cap', len(fv485))
ga486 = patch_v7k('gpt_all29_e2e486')
assert len(ga486) <= 32768, ('gpt_all29_e2e486 exceeds 32KB /tmp cap', len(ga486))
sc487 = patch_v7k('spmi13_cdev88_e2e487')
assert len(sc487) <= 32768, ('spmi13_cdev88_e2e487 exceeds 32KB /tmp cap', len(sc487))
fw488 = patch_v7k('fw_vfs5_cdev96_e2e488')
assert len(fw488) <= 32768, ('fw_vfs5_cdev96_e2e488 exceeds 32KB /tmp cap', len(fw488))
fc489 = patch_v7k('full108_fam168_e2e489')
assert len(fc489) <= 32768, ('full108_fam168_e2e489 exceeds 32KB /tmp cap', len(fc489))
cd490 = patch_v7k('cdev128_splash_e2e490')
assert len(cd490) <= 32768, ('cdev128_splash_e2e490 exceeds 32KB /tmp cap', len(cd490))
lh491 = patch_v7k('livehw8_fb0_e2e491')
assert len(lh491) <= 32768, ('livehw8_fb0_e2e491 exceeds 32KB /tmp cap', len(lh491))
dt492 = patch_v7k('dtb325_smp4_gic_e2e492')
assert len(dt492) <= 32768, ('dtb325_smp4_gic_e2e492 exceeds 32KB /tmp cap', len(dt492))
sp493 = patch_v7k('sp29_pwr_gcc_e2e493')
assert len(sp493) <= 32768, ('sp29_pwr_gcc_e2e493 exceeds 32KB /tmp cap', len(sp493))
bv494 = patch_v7k('bvw4_vfs12_spark_e2e494')
assert len(bv494) <= 32768, ('bvw4_vfs12_spark_e2e494 exceeds 32KB /tmp cap', len(bv494))
st495 = patch_v7k('spmi_tsens_tlmm_usb_e2e495')
assert len(st495) <= 32768, ('spmi_tsens_tlmm_usb_e2e495 exceeds 32KB /tmp cap', len(st495))
ar496 = patch_v7k('apcs_rng_vfs5_pon_e2e496')
assert len(ar496) <= 32768, ('apcs_rng_vfs5_pon_e2e496 exceeds 32KB /tmp cap', len(ar496))
gg497 = patch_v7k('gic_gdt_pmic_hud_e2e497')
assert len(gg497) <= 32768, ('gic_gdt_pmic_hud_e2e497 exceeds 32KB /tmp cap', len(gg497))
dm498 = patch_v7k('dram_blsp_vfsd_membar_e2e498')
pe499 = patch_v7k('pinmux_elf32_mdp_grid_e2e499')
assert len(pe499) <= 32768, ('pe499 > 32KB', len(pe499))
cp500 = patch_v7k('soc500_capstone_all_drivers_e2e500')
ut501 = patch_v7k('usb_tsens5_gcc16_hud_e2e501')
sa502 = patch_v7k('sdcc_apcs4_spmi12_hud_e2e502')
qw503 = patch_v7k('qgic8_wdt_vfs5_hud_e2e503')
sr504 = patch_v7k('smem_rpm_bimc_smmu_hud_e2e504')
hg505 = patch_v7k('hmi8_gpt8_disp_hud_e2e505')
mg506 = patch_v7k('mmgpu8_nvram8_bam_hud_e2e506')
pm507 = patch_v7k('pmic8_pin8_smp_pmu_hud_e2e507')
ac508 = patch_v7k('acsu8_gpt8aux_soc_hud_e2e508')
cr509 = patch_v7k('clk8_gpt29t_soc80_hud_e2e509')
cp510 = patch_v7k('soc510_all18_cdev128_cap_e2e510')
fm511 = patch_v7k('fam168_vfs5_shm30_hud_e2e511')
sr512 = patch_v7k('smp8_rail16_shm31_hud_e2e512')
bt513 = patch_v7k('blsp8_tlmm8_shm32_hud_e2e513')
ug514 = patch_v7k('usb8_gcc16_tsens_shm33_e2e514')
sd515 = patch_v7k('smem8_disp8_mdss_shm34_e2e515')
gv516 = patch_v7k('gpt8_vfs8_emmc_shm35_e2e516')
id517 = patch_v7k('irq8_dma8_pwr_shm36_e2e517')
cs518 = patch_v7k('cdev8_shm8_smp_shm37_e2e518')
dp519 = patch_v7k('dtb8_pmic8_clk_shm38_e2e519')
assert len(dp519) <= 32768, ('dp519 > 32KB', len(dp519))
assert len(cs518) <= 32768, ('cs518 > 32KB', len(cs518))
assert len(id517) <= 32768, ('id517 > 32KB', len(id517))
assert len(gv516) <= 32768, ('gv516 > 32KB', len(gv516))
assert len(sd515) <= 32768, ('sd515 > 32KB', len(sd515))
assert len(ug514) <= 32768, ('ug514 > 32KB', len(ug514))
assert len(bt513) <= 32768, ('bt513 > 32KB', len(bt513))
assert len(sr512) <= 32768, ('sr512 > 32KB', len(sr512))
assert len(fm511) <= 32768, ('fm511 > 32KB', len(fm511))
assert len(cp510) <= 32768, ('cp510 > 32KB', len(cp510))
assert len(cr509) <= 32768, ('cr509 > 32KB', len(cr509))
assert len(ut501) <= 32768 and len(sa502) <= 32768 and len(qw503) <= 32768 and len(sr504) <= 32768 and len(hg505) <= 32768 and len(mg506) <= 32768 and len(pm507) <= 32768 and len(ac508) <= 32768, ('ut501..ac508 > 32KB', len(ut501), len(sa502), len(qw503), len(sr504), len(hg505), len(mg506), len(pm507), len(ac508))
assert len(cp500) <= 32768, ('cp500 > 32KB', len(cp500))
assert len(dm498) <= 32768, ('dram_blsp_vfsd_membar_e2e498 exceeds 32KB /tmp cap', len(dm498))
print('BV494_ST495_AR496_GG497_DM498_RAW_SIZE', len(bv494), len(st495), len(ar496), len(gg497), len(dm498))
print('FC489_CD490_LH491_DT492_SP493_RAW_SIZE', len(fc489), len(cd490), len(lh491), len(dt492), len(sp493))
print('SC487_FW488_RAW_SIZE', len(sc487), len(fw488))
print('FV485_GA486_RAW_SIZE', len(fv485), len(ga486))
print('SG479_CE480_DD481_IM482_BD483_GS484_SIZE', len(sg479), len(ce480), len(dd481), len(im482), len(bd483), len(gs484))

out_hdr = os.path.join(stage, 'dyn431_inc.h')
with open(out_hdr, 'w') as f:
    for name, data in [
        ('g_libui431_img', ui),
        ('g_dyn_app431_zrle', zrle_encode(ap)),
        ('g_spawn_worker432_zrle', zrle_encode(sw)),
        ('g_libplug433_img', pl),
        ('g_xpc_srv433_zrle', zrle_encode(xp)),
        ('g_gcd_xpc434_zrle', zrle_encode(gx)),
        ('g_evt_xpc435_zrle', zrle_encode(ev)),
        ('g_kdbg_wi436_zrle', zrle_encode(kw)),
        ('g_cfrun_coal437_zrle', zrle_encode(cf)),
        ('g_evlink_jet438_zrle', zrle_encode(ej)),
        ('g_wl_necp439_zrle', zrle_encode(wn)),
        ('g_sec_necp440_zrle', zrle_encode(sn)),
		('g_sbx_pers441_zrle', zrle_encode(sp441)),
		('g_pf_bpf442_zrle', zrle_encode(pb442)),
		('g_utun_xattr443_zrle', zrle_encode(ux443)),
		('g_route_icmp444_zrle', zrle_encode(ri444)),
		('g_psynch_mcast445_zrle', zrle_encode(pm445)),
		('g_vfsat_peer446_zrle', zrle_encode(vp446)),
		('g_link_fifo447_zrle', zrle_encode(lf447)),
		('g_vm_swap448_zrle', zrle_encode(vs448)),
		('g_sysv_bind449_zrle', zrle_encode(sb449)),
		('g_spw_vfp450_zrle', zrle_encode(sv450)),
		('g_fse_vlan451_zrle', zrle_encode(fv451)),
		('g_rr_gif452_zrle', zrle_encode(rg452)),
		('g_pflog_bond453_zrle', zrle_encode(pb453)),
		('g_ipsec_zone454_zrle', zrle_encode(iz454)),
		('g_pktap_ah455_zrle', zrle_encode(pa455)),
		('g_esp6_fd456_zrle', zrle_encode(ef456)),
		('g_raw6_port457_zrle', zrle_encode(rp457)),
		('g_icmp6_pset458_zrle', zrle_encode(ip458)),
		('g_exc_pmtu459_zrle', zrle_encode(ep459)),
		('g_psem_msf460_zrle', zrle_encode(pm460)),
		('g_tkn_qos461_zrle', zrle_encode(tq461)),
		('g_tcp_pol462_zrle', zrle_encode(tp462)),
		('g_nag_kev463_zrle', zrle_encode(nk463)),
		('g_vch_trk464_zrle', zrle_encode(vt464)),
		('g_clk_pset465_zrle', zrle_encode(cp465)),
		('g_dbg_zone466_zrle', zrle_encode(dz466)),
		('g_ipc_space467_zrle', zrle_encode_dict(is467, ut501)),
		('g_kdbg_ext468_zrle', zrle_encode_dict(ke468, ut501)),
		('g_vm32_sae469_zrle', zrle_encode_dict(vs469, ut501)),
		('g_vm32_shmk470_zrle', zrle_encode_dict(vs470, ut501)),
		('g_sky_psynch471_zrle', zrle_encode_dict(sp471, ut501)),
		('g_sky_mux472_zrle', zrle_encode_dict(sm472, ut501)),
		('g_sky_flow473_zrle', zrle_encode_dict(sf473, ut501)),
		('g_sky_dual474_zrle', zrle_encode_dict(sd474, ut501)),
        ('g_drv_e2e475_zrle', zrle_encode_dict(de475, ut501)),
        ('g_soc_full476_zrle', zrle_encode_dict(sf476, ut501)),
        ('g_hw_bench477_zrle', zrle_encode_dict(hb477, ut501)),
        ('g_subsys_full478_zrle', zrle_encode_dict(sf478, ut501)),
        ('g_soc_golden479_zrle', zrle_encode_dict(sg479, ut501)),
        ('g_cdev32_e2e480_zrle', zrle_encode_dict(ce480, ut501)),
        ('g_drv_diag481_zrle', zrle_encode_dict(dd481, ut501)),
        ('g_iomap_e2e482_zrle', zrle_encode_dict(im482, ut501)),
        ('g_board48_e2e483_zrle', zrle_encode_dict(bd483, ut501)),
        ('g_gpt_slice56_e2e484_zrle', zrle_encode_dict(gs484, ut501)),
        ('g_full64_vfs_e2e485_zrle', zrle_encode_dict(fv485, ut501)),
        ('g_gpt_all29_e2e486_zrle', zrle_encode_dict(ga486, ut501)),
        ('g_spmi13_cdev88_e2e487_zrle', zrle_encode_dict(sc487, ut501)),
        ('g_fw_vfs5_cdev96_e2e488_zrle', zrle_encode_dict(fw488, ut501)),
        ('g_full108_fam168_e2e489_zrle', zrle_encode_dict(fc489, ut501)),
        ('g_cdev128_splash_e2e490_zrle', zrle_encode_dict(cd490, ut501)),
        ('g_livehw8_fb0_e2e491_zrle', zrle_encode_dict(lh491, ut501)),
        ('g_dtb325_smp4_gic_e2e492_zrle', zrle_encode_dict(dt492, ut501)),
        ('g_sp29_pwr_gcc_e2e493_zrle', zrle_encode_dict(sp493, ut501)),
        ('g_bvw4_vfs12_spark_e2e494_zrle', zrle_encode_dict(bv494, ut501)),
        ('g_spmi_tsens_tlmm_usb_e2e495_zrle', zrle_encode_dict(st495, ut501)),
        ('g_apcs_rng_vfs5_pon_e2e496_zrle', zrle_encode_dict(ar496, ut501)),
        ('g_gic_gdt_pmic_hud_e2e497_zrle', zrle_encode_dict(gg497, ut501)),
        ('g_dram_blsp_vfsd_membar_e2e498_zrle', zrle_encode_dict(dm498, ut501)),
        ('g_pinmux_elf32_mdp_grid_e2e499_zrle', zrle_encode_dict(pe499, ut501)),
        ('g_soc500_capstone_all_drivers_e2e500_zrle', zrle_encode_dict(cp500, ut501)),
        ('g_usb_tsens5_gcc16_hud_e2e501_zrle', zrle_encode(ut501)),
        ('g_sdcc_apcs4_spmi12_hud_e2e502_zrle', zrle_encode_dict(sa502, ut501)),
        ('g_qgic8_wdt_vfs5_hud_e2e503_zrle', zrle_encode_dict(qw503, ut501)),
        ('g_smem_rpm_bimc_smmu_hud_e2e504_zrle', zrle_encode_dict(sr504, ut501)),
        ('g_hmi8_gpt8_disp_hud_e2e505_zrle', zrle_encode_dict(hg505, ut501)),
        ('g_mmgpu8_nvram8_bam_hud_e2e506_zrle', zrle_encode_dict(mg506, ut501)),
        ('g_pmic8_pin8_smp_pmu_hud_e2e507_zrle', zrle_encode_dict(pm507, ut501)),
        ('g_acsu8_gpt8aux_soc_hud_e2e508_zrle', zrle_encode_dict(ac508, ut501)),
        ('g_clk8_gpt29t_soc80_hud_e2e509_zrle', zrle_encode_dict(cr509, ut501)),
        ('g_soc510_all18_cdev128_cap_e2e510_zrle', zrle_encode_dict(cp510, ut501)),
        ('g_fam168_vfs5_shm30_hud_e2e511_zrle', zrle_encode_dict(fm511, ut501)),
        ('g_smp8_rail16_shm31_hud_e2e512_zrle', zrle_encode_dict(sr512, ut501)),
        ('g_blsp8_tlmm8_shm32_hud_e2e513_zrle', zrle_encode_dict(bt513, ut501)),
        ('g_usb8_gcc16_tsens_shm33_e2e514_zrle', zrle_encode_dict(ug514, ut501)),
        ('g_smem8_disp8_mdss_shm34_e2e515_zrle', zrle_encode_dict(sd515, ut501)),
        ('g_gpt8_vfs8_emmc_shm35_e2e516_zrle', zrle_encode_dict(gv516, ut501)),
        ('g_irq8_dma8_pwr_shm36_e2e517_zrle', zrle_encode_dict(id517, ut501)),
        ('g_cdev8_shm8_smp_shm37_e2e518_zrle', zrle_encode_dict(cs518, ut501)),
        ('g_dtb8_pmic8_clk_shm38_e2e519_zrle', zrle_encode_dict(dp519, ut501)),
    ]:
        f.write('static const uint8_t %s[%d] = {\n' % (name, len(data)))
        for i in range(0, len(data), 16):
            f.write('\t' + ', '.join('0x%02xu' % x for x in data[i:i+16]) + ',\n')
        f.write('};\n')
print('GEN_INC_OK', len(dy), len(ui), len(ap), len(sw), len(pl), len(xp), len(gx), len(ev), len(kw), len(cf), len(ej), len(wn), len(sn), len(sp441), len(pb442), len(ux443), len(ri444), len(pm445), len(vp446), len(lf447), len(vs448), len(sb449), len(sv450), len(fv451), len(rg452), len(pb453), len(iz454), len(pa455), len(ef456))
