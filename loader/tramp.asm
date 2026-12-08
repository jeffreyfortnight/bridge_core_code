; loader/tramp.asm -- 16 register-preserving IAT trampolines, a port of
; rtc/crates/rtc-layer/src/tramp.rs (naked_asm -> MASM; MSVC x64 has no inline asm).
;
; Saved register block passed to on_call, ascending addresses:
;   [0]=r9 [1]=r8 [2]=rdx [3]=rcx [4]=rax
; on_call maps [3,2,1,0] to args 0..3, exactly as the Rust oracle does.
.CODE
EXTERN on_call:PROC
EXTERN RTC_ORIG:QWORD

TRAMP MACRO n
PUBLIC rtc_tramp_&n
rtc_tramp_&n PROC
    push rax
    push rcx
    push rdx
    push r8
    push r9
    sub  rsp, 96
    movdqu XMMWORD PTR [rsp + 32], xmm0
    movdqu XMMWORD PTR [rsp + 48], xmm1
    movdqu XMMWORD PTR [rsp + 64], xmm2
    movdqu XMMWORD PTR [rsp + 80], xmm3
    mov  ecx, n
    lea  rdx, [rsp + 96]
    call on_call
    movdqu xmm0, XMMWORD PTR [rsp + 32]
    movdqu xmm1, XMMWORD PTR [rsp + 48]
    movdqu xmm2, XMMWORD PTR [rsp + 64]
    movdqu xmm3, XMMWORD PTR [rsp + 80]
    add  rsp, 96
    pop  r9
    pop  r8
    pop  rdx
    pop  rcx
    pop  rax
    lea  r11, RTC_ORIG
    jmp  QWORD PTR [r11 + n * 8]
rtc_tramp_&n ENDP
ENDM

TRAMP 0
TRAMP 1
TRAMP 2
TRAMP 3
TRAMP 4
TRAMP 5
TRAMP 6
TRAMP 7
TRAMP 8
TRAMP 9
TRAMP 10
TRAMP 11
TRAMP 12
TRAMP 13
TRAMP 14
TRAMP 15
END
