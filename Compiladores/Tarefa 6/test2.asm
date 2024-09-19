extern printf
extern scanf

section .data
str0: db "TESTE", 0
str1: db "%d", 0
a: dw 0

section .text
  global main
main:
push rbp
mov rdi, str0
mov rax, 0
call printf

;mov rdi, fmtstr0
;mov rsi, a
;mov rax, 0
;call scanf
;mov rdi, fmtstr0
;mov rsi, [rel a]
;mov rax, 0
;call printf
;ret
