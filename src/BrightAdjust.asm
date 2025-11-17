

section .text
    global BrightAdjust

;-----Adjusting the brightness-----
BrightAdjust:
    push ebp
    mov ebp, esp
    push ebx
    push esi
    push edi

    mov esi, [ebp + 12] ;esi = SrcBuffer
    mov edi, [ebp + 8]  ;edi = DestBuffer
    mov ebx, [ebp + 16] ;ebx = Size
    mov edx, [ebp + 20] ;edx = BrightFactor

    xor ecx, ecx
    vpbroadcastb ymm1, edx

loop:
    vmovdqa ymm0, [esi + ecx]

    vpaddusb ymm2, ymm1, ymm0

    vmovdqa [edi + ecx], ymm2

    add ecx, 32
    cmp ecx, ebx
    jle loop

    pop edi
    pop esi
    pop ebx
    pop ebp
    vzeroall
    ret
