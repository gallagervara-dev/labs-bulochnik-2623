; АВС, Лабораторная 4 (вариант 5): X = 5(A - B) - 2C + 5
section .data
    a dd 6      ; тест: 5*(6-2) - 2*3 + 5 = 20 - 6 + 5 = 19
    b dd 2
    c dd 3
    result dd 0
    msg db "X = ", 0
    newline db 10
section .bss
    buffer resb 20
section .text
    global _start
_start:
    mov eax, [a]
    sub eax, [b]        ; EAX = A - B
    imul eax, 5         ; EAX = 5*(A - B)
    mov ebx, [c]
    sal ebx, 1          ; EBX = 2*C (сдвиг влево = *2)
    sub eax, ebx        ; EAX = 5*(A - B) - 2*C
    add eax, 5          ; EAX = 5*(A - B) - 2*C + 5
    mov [result], eax

    mov eax, 4; mov ebx, 1; mov ecx, msg; mov edx, 4; int 0x80
    mov eax, [result]; call print_int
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
