	section .data
str0: db "TESTE",0
len: equ $-str0
a: db "%d",0
lena: equ $-a

	section .text
  	global main,_start
main:
_start:
;imprime msg
mov edx,len
mov ecx,str0
mov ebx,1
mov eax,4
int 0x80

;le valor inteiro
mov edx,lena
mov ecx,a
mov ebx,1
mov eax,3
int 0x80

;imprime valor inteiro
mov edx,4
mov ecx,a
mov ebx,1
mov eax,4
int 0x80

;encerra programa
mov ebx,0
mov eax,1
int 0x80