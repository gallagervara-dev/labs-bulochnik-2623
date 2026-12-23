; АВС, Лабораторная 5 (вариант 5):
; Y = A*X + 7*B, если X >= 10
; Y = C*X - 4*D, если X < 10
; Данные: A=1, B=2, C=3, D=5; X=16 (-> 30), X=4 (-> -8)
section .data
    A dd 1
    B dd 2
    C dd 3
    D dd 5
    X dd 16             ; поменяй на 4 для второй ветки (получится -8)
    Y dd 0
    msg db "Y = ", 0
    newline db 10
section .bss
    buffer resb 20
section .text
    global _start
_start:
    mov eax, [X]
    cmp eax, 10
    jl .less_10

    mov eax, [A]
    imul eax, [X]       ; A*X
    mov ebx, [B]
    imul ebx, 7         ; 7*B
    add eax, ebx        ; A*X + 7*B
    jmp .done

.less_10:
    mov eax, [C]
    imul eax, [X]       ; C*X
    mov ebx, [D]
    sal ebx, 2          ; 4*D
    sub eax, ebx        ; C*X - 4*D

.done:
    mov [Y], eax
    mov eax, 4; mov ebx, 1; mov ecx, msg; mov edx, 4; int 0x80
    mov eax, [Y]; call print_int
    mov eax, 4; mov ebx, 1; mov ecx, newline; mov edx, 1; int 0x80
    mov eax, 1; xor ebx, ebx; int 0x80
; Подпрограмма вывода знакового 32-битного числа из EAX
print_int:
    push ebx
    push ecx
    push edx
    push esi
    push edi

    mov edi, buffer + 19
    mov byte [edi], 0
    dec edi

    mov esi, 0              ; флаг знака (1 если < 0)
    test eax, eax
    jns .not_neg
    neg eax
    mov esi, 1
.not_neg:
    mov ebx, 10
.convert:
    xor edx, edx
    div ebx
    add dl, '0'
    mov [edi], dl
    dec edi
    test eax, eax
    jnz .convert

    test esi, esi
    jz .do_write
    mov byte [edi], '-'
    dec edi
.do_write:
    inc edi
    mov ecx, edi
    mov edx, buffer + 19
    sub edx, edi
    mov ebx, 1
    mov eax, 4
    int 0x80

    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    ret
