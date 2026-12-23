; АВС, Лабораторная 7 (вариант 5):
; Массив из 10 знаковых слов (dw). Поменять местами пары соседних чисел.
section .data
    arr dw 1, 2, 3, 4, 5, 6, 7, 8, 9, 10
    pairs equ 5
    msg db "Swapped: ", 0
    space_ch db " ", 0
    newline db 10
section .bss
    buffer resb 20
section .text
    global _start
_start:
    ; Обмен пар соседних слов: (0,1), (2,3), (4,5), (6,7), (8,9)
    mov esi, arr
    mov ecx, pairs
.swap_loop:
    mov ax, [esi]       ; первый элемент пары
    mov bx, [esi + 2]   ; второй элемент пары
    mov [esi], bx       ; меняем местами
    mov [esi + 2], ax
    add esi, 4          ; переход к следующей паре (2 слова = 4 байта)
    loop .swap_loop

    mov eax, 4; mov ebx, 1; mov ecx, msg; mov edx, 9; int 0x80

    ; Печать массива после обмена
    mov esi, arr
    mov ecx, 10
.print_loop:
    push ecx
    movsx eax, word [esi]
    call print_int
    mov eax, 4; mov ebx, 1; mov ecx, space_ch; mov edx, 1; int 0x80
    add esi, 2
    pop ecx
    loop .print_loop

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
