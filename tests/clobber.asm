; tests/clobber.asm -- proof helper for the trampoline XMM-preservation test.
; Overwrites xmm0..xmm3 with 99.0f; the trampoline must restore them around the
; on_call callback, otherwise orig_float_sum sees garbage.
.CODE
PUBLIC rtc_test_clobber_xmm
rtc_test_clobber_xmm PROC
    mov eax, 42C60000h          ; 99.0f
    movd xmm0, eax
    movd xmm1, eax
    movd xmm2, eax
    movd xmm3, eax
    ret
rtc_test_clobber_xmm ENDP
END
