#include "/home/parallels/ysyx-workbench/abstract-machine/tools/minirv/inst-replace.h"
	.file	"stdio.c"
	.option nopic
	.attribute arch, "rv32i2p1_zicsr2p0"
	.attribute unaligned_access, 0
	.attribute stack_align, 16
	.text
	.section	.rodata.printf.str1.4,"aMS",@progbits,1
	.align	2
.LC0:
	.string	"AM Panic: "
	.align	2
.LC1:
	.string	"Not implemented"
	.align	2
.LC2:
	.string	" @ /home/parallels/ysyx-workbench/abstract-machine/klib/src/stdio.c:56  \n"
	.section	.text.printf,"ax",@progbits
	.align	2
	.globl	printf
	.hidden	printf
	.type	printf, @function
printf:
.LFB4:
	.cfi_startproc
	addi	sp,sp,-48
	.cfi_def_cfa_offset 48
	sw	s0,8(sp)
	sw	ra,12(sp)
	.cfi_offset 8, -40
	.cfi_offset 1, -36
	sw	a1,20(sp)
	sw	a2,24(sp)
	sw	a3,28(sp)
	sw	a4,32(sp)
	sw	a5,36(sp)
	sw	a6,40(sp)
	sw	a7,44(sp)
	lla	s0,.LC0
	li	a0,65
.L2:
	call	putch
	lbu	a0,1(s0)
	addi	s0,s0,1
	bne	a0,zero,.L2
	lla	s0,.LC1
	li	a0,78
.L3:
	call	putch
	lbu	a0,1(s0)
	addi	s0,s0,1
	bne	a0,zero,.L3
	lla	s0,.LC2
	li	a0,32
.L4:
	call	putch
	lbu	a0,1(s0)
	addi	s0,s0,1
	bne	a0,zero,.L4
	li	a0,1
	call	halt
	.cfi_endproc
.LFE4:
	.size	printf, .-printf
	.section	.rodata.vsprintf.str1.4,"aMS",@progbits,1
	.align	2
.LC3:
	.string	"(null)"
	.globl	__umodsi3
	.globl	__modsi3
	.globl	__udivsi3
	.globl	__divsi3
	.align	2
.LC4:
	.string	"0123456789abcdef"
	.section	.text.vsprintf,"ax",@progbits
	.align	2
	.globl	vsprintf
	.hidden	vsprintf
	.type	vsprintf, @function
vsprintf:
.LFB5:
	.cfi_startproc
	addi	sp,sp,-112
	.cfi_def_cfa_offset 112
	sw	s11,60(sp)
	sw	ra,108(sp)
	sw	s2,96(sp)
	lbu	a5,0(a1)
	.cfi_offset 27, -52
	.cfi_offset 1, -4
	.cfi_offset 18, -16
	mv	s11,a0
	beq	a5,zero,.L28
	sw	s1,100(sp)
	sw	s3,92(sp)
	sw	s4,88(sp)
	sw	s5,84(sp)
	sw	s6,80(sp)
	sw	s9,68(sp)
	sw	s10,64(sp)
	sw	s0,104(sp)
	sw	s7,76(sp)
	sw	s8,72(sp)
	.cfi_offset 9, -12
	.cfi_offset 19, -20
	.cfi_offset 20, -24
	.cfi_offset 21, -28
	.cfi_offset 22, -32
	.cfi_offset 25, -44
	.cfi_offset 26, -48
	.cfi_offset 8, -8
	.cfi_offset 23, -36
	.cfi_offset 24, -40
	mv	s10,a1
	mv	s9,a2
	li	s2,0
	li	s5,37
	li	s6,115
	addi	s1,sp,16
	lla	s4,.LC4
	li	s3,9
.L27:
	beq	a5,s5,.L12
	sb	a5,0(s11)
	addi	s10,s10,1
	addi	s11,s11,1
	addi	s2,s2,1
.L13:
	lbu	a5,0(s10)
	bne	a5,zero,.L27
	lw	s0,104(sp)
	.cfi_remember_state
	.cfi_restore 8
	lw	s1,100(sp)
	.cfi_restore 9
	lw	s3,92(sp)
	.cfi_restore 19
	lw	s4,88(sp)
	.cfi_restore 20
	lw	s5,84(sp)
	.cfi_restore 21
	lw	s6,80(sp)
	.cfi_restore 22
	lw	s7,76(sp)
	.cfi_restore 23
	lw	s8,72(sp)
	.cfi_restore 24
	lw	s9,68(sp)
	.cfi_restore 25
	lw	s10,64(sp)
	.cfi_restore 26
	sb	zero,0(s11)
	lw	ra,108(sp)
	.cfi_restore 1
	lw	s11,60(sp)
	.cfi_restore 27
	mv	a0,s2
	lw	s2,96(sp)
	.cfi_restore 18
	addi	sp,sp,112
	.cfi_def_cfa_offset 0
	jr	ra
.L12:
	.cfi_restore_state
	lbu	a5,1(s10)
	beq	a5,s6,.L14
	li	a4,120
	beq	a5,a4,.L15
	li	a4,100
	beq	a5,a4,.L16
	sb	s5,0(s11)
	lbu	a5,1(s10)
	addi	s11,s11,2
	addi	s2,s2,2
	sb	a5,-1(s11)
.L19:
	addi	s10,s10,2
	j	.L13
.L16:
	lw	s0,0(s9)
	addi	a5,s9,4
	sw	a5,12(sp)
	blt	s0,zero,.L39
.L22:
	li	s8,0
.L23:
	li	a1,10
	mv	a0,s0
	call	__umodsi3
	mv	s9,s8
	addi	s8,s8,1
	addi	a5,a0,48
	add	s7,s1,s8
	mv	a0,s0
	sb	a5,-1(s7)
	li	a1,10
	mv	s7,s0
	call	__udivsi3
	mv	s0,a0
	bgtu	s7,s3,.L23
	add	a5,s1,s9
	mv	a4,s11
.L24:
	lbu	a1,0(a5)
	mv	a2,a5
	addi	a4,a4,1
	sb	a1,-1(a4)
	addi	a5,a5,-1
	bne	s1,a2,.L24
	addi	a5,s9,1
	addi	s2,s2,1
	add	s2,s2,s9
	add	s11,s11,a5
	lw	s9,12(sp)
	addi	s10,s10,2
	j	.L13
.L15:
	lw	a5,0(s9)
	li	a3,0
	addi	s9,s9,4
.L25:
	andi	a4,a5,15
	add	a4,s4,a4
	lbu	a0,0(a4)
	mv	a1,a3
	addi	a3,a3,1
	add	a4,s1,a3
	sb	a0,-1(a4)
	srli	a5,a5,4
	bne	a5,zero,.L25
	add	a5,s1,a1
	mv	a4,s11
.L26:
	lbu	a2,0(a5)
	mv	a3,a5
	addi	a4,a4,1
	sb	a2,-1(a4)
	addi	a5,a5,-1
	bne	s1,a3,.L26
	addi	a5,a1,1
	addi	s2,s2,1
	add	s11,s11,a5
	add	s2,s2,a1
	addi	s10,s10,2
	j	.L13
.L14:
	lw	a5,0(s9)
	addi	s9,s9,4
	beq	a5,zero,.L29
	lbu	a3,0(a5)
	beq	a3,zero,.L19
.L18:
	mv	a4,s11
.L20:
	sb	a3,0(a4)
	lbu	a3,1(a5)
	addi	a4,a4,1
	addi	a5,a5,1
	bne	a3,zero,.L20
	sub	s11,s2,s11
	add	s2,a4,s11
	addi	s10,s10,2
	mv	s11,a4
	j	.L13
.L39:
	li	a5,45
	sb	a5,0(s11)
	addi	s2,s2,1
	neg	s0,s0
	addi	s11,s11,1
	j	.L22
.L29:
	lla	a5,.LC3
	li	a3,40
	j	.L18
.L28:
	.cfi_restore 8
	.cfi_restore 9
	.cfi_restore 19
	.cfi_restore 20
	.cfi_restore 21
	.cfi_restore 22
	.cfi_restore 23
	.cfi_restore 24
	.cfi_restore 25
	.cfi_restore 26
	sb	zero,0(s11)
	lw	ra,108(sp)
	.cfi_restore 1
	li	s2,0
	lw	s11,60(sp)
	.cfi_restore 27
	mv	a0,s2
	lw	s2,96(sp)
	.cfi_restore 18
	addi	sp,sp,112
	.cfi_def_cfa_offset 0
	jr	ra
	.cfi_endproc
.LFE5:
	.size	vsprintf, .-vsprintf
	.section	.text.sprintf,"ax",@progbits
	.align	2
	.globl	sprintf
	.hidden	sprintf
	.type	sprintf, @function
sprintf:
.LFB6:
	.cfi_startproc
	addi	sp,sp,-64
	.cfi_def_cfa_offset 64
	addi	t1,sp,40
	sw	a2,40(sp)
	mv	a2,t1
	sw	ra,28(sp)
	.cfi_offset 1, -36
	sw	a3,44(sp)
	sw	a4,48(sp)
	sw	a5,52(sp)
	sw	a6,56(sp)
	sw	a7,60(sp)
	sw	t1,12(sp)
	call	vsprintf
	lw	ra,28(sp)
	.cfi_restore 1
	addi	sp,sp,64
	.cfi_def_cfa_offset 0
	jr	ra
	.cfi_endproc
.LFE6:
	.size	sprintf, .-sprintf
	.section	.rodata.snprintf.str1.4,"aMS",@progbits,1
	.align	2
.LC5:
	.string	" @ /home/parallels/ysyx-workbench/abstract-machine/klib/src/stdio.c:105  \n"
	.section	.text.snprintf,"ax",@progbits
	.align	2
	.globl	snprintf
	.hidden	snprintf
	.type	snprintf, @function
snprintf:
.LFB7:
	.cfi_startproc
	addi	sp,sp,-48
	.cfi_def_cfa_offset 48
	sw	s0,8(sp)
	sw	ra,12(sp)
	.cfi_offset 8, -40
	.cfi_offset 1, -36
	sw	a3,28(sp)
	sw	a4,32(sp)
	sw	a5,36(sp)
	sw	a6,40(sp)
	sw	a7,44(sp)
	lla	s0,.LC0
	li	a0,65
.L43:
	call	putch
	lbu	a0,1(s0)
	addi	s0,s0,1
	bne	a0,zero,.L43
	lla	s0,.LC1
	li	a0,78
.L44:
	call	putch
	lbu	a0,1(s0)
	addi	s0,s0,1
	bne	a0,zero,.L44
	lla	s0,.LC5
	li	a0,32
.L45:
	call	putch
	lbu	a0,1(s0)
	addi	s0,s0,1
	bne	a0,zero,.L45
	li	a0,1
	call	halt
	.cfi_endproc
.LFE7:
	.size	snprintf, .-snprintf
	.section	.rodata.vsnprintf.str1.4,"aMS",@progbits,1
	.align	2
.LC6:
	.string	" @ /home/parallels/ysyx-workbench/abstract-machine/klib/src/stdio.c:109  \n"
	.section	.text.vsnprintf,"ax",@progbits
	.align	2
	.globl	vsnprintf
	.hidden	vsnprintf
	.type	vsnprintf, @function
vsnprintf:
.LFB8:
	.cfi_startproc
	addi	sp,sp,-16
	.cfi_def_cfa_offset 16
	sw	s0,8(sp)
	sw	ra,12(sp)
	.cfi_offset 8, -8
	.cfi_offset 1, -4
	lla	s0,.LC0
	li	a0,65
.L51:
	call	putch
	lbu	a0,1(s0)
	addi	s0,s0,1
	bne	a0,zero,.L51
	lla	s0,.LC1
	li	a0,78
.L52:
	call	putch
	lbu	a0,1(s0)
	addi	s0,s0,1
	bne	a0,zero,.L52
	lla	s0,.LC6
	li	a0,32
.L53:
	call	putch
	lbu	a0,1(s0)
	addi	s0,s0,1
	bne	a0,zero,.L53
	li	a0,1
	call	halt
	.cfi_endproc
.LFE8:
	.size	vsnprintf, .-vsnprintf
	.ident	"GCC: (Ubuntu 13.3.0-6ubuntu2~24.04) 13.3.0"
	.section	.note.GNU-stack,"",@progbits
