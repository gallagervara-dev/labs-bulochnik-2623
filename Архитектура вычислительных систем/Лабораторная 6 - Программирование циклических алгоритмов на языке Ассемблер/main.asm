; АВС, Лабораторная 6 (вариант 5): сумма Y = 3X - 6 на [1, 5] с шагом 1
; По шагам: -3, 0, 3, 6, 9 -> Sum = 15
section .data
    A dd 1
    B dd 5
    H dd 1
    sum dd 0
    msg db "Sum = ", 0
    newline db 10
section .bss
    buffer resb 20
section .text
    global _start
_start:
    mov ecx, [A]
    xor esi, esi
.loop_start:
    cmp ecx, [B]
    jg .loop_end
    mov eax, ecx
    imul eax, 3
    sub eax, 6
    add esi, eax
    add ecx, [H]
    jmp .loop_start
.loop_end:
    mov [sum], esi
    mov eax, 4; mov ebx, 1; mov ecx, msg; mov edx, 6; int 0x80
    mov eax, [sum]; call print_int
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
