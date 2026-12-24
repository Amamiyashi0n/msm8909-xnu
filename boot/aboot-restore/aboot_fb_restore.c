#include <stdint.h>
#include <stddef.h>

/* Stock Ctyon A3+ aboot.bin verified function addresses */
#define fn_aboot_fb_reg_cmds  ((void (*)(void))0x8f61fa80u)
#define fn_fastboot_register  ((void (*)(const char *, void (*)(const char *, void *, unsigned)))0x8f62052cu)
#define fn_fastboot_okay      ((void (*)(const char *))0x8f620890u)
#define fn_fastboot_fail      ((void (*)(const char *))0x8f620684u)
#define fn_part_get_index     ((int (*)(const char *))0x8f607cc0u)
#define fn_part_get_size      ((uint64_t (*)(int))0x8f607d4cu)
#define fn_part_get_offset    ((uint64_t (*)(int))0x8f607da4u)
#define fn_mmc_blocksize      ((uint32_t (*)(void))0x8f60dfccu)
#define fn_mmc_write          ((uint32_t (*)(uint64_t, uint32_t, void *))0x8f60dff4u)
#define fn_reboot_device      ((void (*)(unsigned))0x8f61b064u)
#define fn_board_machtype     ((unsigned (*)(void))0x8f6033f4u)
#define fn_boot_linux         ((void (*)(void *, unsigned *, const char *, unsigned, void *, unsigned))0x8f61d7f0u)
#define fn_boot_linux_mmc     ((int (*)(void))0x8f61da6cu)
#define fn_memcpy             ((void *(*)(void *, const void *, size_t))0x8f6005d4u)
#define fn_memset             ((void *(*)(void *, int, size_t))0x8f6006e0u)
#define fn_dt_get_entry       ((int (*)(void *, void *))0x8f615e2cu)
#define fn_dt_appended        ((void *(*)(void *, uint32_t, uint32_t, void *))0x8f615134u)

struct boot_img_hdr {
    uint8_t  magic[8];
    uint32_t kernel_size;
    uint32_t kernel_addr;
    uint32_t ramdisk_size;
    uint32_t ramdisk_addr;
    uint32_t second_size;
    uint32_t second_addr;
    uint32_t tags_addr;
    uint32_t page_size;
    uint32_t dt_size;
    uint32_t unused;
    uint8_t  name[16];
    uint8_t  cmdline[512];
    uint32_t id[8];
};

struct dt_entry {
    uint32_t platform_id;
    uint32_t variant_id;
    uint32_t board_hw_subtype;
    uint32_t soc_rev;
    uint32_t pmic_rev[4];
    uint32_t offset;
    uint32_t size;
};

static void small_delay(void) {
    for (volatile uint32_t i = 0; i < 2000000u; i++) {
        __asm__ volatile("nop");
    }
}

static uint32_t round_up(uint32_t v, uint32_t a) {
    return (v + a - 1u) & ~(a - 1u);
}

static void cmd_reboot(const char *arg, void *data, unsigned sz) {
    (void)arg; (void)data; (void)sz;
    fn_fastboot_okay("");
    small_delay();
    fn_reboot_device(0);
}

static void cmd_reboot_bootloader(const char *arg, void *data, unsigned sz) {
    (void)arg; (void)data; (void)sz;
    fn_fastboot_okay("");
    small_delay();
    fn_reboot_device(2); /* FASTBOOT_MODE */
}

static void cmd_oem_edl(const char *arg, void *data, unsigned sz) {
    (void)arg; (void)data; (void)sz;
    fn_fastboot_okay("");
    small_delay();
    fn_reboot_device(1); /* DLOAD / 9008 */
}

static void cmd_oem_device_info(const char *arg, void *data, unsigned sz) {
    (void)arg; (void)data; (void)sz;
    fn_fastboot_okay("unlocked:true restored:true");
}

static void cmd_continue(const char *arg, void *data, unsigned sz) {
    (void)arg; (void)data; (void)sz;
    fn_fastboot_okay("");
    small_delay();
    fn_boot_linux_mmc();
}

static void cmd_flash(const char *arg, void *data, unsigned sz) {
    int idx;
    uint64_t ptn, psize;
    uint32_t blk, wlen;

    if (!arg || !arg[0] || !data || sz == 0) {
        fn_fastboot_fail("invalid flash args");
        return;
    }
    idx = fn_part_get_index(arg);
    if (idx < 0) {
        fn_fastboot_fail("unknown partition name");
        return;
    }
    ptn = fn_part_get_offset(idx);
    psize = fn_part_get_size(idx);
    if (ptn == 0 || (uint64_t)sz > psize) {
        fn_fastboot_fail("image too large for partition");
        return;
    }
    blk = fn_mmc_blocksize();
    if (blk == 0) blk = 512;
    wlen = round_up(sz, blk);
    if (wlen > sz) {
        fn_memset((uint8_t *)data + sz, 0, wlen - sz);
    }
    if ((uint64_t)wlen > psize) {
        fn_fastboot_fail("aligned size exceeds partition");
        return;
    }
    if (fn_mmc_write(ptn, wlen, data)) {
        fn_fastboot_fail("flash write failure");
        return;
    }
    fn_fastboot_okay("");
}

static void cmd_erase(const char *arg, void *data, unsigned sz) {
    (void)sz;
    int idx;
    uint64_t ptn, psize, done = 0;
    uint32_t blk, chunk = 65536;
    void *zbuf = data ? data : (void *)0x88000000u;

    if (!arg || !arg[0]) {
        fn_fastboot_fail("invalid partition");
        return;
    }
    idx = fn_part_get_index(arg);
    if (idx < 0) {
        fn_fastboot_fail("unknown partition name");
        return;
    }
    ptn = fn_part_get_offset(idx);
    psize = fn_part_get_size(idx);
    if (ptn == 0 || psize == 0) {
        fn_fastboot_fail("invalid partition offset");
        return;
    }
    blk = fn_mmc_blocksize();
    if (blk == 0) blk = 512;
    /* Cap erase zero-write at 2MB so large partitions don't time out USB */
    if (psize > (2u * 1024u * 1024u)) {
        psize = 2u * 1024u * 1024u;
    }
    fn_memset(zbuf, 0, chunk);
    while (done < psize) {
        uint32_t n = (psize - done > chunk) ? chunk : (uint32_t)(psize - done);
        n = round_up(n, blk);
        if (fn_mmc_write(ptn + done, n, zbuf)) {
            fn_fastboot_fail("failed to erase partition");
            return;
        }
        done += n;
    }
    fn_fastboot_okay("");
}

static void cmd_boot(const char *arg, void *data, unsigned sz) {
    (void)arg;
    struct boot_img_hdr *hdr = (struct boot_img_hdr *)data;
    uint32_t ps, ksz, rsz, ssz, off_k, off_r, off_dt;

    if (!data || sz < sizeof(struct boot_img_hdr)) {
        fn_fastboot_fail("bootimage too small");
        return;
    }
    if (hdr->magic[0] != 'A' || hdr->magic[1] != 'N' || hdr->magic[2] != 'D' ||
        hdr->magic[3] != 'R' || hdr->magic[4] != 'O' || hdr->magic[5] != 'I' ||
        hdr->magic[6] != 'D' || hdr->magic[7] != '!') {
        fn_fastboot_fail("invalid bootimage header");
        return;
    }
    ps = hdr->page_size;
    if (ps < 2048 || (ps & (ps - 1u)) != 0) {
        fn_fastboot_fail("invalid page size");
        return;
    }
    ksz = round_up(hdr->kernel_size, ps);
    rsz = round_up(hdr->ramdisk_size, ps);
    ssz = round_up(hdr->second_size, ps);
    off_k = ps;
    off_r = off_k + ksz;
    off_dt = off_r + rsz + ssz;

    if (off_r > sz) {
        fn_fastboot_fail("incomplete bootimage");
        return;
    }
    fn_fastboot_okay("");
    small_delay();

    uint32_t kaddr = hdr->kernel_addr ? hdr->kernel_addr : 0x80008000u;
    uint32_t raddr = hdr->ramdisk_addr ? hdr->ramdisk_addr : 0x82000000u;
    uint32_t taddr = hdr->tags_addr ? hdr->tags_addr : 0x81e00000u;
    /* Match stock aboot_init (0x8f61dd48): avoid 150KB DTB at 0x80000100 clobbering kernel at 0x80008000 */
    if (taddr < kaddr && (kaddr - taddr) < 0x100000u) {
        taddr = 0x81e00000u;
        if (raddr < taddr + 0x200000u && raddr + hdr->ramdisk_size > taddr) {
            raddr = 0x82000000u;
        }
    }
    fn_memcpy((void *)kaddr, (uint8_t *)data + off_k, hdr->kernel_size);
    if (hdr->ramdisk_size > 0 && off_r + hdr->ramdisk_size <= sz) {
        fn_memcpy((void *)raddr, (uint8_t *)data + off_r, hdr->ramdisk_size);
    }
    if (hdr->dt_size > 0 && off_dt + hdr->dt_size <= sz) {
        struct dt_entry dte;
        fn_memset(&dte, 0, sizeof(dte));
        if (fn_dt_get_entry((uint8_t *)data + off_dt, &dte) == 0 && dte.size > 0) {
            fn_memcpy((void *)taddr, (uint8_t *)data + off_dt + dte.offset, dte.size);
        }
    } else if (hdr->kernel_size >= 0x30) {
        uint32_t *z = (uint32_t *)((uint8_t *)data + off_k);
        uint32_t dtb_off = 0;
        if (z[9] == 0x016f2818u && z[11] > z[10] && (z[11] - z[10]) < hdr->kernel_size) {
            dtb_off = z[11] - z[10];
        }
        fn_dt_appended((uint8_t *)data + off_k, hdr->kernel_size, dtb_off, (void *)taddr);
    }
    hdr->cmdline[511] = 0;
    fn_boot_linux((void *)kaddr, (unsigned *)taddr,
                  (const char *)hdr->cmdline, fn_board_machtype(),
                  (void *)raddr, hdr->ramdisk_size);
}

/* Entry point placed at exact 0x8f694000 via .text.entry section */
__attribute__((section(".text.entry")))
void aboot_fb_restore_init(void) {
    fn_aboot_fb_reg_cmds();
    fn_fastboot_register("boot", cmd_boot);
    fn_fastboot_register("flash:", cmd_flash);
    fn_fastboot_register("erase:", cmd_erase);
    fn_fastboot_register("reboot", cmd_reboot);
    fn_fastboot_register("reboot-bootloader", cmd_reboot_bootloader);
    fn_fastboot_register("continue", cmd_continue);
    fn_fastboot_register("oem device-info", cmd_oem_device_info);
    fn_fastboot_register("oem reboot-edl", cmd_oem_edl);
}
