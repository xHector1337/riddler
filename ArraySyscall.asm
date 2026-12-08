; Author Muzaffer Umut Şahin <mailatmayinlutfen@gmail.com>

global ArraySyscall

ArraySyscall: ; ArraySyscall(unsigned int syscallID, unsigned char paramCount, uint64_t* parameters)
    
    xchg rax,rdi
    
    cmp sil,1 
    jl exec
    test rdx,rdx
    jz return ; check if the pointer to parameters is NULL
    mov rdi, qword [rdx]
    
    push rsi
    pop rcx
    cmp cl,2
    jl exec
    mov rsi, qword [rdx+8]
    
    cmp cl,3
    jl exec
    push rdx
    pop rbx
    mov rdx, qword [rbx+16]

    cmp cl,4
    jl exec
    mov r10, qword [rbx+24]

    cmp cl,5
    jl exec
    mov r8, qword [rbx+32]

    cmp cl,6
    jl exec
    mov r9, qword [rbx+40]

exec:
    syscall
return:    
    ret