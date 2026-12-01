section .rdata
    divisor dq 255.0

section .text
bits 64
default rel

global imgCvtGrayIntToDouble
imgCvtGrayIntToDouble:

    ; Calculate total number of pixels
    mov r10d, ecx
    mov r11d, edx
    imul r10, r11

    ; Initialize pixel counter
    xor r11d, r11d

conversionloop:
    cmp r11, r10
    jae done

    movzx eax, byte [r8 + r11]

    ; Convert int to double
    cvtsi2sd xmm0, eax

    ; Divide pixel by 255
    divsd xmm0, [divisor]

    ; Store converted pixel
    movsd [r9 + r11*8], xmm0
    inc r11
    jmp conversionloop

done:
    ret
