ENTRY(_start)
SECTIONS {
 . = 0x3800000;
 .text : { *(._start) *(.text*) *(.rodata*) *(.data*) }
 . = 0x3808000;
 .bss (NOLOAD) : { __bss_start = .; *(.bss*) . = ALIGN(4); __bss_end = .; }
 /DISCARD/ : { *(.ARM.exidx*) *(.comment*) }
}
