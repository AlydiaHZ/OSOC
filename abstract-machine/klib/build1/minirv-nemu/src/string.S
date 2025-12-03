#include "/home/parallels/ysyx-workbench/abstract-machine/tools/minirv/inst-replace.h"
	.file	"string.c"
	.option nopic
	.attribute arch, "rv32i2p1_zicsr2p0"
	.attribute unaligned_access, 0
	.attribute stack_align, 16
	.text
	.section	.text.strlen,"ax",@progbits
	.align	2
	.globl	strlen
	.hidden	strlen
	.type	strlen, @function
strlen:
.LFB0:
	.cfi_startproc
	lbu	a5,0(a0)
	beq	a5,zero,.L4
	mv	a5,a0
.L3:
	lbu	a4,1(a5)
	addi	a5,a5,1
	bne	a4,zero,.L3
	sub	a0,a5,a0
	ret
.L4:
	li	a0,0
	ret
	.cfi_endproc
.LFE0:
	.size	strlen, .-strlen
	.section	.text.strcpy,"ax",@progbits
	.align	2
	.globl	strcpy
	.hidden	strcpy
	.type	strcpy, @function
strcpy:
.LFB1:
	.cfi_startproc
	mv	a5,a0
.L8:
	lbu	a4,0(a1)
	addi	a5,a5,1
	addi	a1,a1,1
	sb	a4,-1(a5)
	bne	a4,zero,.L8
	ret
	.cfi_endproc
.LFE1:
	.size	strcpy, .-strcpy
	.section	.text.strncpy,"ax",@progbits
	.align	2
	.globl	strncpy
	.hidden	strncpy
	.type	strncpy, @function
strncpy:
.LFB2:
	.cfi_startproc
	li	a5,0
	bne	a2,zero,.L11
	ret
.L13:
	sb	a4,0(a3)
	addi	a5,a5,1
	beq	a2,a5,.L16
.L11:
	add	a4,a1,a5
	lbu	a4,0(a4)
	add	a3,a0,a5
	bne	a4,zero,.L13
	bleu	a2,a5,.L16
	mv	a5,a3
	add	a2,a0,a2
.L14:
	sb	zero,0(a5)
	addi	a5,a5,1
	bne	a5,a2,.L14
.L16:
	ret
	.cfi_endproc
.LFE2:
	.size	strncpy, .-strncpy
	.section	.text.strcat,"ax",@progbits
	.align	2
	.globl	strcat
	.hidden	strcat
	.type	strcat, @function
strcat:
.LFB3:
	.cfi_startproc
	lbu	a5,0(a0)
	beq	a5,zero,.L23
	mv	a5,a0
.L21:
	lbu	a4,1(a5)
	addi	a5,a5,1
	bne	a4,zero,.L21
.L22:
	lbu	a4,0(a1)
	addi	a5,a5,1
	addi	a1,a1,1
	sb	a4,-1(a5)
	bne	a4,zero,.L22
	ret
.L23:
	lbu	a4,0(a1)
	mv	a5,a0
	addi	a5,a5,1
	sb	a4,-1(a5)
	addi	a1,a1,1
	bne	a4,zero,.L22
	ret
	.cfi_endproc
.LFE3:
	.size	strcat, .-strcat
	.section	.text.strcmp,"ax",@progbits
	.align	2
	.globl	strcmp
	.hidden	strcmp
	.type	strcmp, @function
strcmp:
.LFB4:
	.cfi_startproc
	lbu	a5,0(a0)
	bne	a5,zero,.L27
	j	.L32
.L29:
	lbu	a5,0(a0)
	beq	a5,zero,.L33
	mv	a1,a3
.L27:
	lbu	a4,0(a1)
	addi	a0,a0,1
	addi	a3,a1,1
	beq	a4,a5,.L29
.L28:
	sub	a0,a5,a4
	ret
.L33:
	lbu	a4,1(a1)
	sub	a0,a5,a4
	ret
.L32:
	lbu	a4,0(a1)
	j	.L28
	.cfi_endproc
.LFE4:
	.size	strcmp, .-strcmp
	.section	.text.strncmp,"ax",@progbits
	.align	2
	.globl	strncmp
	.hidden	strncmp
	.type	strncmp, @function
strncmp:
.LFB5:
	.cfi_startproc
	beq	a2,zero,.L39
	add	a2,a0,a2
	j	.L37
.L36:
	beq	a5,zero,.L39
	beq	a0,a2,.L39
.L37:
	lbu	a5,0(a0)
	lbu	a4,0(a1)
	addi	a0,a0,1
	addi	a1,a1,1
	beq	a5,a4,.L36
	sub	a0,a5,a4
	ret
.L39:
	li	a0,0
	ret
	.cfi_endproc
.LFE5:
	.size	strncmp, .-strncmp
	.section	.text.memset,"ax",@progbits
	.align	2
	.globl	memset
	.hidden	memset
	.type	memset, @function
memset:
.LFB6:
	.cfi_startproc
	andi	a1,a1,0xff
	add	a4,a0,a2
	mv	a5,a0
	beq	a2,zero,.L47
.L43:
	addi	a5,a5,1
	sb	a1,-1(a5)
	bne	a4,a5,.L43
.L47:
	ret
	.cfi_endproc
.LFE6:
	.size	memset, .-memset
	.section	.text.memmove,"ax",@progbits
	.align	2
	.globl	memmove
	.hidden	memmove
	.type	memmove, @function
memmove:
.LFB7:
	.cfi_startproc
	bgeu	a0,a1,.L49
	beq	a2,zero,.L50
	add	a2,a0,a2
	mv	a5,a0
.L51:
	lbu	a4,0(a1)
	addi	a5,a5,1
	addi	a1,a1,1
	sb	a4,-1(a5)
	bne	a2,a5,.L51
	ret
.L49:
	bgtu	a0,a1,.L61
.L50:
	ret
.L61:
	add	a5,a0,a2
	add	a1,a1,a2
	beq	a2,zero,.L50
.L52:
	lbu	a4,-1(a1)
	addi	a5,a5,-1
	addi	a1,a1,-1
	sb	a4,0(a5)
	bne	a0,a5,.L52
	ret
	.cfi_endproc
.LFE7:
	.size	memmove, .-memmove
	.section	.text.memcpy,"ax",@progbits
	.align	2
	.globl	memcpy
	.hidden	memcpy
	.type	memcpy, @function
memcpy:
.LFB8:
	.cfi_startproc
	beq	a2,zero,.L63
	add	a2,a0,a2
	mv	a5,a0
.L64:
	lbu	a4,0(a1)
	addi	a5,a5,1
	addi	a1,a1,1
	sb	a4,-1(a5)
	bne	a2,a5,.L64
.L63:
	ret
	.cfi_endproc
.LFE8:
	.size	memcpy, .-memcpy
	.section	.text.memcmp,"ax",@progbits
	.align	2
	.globl	memcmp
	.hidden	memcmp
	.type	memcmp, @function
memcmp:
.LFB9:
	.cfi_startproc
	beq	a2,zero,.L73
	add	a2,a0,a2
	j	.L72
.L71:
	beq	a0,a2,.L73
.L72:
	lbu	a5,0(a0)
	lbu	a4,0(a1)
	addi	a0,a0,1
	addi	a1,a1,1
	beq	a5,a4,.L71
	sub	a0,a5,a4
	ret
.L73:
	li	a0,0
	ret
	.cfi_endproc
.LFE9:
	.size	memcmp, .-memcmp
	.ident	"GCC: (Ubuntu 13.3.0-6ubuntu2~24.04) 13.3.0"
	.section	.note.GNU-stack,"",@progbits
