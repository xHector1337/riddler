global mystrlen
global mystrncpy

mystrlen:
 xor eax,eax
 test rdi,rdi
 jz mystrlen_exit
mystrlen_loop:
 mov dl, byte [rdi+rax]
 test dl,dl
 jz mystrlen_exit
 inc rax
 jmp mystrlen_loop
mystrlen_exit:
 ret

mystrncpy:
 xor eax,eax
 xor ecx,ecx
 test rdi,rdi
 jz mystrncpy_exit
 test rsi,rsi
 jz mystrncpy_exit
mystrncpy_loop:
 cmp rdx,rax
 je mystrncpy_exit
 mov cl, byte [rsi+rax]
 test cl,cl
 jz mystrncpy_exit
 mov byte [rdi+rax], cl
 inc rax
 jmp mystrncpy_loop
 mystrncpy_exit:
 ret 

