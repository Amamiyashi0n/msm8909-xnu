ENTRY(aboot_fb_restore_init)
SECTIONS {
    . = 0x8f694000;
    .text : {
        *(.text.entry)
        *(.text*)
        *(.rodata*)
    }
}
