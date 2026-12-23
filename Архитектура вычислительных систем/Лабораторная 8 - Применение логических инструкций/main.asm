; АВС, Лабораторная 8 (вариант 5):
; f = (x7 & x6 & x3) v (x6 & x4 & x2 & x1) v (x7 & x6 & x2 & x0)
section .data
    val db 0b11001000   ; x7=1, x6=1, x3=1 -> первое слагаемое истинно -> f = 1
    result dd 0
    msg db "f = ", 0
    newline db 10
section .bss
    buffer resb 20
section .text
    global _start
_start:
    mov bl, [val]       ; исходный байт

    ; Терм 1: x7 & x6 & x3 (маска 11001000b = 0xC8)
    mov al, bl
    and al, 0b11001000
    cmp al, 0b11001000
    je .is_true

    ; Терм 2: x6 & x4 & x2 & x1 (маска 01010110b = 0x56)
    mov al, bl
    and al, 0b01010110
    cmp al, 0b01010110
    je .is_true

    ; Терм 3: x7 & x6 & x2 & x0 (маска 11000101b = 0xC5)
    mov al, bl
    and al, 0b11000101
    cmp al, 0b11000101
    je .is_true

    mov dword [result], 0
    jmp .print

.is_true:
    mov dword [result], 1

.print:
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
