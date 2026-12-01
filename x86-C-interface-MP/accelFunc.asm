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

	cmp rcx, 0
	jle end
	mov rsi, 0
	mov r12, [bytes]
	lea r13, [rdx]
	
	getRow:
		mov rax, rsi
		mul qword[bytes]
		mul qword[params]
		lea rbx, [r13+rax]
		movss xmm0, [rbx+r12]
		subss xmm0, [rbx]
		mulss xmm0, [km_to_m]
		divss xmm0, [hr_to_s]
		divss xmm0, [rbx+r12*2]
		cvtss2si r14, xmm0
		mov dword[r8+rsi*4], r14d
		inc rsi
		loop getRow

	end:

	ret