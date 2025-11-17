
section .text
    global ThresholdImg

ThresholdImg:
    push ebp
    mov ebp, esp
    push ebx
    push esi
    push edi

    mov edi, [ebp + 8]
    mov esi, [ebp + 12]
    mov ebx, [ebp + 16]
    mov edx, [ebp + 20]

    vpbroadcastb ymm0, edx    ;ymm0 = 4 bytes = the lower byte of edx
    xor ecx, ecx

    vpxor ymm3, ymm3, ymm3
    vpcmpeqd ymm3, ymm3, ymm3 ;ymm3 = 4 white (0xFF) bytes

    vpxor ymm4, ymm4, ymm4    ;ymm4 = 4 black (0x00) bytes

loop:
    vmovdqa ymm1, [esi + ecx]

    vpcmpgtb ymm2, ymm1, ymm0 ;compare signed bytes, remember -> "signed"

    vpblendvb ymm5, ymm3, ymm4, ymm2

    vmovdqa [edi + ecx], ymm5

    add ecx, 32
    cmp ecx, ebx
    jle loop

    pop edi
    pop esi
    pop ebx
    pop ebp
    vzeroall
    ret