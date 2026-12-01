section .data
	km_to_m dd 1000.0
	hr_to_s dd 3600.0
	bytes dq 4
	params dq 3

section .text
bits 64
default rel

global accelFunc

accelFunc:

	test ecx, ecx
	jle end
	xor r9d, r9d
	mov r11, [bytes]
	mov r10, rdx
	
	getRow:
		mov rax, r9
		mul qword[bytes]
		mul qword[params]
		lea rdx, [r10+rax]
		movss xmm0, [rdx+r11]
		subss xmm0, [rdx]
		mulss xmm0, [km_to_m]
		divss xmm0, [hr_to_s]
		divss xmm0, [rdx+r11*2]
		cvtss2si eax, xmm0
		mov dword[r8+r9*4], eax
		inc r9
		a32 loop getRow

	end:

	ret