section .data
	km_to_m dd 1000.0
	hr_to_s dd 3600.0

section .text
bits 64
default rel

global accelFunc

accelFunc:
	
	movss xmm0, [rcx+4]
	subss xmm0, [rcx]
	mulss xmm0, [km_to_m]
	divss xmm0, [hr_to_s]
	divss xmm0, [rcx+8]
	cvtss2si rax, xmm0

	ret