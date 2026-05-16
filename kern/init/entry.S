#include <mmu.h>
#include <memlayout.h>

    .section .text,"ax",%progbits
    .globl kern_entry
kern_entry://内核的入口，由OpenSBI跳转得到
    la sp, bootstacktop //# 加载栈顶地址到栈指针

    tail kern_init //# 尾调用跳转到 kern_init 函数

.section .data
    # .align 2^12
    .align PGSHIFT
    .global bootstack
bootstack:
    .space KSTACKSIZE
    .global bootstacktop
bootstacktop: