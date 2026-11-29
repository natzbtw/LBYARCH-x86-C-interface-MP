section .data
	km_to_m dd 1000.0
	hr_to_s dd 3600.0

section .text
bits 64
default rel

global accelFunc

accelFunc:
	; Windows x64: ECX = row count, RDX = input, R8 = output.
	test ecx, ecx
	jle .done

.nextRow:
	movss xmm0, [rdx+4]
	subss xmm0, [rdx]
	mulss xmm0, [km_to_m]
	divss xmm0, [hr_to_s]
	divss xmm0, [rdx+8]
	cvtss2si eax, xmm0
	mov [r8], eax

	add rdx, 12		; Three 4-byte floats per row.
	add r8, 4		; One 4-byte integer per result.
	dec ecx
	jnz .nextRow

.done:
	ret
