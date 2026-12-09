; R2: heapwrap/objwrap forwarding trampolines (MSVC has no naked functions).
; Each entry: rcx = wrapper this; jump to real object's vtable slot with
; rcx replaced by wrapper->real ([rcx+8]). Offsets are slot*8.
.code

fwd_get_private_data PROC PUBLIC
    mov rcx, [rcx + 8]
    mov rax, [rcx]
    jmp QWORD PTR [rax + 24]
fwd_get_private_data ENDP

fwd_set_private_data PROC PUBLIC
    mov rcx, [rcx + 8]
    mov rax, [rcx]
    jmp QWORD PTR [rax + 32]
fwd_set_private_data ENDP

fwd_set_private_data_interface PROC PUBLIC
    mov rcx, [rcx + 8]
    mov rax, [rcx]
    jmp QWORD PTR [rax + 40]
fwd_set_private_data_interface ENDP

fwd_set_name PROC PUBLIC
    mov rcx, [rcx + 8]
    mov rax, [rcx]
    jmp QWORD PTR [rax + 48]
fwd_set_name ENDP

fwd_get_device PROC PUBLIC
    mov rcx, [rcx + 8]
    mov rax, [rcx]
    jmp QWORD PTR [rax + 56]
fwd_get_device ENDP

END
