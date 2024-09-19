;UFMT-Compiladores
;Prof. Ivairton
;Procedimento para geracao do executavel apos compilacao (em Linux):
;(1) compilacao do Assembly com nasm: $ nasm -f elf64 <nome_do_arquivo>
;(2) likedicao: $ ld -m elf_x86_64 <nome_arquivo_objeto>

extern printf
extern scanf

	section .text
	global main,_start
main:
_start:
;Armazenamento de numero
mov rax,p
push rax
;Armazenamento de numero
mov rax,q
push rax
;Adicao
pop rax
pop rbx
add rax,rbx
push rax
;Armazenamento de numero
mov rax,desconto
push rax
;Subtracao
pop rbx
pop rax
sub rax,rbx
push rax

;atribuicao
mov result, result

;encerra programa
mov ebx,0
mov eax,1
int 0x80

	section .data
preco: dd "%d", 4
quantidade: dd "%d", 4
