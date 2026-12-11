extern current_thread
extern next_thread

global thread_switch
thread_switch:

	; Push all the registers from the current thread.
	push rax
	push rcx
	push rdx
	push rsi
	push rdi
	push r8
	push r9
	push r10
	push r11
    push rbp
    push rbx 
    push r12
    push r13
    push r14
    push r15
    
    ; Save current thread pointer into rax.
    ; Then save curr rsp into structure.
    mov rax, [current_thread]
    mov [rax], rsp

	; Set the current stack pointer as the pointer of the next thread.
 	mov rax, [next_thread]
    mov rsp, [rax]
    
    ; Set next_thread as current_thread.
    mov [current_thread], rax

	; Get the registers from the next thread from its stack.
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbx
    pop rbp
    pop r11
    pop r10
    pop r9
    pop r8
    pop rdi
    pop rsi
    pop rdx
    pop rcx
    pop rax
    
    ret