	.file	"kahan_vector_timeTest.c"
	.text
	.p2align 4
	.globl	wall_time
	.type	wall_time, @function
wall_time:
.LFB5547:
	.cfi_startproc
	endbr64
	subq	$40, %rsp
	.cfi_def_cfa_offset 48
	movl	$1, %edi
	movq	%fs:40, %rax
	movq	%rax, 24(%rsp)
	xorl	%eax, %eax
	movq	%rsp, %rsi
	call	clock_gettime@PLT
	vxorps	%xmm1, %xmm1, %xmm1
	movq	24(%rsp), %rax
	xorq	%fs:40, %rax
	vcvtsi2sdq	8(%rsp), %xmm1, %xmm0
	vcvtsi2sdq	(%rsp), %xmm1, %xmm1
	vfmadd132sd	.LC0(%rip), %xmm1, %xmm0
	jne	.L6
	addq	$40, %rsp
	.cfi_remember_state
	.cfi_def_cfa_offset 8
	ret
.L6:
	.cfi_restore_state
	call	__stack_chk_fail@PLT
	.cfi_endproc
.LFE5547:
	.size	wall_time, .-wall_time
	.p2align 4
	.globl	do_normal_sum
	.type	do_normal_sum, @function
do_normal_sum:
.LFB5548:
	.cfi_startproc
	endbr64
	testq	%rsi, %rsi
	jle	.L10
	leaq	(%rdi,%rsi,8), %rax
	vxorpd	%xmm0, %xmm0, %xmm0
	.p2align 4,,10
	.p2align 3
.L9:
	vaddsd	(%rdi), %xmm0, %xmm0
	addq	$8, %rdi
	cmpq	%rax, %rdi
	jne	.L9
	ret
	.p2align 4,,10
	.p2align 3
.L10:
	vxorpd	%xmm0, %xmm0, %xmm0
	ret
	.cfi_endproc
.LFE5548:
	.size	do_normal_sum, .-do_normal_sum
	.p2align 4
	.globl	do_kahan_sum
	.type	do_kahan_sum, @function
do_kahan_sum:
.LFB5549:
	.cfi_startproc
	endbr64
	testq	%rsi, %rsi
	jle	.L16
	vxorpd	%xmm0, %xmm0, %xmm0
	leaq	(%rdi,%rsi,8), %rax
	vmovapd	%xmm0, %xmm1
	.p2align 4,,10
	.p2align 3
.L15:
	vmovsd	(%rdi), %xmm2
	addq	$8, %rdi
	vsubsd	%xmm0, %xmm2, %xmm0
	vmovapd	%xmm1, %xmm2
	vaddsd	%xmm0, %xmm1, %xmm1
	vsubsd	%xmm2, %xmm1, %xmm2
	vsubsd	%xmm0, %xmm2, %xmm0
	cmpq	%rdi, %rax
	jne	.L15
	vmovapd	%xmm1, %xmm0
	ret
	.p2align 4,,10
	.p2align 3
.L16:
	vxorpd	%xmm1, %xmm1, %xmm1
	vmovapd	%xmm1, %xmm0
	ret
	.cfi_endproc
.LFE5549:
	.size	do_kahan_sum, .-do_kahan_sum
	.p2align 4
	.globl	do_kahan_sum_gcc_v
	.type	do_kahan_sum_gcc_v, @function
do_kahan_sum_gcc_v:
.LFB5550:
	.cfi_startproc
	endbr64
	testq	%rsi, %rsi
	jle	.L22
	vxorpd	%xmm2, %xmm2, %xmm2
	xorl	%eax, %eax
	vmovapd	%ymm2, %ymm0
	.p2align 4,,10
	.p2align 3
.L20:
	vmovapd	%ymm0, %ymm1
	vaddpd	%ymm2, %ymm0, %ymm0
	vaddpd	(%rdi,%rax,8), %ymm2, %ymm3
	addq	$4, %rax
	vsubpd	%ymm1, %ymm0, %ymm1
	vsubpd	%ymm1, %ymm3, %ymm2
	cmpq	%rax, %rsi
	jg	.L20
	vaddpd	%ymm2, %ymm0, %ymm0
.L19:
	vmovapd	%ymm0, sum(%rip)
	leaq	sum(%rip), %rax
	vxorpd	%xmm0, %xmm0, %xmm0
	leaq	32(%rax), %rdx
	vmovapd	%xmm0, %xmm1
.L21:
	vmovapd	%xmm1, %xmm2
	vaddsd	%xmm0, %xmm1, %xmm1
	vaddsd	(%rax), %xmm0, %xmm0
	addq	$8, %rax
	vsubsd	%xmm2, %xmm1, %xmm2
	vsubsd	%xmm2, %xmm0, %xmm0
	cmpq	%rax, %rdx
	jne	.L21
	vaddsd	%xmm1, %xmm0, %xmm0
	vzeroupper
	ret
	.p2align 4,,10
	.p2align 3
.L22:
	vxorpd	%xmm0, %xmm0, %xmm0
	jmp	.L19
	.cfi_endproc
.LFE5550:
	.size	do_kahan_sum_gcc_v, .-do_kahan_sum_gcc_v
	.p2align 4
	.globl	do_kahan_sum_intel_v
	.type	do_kahan_sum_intel_v, @function
do_kahan_sum_intel_v:
.LFB5551:
	.cfi_startproc
	endbr64
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	vxorpd	%xmm0, %xmm0, %xmm0
	vmovapd	%ymm0, %ymm2
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	andq	$-32, %rsp
	subq	$32, %rsp
	movq	%fs:40, %rax
	movq	%rax, 24(%rsp)
	xorl	%eax, %eax
	movq	$0x000000000, 16(%rsp)
	testq	%rsi, %rsi
	jle	.L26
	.p2align 4,,10
	.p2align 3
.L27:
	vmovapd	%ymm0, %ymm1
	vaddpd	%ymm2, %ymm0, %ymm0
	vaddpd	(%rdi,%rax,8), %ymm2, %ymm3
	addq	$4, %rax
	vsubpd	%ymm1, %ymm0, %ymm1
	vsubpd	%ymm1, %ymm3, %ymm2
	cmpq	%rax, %rsi
	jg	.L27
.L26:
	vaddpd	%ymm0, %ymm2, %ymm0
	leaq	sum(%rip), %rax
	vxorpd	%xmm1, %xmm1, %xmm1
	leaq	32(%rax), %rdx
	vmovapd	%ymm0, sum(%rip)
	vmovapd	%xmm1, %xmm0
.L28:
	vmovapd	%xmm1, %xmm2
	vaddsd	%xmm0, %xmm1, %xmm1
	vaddsd	(%rax), %xmm0, %xmm0
	addq	$8, %rax
	vsubsd	%xmm2, %xmm1, %xmm2
	vsubsd	%xmm2, %xmm0, %xmm0
	cmpq	%rax, %rdx
	jne	.L28
	movq	24(%rsp), %rax
	xorq	%fs:40, %rax
	vaddsd	%xmm1, %xmm0, %xmm0
	jne	.L34
	vzeroupper
	leave
	.cfi_remember_state
	.cfi_def_cfa 7, 8
	ret
.L34:
	.cfi_restore_state
	vzeroupper
	call	__stack_chk_fail@PLT
	.cfi_endproc
.LFE5551:
	.size	do_kahan_sum_intel_v, .-do_kahan_sum_intel_v
	.section	.rodata.str1.1,"aMS",@progbits,1
.LC5:
	.string	"normal = %.15f (avg %.6f s)\n"
.LC6:
	.string	"kahan  = %.15f (avg %.6f s)\n"
.LC7:
	.string	"avx    = %.15f (avg %.6f s)\n"
.LC8:
	.string	"gcc-v  = %.15f (avg %.6f s)\n"
.LC10:
	.string	"exact  = %.15f\n"
	.section	.text.startup,"ax",@progbits
	.p2align 4
	.globl	main
	.type	main, @function
main:
.LFB5552:
	.cfi_startproc
	endbr64
	pushq	%r12
	.cfi_def_cfa_offset 16
	.cfi_offset 12, -16
	movl	$8000, %esi
	movl	$32, %edi
	pushq	%rbp
	.cfi_def_cfa_offset 24
	.cfi_offset 6, -24
	pushq	%rbx
	.cfi_def_cfa_offset 32
	.cfi_offset 3, -32
	subq	$48, %rsp
	.cfi_def_cfa_offset 80
	movq	%fs:40, %rax
	movq	%rax, 40(%rsp)
	xorl	%eax, %eax
	call	aligned_alloc@PLT
	vmovsd	.LC2(%rip), %xmm0
	movq	%rax, %rbp
	leaq	7992(%rax), %rdx
	.p2align 4,,10
	.p2align 3
.L36:
	vmovsd	%xmm0, (%rax)
	addq	$8, %rax
	cmpq	%rdx, %rax
	jne	.L36
	movq	.LC3(%rip), %rax
	leaq	16(%rsp), %r12
	movl	$1, %edi
	leaq	8000(%rbp), %rbx
	movq	%r12, %rsi
	movq	%rax, 7992(%rbp)
	call	clock_gettime@PLT
	vxorpd	%xmm7, %xmm7, %xmm7
	movl	$10, %edx
	vxorpd	%xmm3, %xmm3, %xmm3
	vcvtsi2sdq	24(%rsp), %xmm7, %xmm1
	vcvtsi2sdq	16(%rsp), %xmm7, %xmm0
	vfmadd132sd	.LC0(%rip), %xmm0, %xmm1
	vmovsd	%xmm1, (%rsp)
	.p2align 4,,10
	.p2align 3
.L37:
	movq	%rbp, %rax
	vmovapd	%xmm3, %xmm0
	.p2align 4,,10
	.p2align 3
.L38:
	vaddsd	(%rax), %xmm0, %xmm0
	addq	$8, %rax
	cmpq	%rbx, %rax
	jne	.L38
	decl	%edx
	jne	.L37
	movq	%r12, %rsi
	movl	$1, %edi
	vmovsd	%xmm0, 8(%rsp)
	call	clock_gettime@PLT
	vxorpd	%xmm4, %xmm4, %xmm4
	vmovsd	8(%rsp), %xmm0
	leaq	.LC5(%rip), %rsi
	vcvtsi2sdq	24(%rsp), %xmm4, %xmm1
	movl	$1, %edi
	movl	$2, %eax
	vmovapd	%xmm1, %xmm2
	vcvtsi2sdq	16(%rsp), %xmm4, %xmm1
	vfmadd231sd	.LC0(%rip), %xmm2, %xmm1
	vsubsd	(%rsp), %xmm1, %xmm1
	vdivsd	.LC4(%rip), %xmm1, %xmm1
	call	__printf_chk@PLT
	movq	%r12, %rsi
	movl	$1, %edi
	call	clock_gettime@PLT
	vxorpd	%xmm4, %xmm4, %xmm4
	movl	$10, %edx
	vxorpd	%xmm3, %xmm3, %xmm3
	vcvtsi2sdq	24(%rsp), %xmm4, %xmm1
	vcvtsi2sdq	16(%rsp), %xmm4, %xmm0
	vfmadd132sd	.LC0(%rip), %xmm0, %xmm1
	vmovsd	%xmm1, (%rsp)
	.p2align 4,,10
	.p2align 3
.L40:
	movq	%rbp, %rax
	vmovapd	%xmm3, %xmm2
	vmovapd	%xmm3, %xmm0
	.p2align 4,,10
	.p2align 3
.L41:
	vmovsd	(%rax), %xmm1
	addq	$8, %rax
	vsubsd	%xmm0, %xmm1, %xmm0
	vmovapd	%xmm2, %xmm1
	vaddsd	%xmm0, %xmm2, %xmm2
	vsubsd	%xmm1, %xmm2, %xmm1
	vsubsd	%xmm0, %xmm1, %xmm0
	cmpq	%rax, %rbx
	jne	.L41
	decl	%edx
	jne	.L40
	movq	%r12, %rsi
	movl	$1, %edi
	vmovsd	%xmm2, 8(%rsp)
	movl	$10, %ebx
	call	clock_gettime@PLT
	vxorpd	%xmm5, %xmm5, %xmm5
	vmovsd	8(%rsp), %xmm2
	leaq	.LC6(%rip), %rsi
	vcvtsi2sdq	24(%rsp), %xmm5, %xmm1
	movl	$1, %edi
	movl	$2, %eax
	vmovapd	%xmm1, %xmm0
	vcvtsi2sdq	16(%rsp), %xmm5, %xmm1
	vfmadd231sd	.LC0(%rip), %xmm0, %xmm1
	vmovapd	%xmm2, %xmm0
	vsubsd	(%rsp), %xmm1, %xmm1
	vdivsd	.LC4(%rip), %xmm1, %xmm1
	call	__printf_chk@PLT
	movq	%r12, %rsi
	movl	$1, %edi
	call	clock_gettime@PLT
	vxorpd	%xmm5, %xmm5, %xmm5
	vcvtsi2sdq	24(%rsp), %xmm5, %xmm1
	vcvtsi2sdq	16(%rsp), %xmm5, %xmm0
	vfmadd132sd	.LC0(%rip), %xmm0, %xmm1
	vmovsd	%xmm1, (%rsp)
	.p2align 4,,10
	.p2align 3
.L43:
	movl	$1000, %esi
	movq	%rbp, %rdi
	call	do_kahan_sum_intel_v
	decl	%ebx
	jne	.L43
	movq	%r12, %rsi
	movl	$1, %edi
	vmovsd	%xmm0, 8(%rsp)
	call	clock_gettime@PLT
	vxorpd	%xmm6, %xmm6, %xmm6
	vmovsd	8(%rsp), %xmm0
	leaq	.LC7(%rip), %rsi
	vcvtsi2sdq	24(%rsp), %xmm6, %xmm1
	movl	$1, %edi
	movl	$2, %eax
	vmovapd	%xmm1, %xmm2
	vcvtsi2sdq	16(%rsp), %xmm6, %xmm1
	vfmadd231sd	.LC0(%rip), %xmm2, %xmm1
	vsubsd	(%rsp), %xmm1, %xmm1
	vdivsd	.LC4(%rip), %xmm1, %xmm1
	call	__printf_chk@PLT
	movq	%r12, %rsi
	movl	$1, %edi
	call	clock_gettime@PLT
	vxorpd	%xmm6, %xmm6, %xmm6
	movl	$10, %ecx
	vcvtsi2sdq	24(%rsp), %xmm6, %xmm1
	vcvtsi2sdq	16(%rsp), %xmm6, %xmm0
	vfmadd132sd	.LC0(%rip), %xmm0, %xmm1
	vmovsd	%xmm1, (%rsp)
	.p2align 4,,10
	.p2align 3
.L44:
	movl	$1000, %esi
	movq	%rbp, %rdi
	call	do_kahan_sum_gcc_v
	decl	%ecx
	jne	.L44
	movq	%r12, %rsi
	movl	$1, %edi
	vmovsd	%xmm0, 8(%rsp)
	call	clock_gettime@PLT
	vxorpd	%xmm7, %xmm7, %xmm7
	vmovsd	8(%rsp), %xmm0
	leaq	.LC8(%rip), %rsi
	vcvtsi2sdq	24(%rsp), %xmm7, %xmm1
	movl	$1, %edi
	movl	$2, %eax
	vmovapd	%xmm1, %xmm2
	vcvtsi2sdq	16(%rsp), %xmm7, %xmm1
	vfmadd231sd	.LC0(%rip), %xmm2, %xmm1
	vsubsd	(%rsp), %xmm1, %xmm1
	vdivsd	.LC4(%rip), %xmm1, %xmm1
	call	__printf_chk@PLT
	movl	$1, %edi
	movl	$1, %eax
	vmovsd	.LC9(%rip), %xmm0
	leaq	.LC10(%rip), %rsi
	call	__printf_chk@PLT
	movq	%rbp, %rdi
	call	free@PLT
	movq	40(%rsp), %rax
	xorq	%fs:40, %rax
	jne	.L52
	addq	$48, %rsp
	.cfi_remember_state
	.cfi_def_cfa_offset 32
	xorl	%eax, %eax
	popq	%rbx
	.cfi_def_cfa_offset 24
	popq	%rbp
	.cfi_def_cfa_offset 16
	popq	%r12
	.cfi_def_cfa_offset 8
	ret
.L52:
	.cfi_restore_state
	call	__stack_chk_fail@PLT
	.cfi_endproc
.LFE5552:
	.size	main, .-main
	.local	sum
	.comm	sum,32,64
	.section	.rodata.cst8,"aM",@progbits,8
	.align 8
.LC0:
	.long	3894859413
	.long	1041313291
	.align 8
.LC2:
	.long	3794832442
	.long	1044740494
	.align 8
.LC3:
	.long	0
	.long	1072693248
	.align 8
.LC4:
	.long	0
	.long	1076101120
	.align 8
.LC9:
	.long	2041287317
	.long	1072693258
	.ident	"GCC: (Ubuntu 9.4.0-1ubuntu1~20.04.2) 9.4.0"
	.section	.note.GNU-stack,"",@progbits
	.section	.note.gnu.property,"a"
	.align 8
	.long	 1f - 0f
	.long	 4f - 1f
	.long	 5
0:
	.string	 "GNU"
1:
	.align 8
	.long	 0xc0000002
	.long	 3f - 2f
2:
	.long	 0x3
3:
	.align 8
4:
