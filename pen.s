.section ._start,"ax"
.arm
.global _start
_start:
 ldr sp,=0x380f000
 bl pen
