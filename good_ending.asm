_start:
 push 1
 push 10
 pop rdx
 pop rdi
 call syscall_write
 db "good boy!",10
syscall_write:
 pop rsi
 mov rax,rdi
 syscall
 push 60
 xor edi,edi
 pop rax
 syscall   
