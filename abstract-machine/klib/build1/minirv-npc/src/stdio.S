#include "/home/parallels/ysyx-workbench/abstract-machine/tools/minirv/inst-replace.h"
	.file	"stdio.c"
	.option nopic
	.attribute arch, "rv32e1p9_zicsr2p0"
	.attribute unaligned_access, 0
	.attribute stack_align, 4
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
	addi	sp,sp,-32
	.cfi_def_cfa_offset 32
	sw	s0,4(sp)
	sw	ra,8(sp)
	.cfi_offset 8, -28
	.cfi_offset 1, -24
	sw	a1,12(sp)
	sw	a2,16(sp)
	sw	a3,20(sp)
	sw	a4,24(sp)
	sw	a5,28(sp)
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
	lbu	a5,0(a1)
	mv	a4,a0
	beq	a5,zero,.L28
	addi	sp,sp,-72
	.cfi_def_cfa_offset 72
	sw	s1,60(sp)
	sw	ra,68(sp)
	sw	s0,64(sp)
	.cfi_offset 9, -12
	.cfi_offset 1, -4
	.cfi_offset 8, -8
	li	t1,0
	addi	s1,sp,28
	j	.L27
.L44:
	sb	a5,0(a4)
	lbu	a5,1(a1)
	addi	a1,a1,1
	addi	a4,a4,1
	addi	t1,t1,1
	beq	a5,zero,.L43
.L27:
	li	a3,37
	bne	a5,a3,.L44
	lbu	a5,1(a1)
	li	a3,115
	beq	a5,a3,.L14
	li	a3,120
	beq	a5,a3,.L15
	li	a3,100
	beq	a5,a3,.L16
	li	a5,37
	sb	a5,0(a4)
	lbu	a5,1(a1)
	addi	a4,a4,2
	addi	t1,t1,2
	sb	a5,-1(a4)
.L19:
	addi	a1,a1,2
.L45:
	lbu	a5,0(a1)
	bne	a5,zero,.L27
.L43:
	sb	zero,0(a4)
	lw	ra,68(sp)
	.cfi_remember_state
	.cfi_restore 1
	lw	s0,64(sp)
	.cfi_restore 8
	lw	s1,60(sp)
	.cfi_restore 9
	mv	a0,t1
	addi	sp,sp,72
	.cfi_def_cfa_offset 0
	jr	ra
.L16:
	.cfi_restore_state
	lw	s0,0(a2)
	addi	a2,a2,4
	bge	s0,zero,.L22
	li	a5,45
	sb	a5,0(a4)
	addi	t1,t1,1
	neg	s0,s0
	addi	a4,a4,1
.L22:
	li	a3,0
	sw	a2,12(sp)
	sw	t1,16(sp)
	sw	a4,20(sp)
	sw	a1,24(sp)
.L23:
	mv	t0,a3
	addi	a3,a3,1
	add	a2,s1,a3
	li	a1,10
	mv	a0,s0
	sw	t0,8(sp)
	sw	a3,4(sp)
	sw	a2,0(sp)
	call	__umodsi3
	lw	a2,0(sp)
	addi	a4,a0,48
	li	a1,10
	mv	a0,s0
	sb	a4,-1(a2)
	sw	s0,0(sp)
	call	__udivsi3
	lw	a4,0(sp)
	li	a5,9
	lw	a3,4(sp)
	lw	t0,8(sp)
	mv	s0,a0
	bgtu	a4,a5,.L23
	lw	a4,20(sp)
	lw	a2,12(sp)
	lw	t1,16(sp)
	lw	a1,24(sp)
	add	a5,s1,t0
	mv	a3,a4
.L24:
	lbu	t2,0(a5)
	mv	a0,a5
	addi	a3,a3,1
	sb	t2,-1(a3)
	addi	a5,a5,-1
	bne	s1,a0,.L24
	addi	a5,t0,1
	addi	t1,t1,1
	add	a4,a4,a5
	add	t1,t1,t0
.L46:
	addi	a1,a1,2
	j	.L45
.L15:
	lw	a5,0(a2)
	li	a0,0
	addi	a2,a2,4
.L25:
	andi	a3,a5,15
	lla	t0,.LC4
	add	a3,t0,a3
	lbu	t2,0(a3)
	mv	t0,a0
	addi	a0,a0,1
	add	a3,s1,a0
	sb	t2,-1(a3)
	srli	a5,a5,4
	bne	a5,zero,.L25
	add	a5,s1,t0
	mv	a3,a4
.L26:
	lbu	t2,0(a5)
	mv	a0,a5
	addi	a3,a3,1
	sb	t2,-1(a3)
	addi	a5,a5,-1
	bne	s1,a0,.L26
	addi	a5,t0,1
	addi	t1,t1,1
	add	a4,a4,a5
	add	t1,t1,t0
	j	.L46
.L14:
	lw	a5,0(a2)
	addi	a2,a2,4
	beq	a5,zero,.L29
	lbu	a0,0(a5)
	beq	a0,zero,.L19
.L18:
	mv	a3,a4
.L20:
	sb	a0,0(a3)
	lbu	a0,1(a5)
	addi	a3,a3,1
	addi	a5,a5,1
	bne	a0,zero,.L20
	sub	t1,t1,a4
	add	t1,a3,t1
	mv	a4,a3
	addi	a1,a1,2
	j	.L45
.L29:
	lla	a5,.LC3
	li	a0,40
	j	.L18
.L28:
	.cfi_def_cfa_offset 0
	.cfi_restore 1
	.cfi_restore 8
	.cfi_restore 9
	li	t1,0
	sb	zero,0(a0)
	mv	a0,t1
	ret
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
	addi	sp,sp,-32
	.cfi_def_cfa_offset 32
	addi	t1,sp,16
	sw	a2,16(sp)
	mv	a2,t1
	sw	ra,12(sp)
	.cfi_offset 1, -20
	sw	a3,20(sp)
	sw	a4,24(sp)
	sw	a5,28(sp)
	sw	t1,0(sp)
	call	vsprintf
	lw	ra,12(sp)
	.cfi_restore 1
	addi	sp,sp,32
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
	addi	sp,sp,-24
	.cfi_def_cfa_offset 24
	sw	s0,4(sp)
	sw	ra,8(sp)
	.cfi_offset 8, -20
	.cfi_offset 1, -16
	sw	a3,12(sp)
	sw	a4,16(sp)
	sw	a5,20(sp)
	lla	s0,.LC0
	li	a0,65
.L50:
	call	putch
	lbu	a0,1(s0)
	addi	s0,s0,1
	bne	a0,zero,.L50
	lla	s0,.LC1
	li	a0,78
.L51:
	call	putch
	lbu	a0,1(s0)
	addi	s0,s0,1
	bne	a0,zero,.L51
	lla	s0,.LC5
	li	a0,32
.L52:
	call	putch
	lbu	a0,1(s0)
	addi	s0,s0,1
	bne	a0,zero,.L52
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
	addi	sp,sp,-12
	.cfi_def_cfa_offset 12
	sw	s0,4(sp)
	sw	ra,8(sp)
	.cfi_offset 8, -8
	.cfi_offset 1, -4
	lla	s0,.LC0
	li	a0,65
.L58:
	call	putch
	lbu	a0,1(s0)
	addi	s0,s0,1
	bne	a0,zero,.L58
	lla	s0,.LC1
	li	a0,78
.L59:
	call	putch
	lbu	a0,1(s0)
	addi	s0,s0,1
	bne	a0,zero,.L59
	lla	s0,.LC6
	li	a0,32
.L60:
	call	putch
	lbu	a0,1(s0)
	addi	s0,s0,1
	bne	a0,zero,.L60
	li	a0,1
	call	halt
	.cfi_endproc
.LFE8:
	.size	vsnprintf, .-vsnprintf
	.ident	"GCC: (Ubuntu 13.3.0-6ubuntu2~24.04) 13.3.0"
	.section	.note.GNU-stack,"",@progbits
