; R2: objwrap forwarding trampolines (port of the Rust naked fwd_common/
; fwd_list_map/fwd_list_console/high_common + stub arrays). Generated once
; from the oracle's asm text; regenerate by re-running the generator.
.code

EXTERN bridge_last_ret:QWORD
EXTERN bridge_last_bop_ret:QWORD
EXTERN bridge_list_pc_map:BYTE
EXTERN bridge_log_call:PROC
EXTERN bridge_log_high:PROC
EXTERN bridge_list_write32_bop:PROC
EXTERN bridge_list_write64_bop:PROC

fwd_child PROC PUBLIC
    sub rsp, 0A8h
    mov [rsp+30h], rcx
    mov [rsp+38h], rdx
    mov [rsp+40h], r8
    mov [rsp+48h], r9
    mov [rsp+50h], r11
    mov [rsp+58h], r10
    movups [rsp+60h], xmm0
    movups [rsp+70h], xmm1
    movups [rsp+80h], xmm2
    movups [rsp+90h], xmm3
    mov rax, [rsp+0A8h]
    mov bridge_last_ret, rax
    mov ecx, r11d
    mov rdx, [rsp+30h]
    mov r8, [rsp+38h]
    mov r9, [rsp+40h]
    mov rax, [rsp+48h]
    mov [rsp+20h], rax
    mov rax, [rsp+58h]
    mov [rsp+28h], rax
    call bridge_log_call
    mov rcx, [rsp+30h]
    mov rdx, [rsp+38h]
    mov r8, [rsp+40h]
    mov r9, [rsp+48h]
    mov r11, [rsp+50h]
    mov r10, [rsp+58h]
    movups xmm0, [rsp+60h]
    movups xmm1, [rsp+70h]
    movups xmm2, [rsp+80h]
    movups xmm3, [rsp+90h]
    add rsp, 0A8h
    mov rcx, [rcx + 8]
    mov rax, [rcx]
    jmp QWORD PTR [rax + r11*8]
fwd_child ENDP

fwd_list_map PROC PUBLIC
    sub rsp, 0A8h
    mov [rsp+30h], rcx
    mov [rsp+38h], rdx
    mov [rsp+40h], r8
    mov [rsp+48h], r9
    mov [rsp+50h], r11
    mov [rsp+58h], r10
    movups [rsp+60h], xmm0
    movups [rsp+70h], xmm1
    movups [rsp+80h], xmm2
    movups [rsp+90h], xmm3
    mov rax, [rsp+0A8h]
    mov bridge_last_ret, rax
    mov ecx, r11d
    mov rdx, [rsp+30h]
    mov r8, [rsp+38h]
    mov r9, [rsp+40h]
    mov rax, [rsp+48h]
    mov [rsp+20h], rax
    mov rax, [rsp+58h]
    mov [rsp+28h], rax
    call bridge_log_call
    mov rcx, [rsp+30h]
    mov rdx, [rsp+38h]
    mov r8, [rsp+40h]
    mov r9, [rsp+48h]
    mov r11, [rsp+50h]
    mov r10, [rsp+58h]
    movups xmm0, [rsp+60h]
    movups xmm1, [rsp+70h]
    movups xmm2, [rsp+80h]
    movups xmm3, [rsp+90h]
    add rsp, 0A8h
    lea rax, bridge_list_pc_map
    movsx r11, WORD PTR [rax + r11*2]
    mov rcx, [rcx + 8]
    mov rax, [rcx]
    jmp QWORD PTR [rax + r11*8]
fwd_list_map ENDP

fwd_list_console PROC PUBLIC
    sub rsp, 0A8h
    mov [rsp+30h], rcx
    mov [rsp+38h], rdx
    mov [rsp+40h], r8
    mov [rsp+48h], r9
    mov [rsp+50h], r11
    mov [rsp+58h], r10
    movups [rsp+60h], xmm0
    movups [rsp+70h], xmm1
    movups [rsp+80h], xmm2
    movups [rsp+90h], xmm3
    mov rax, [rsp+0A8h]
    mov bridge_last_ret, rax
    mov ecx, r11d
    mov rdx, [rsp+30h]
    mov r8, [rsp+38h]
    mov r9, [rsp+40h]
    mov rax, [rsp+48h]
    mov [rsp+20h], rax
    mov rax, [rsp+58h]
    mov [rsp+28h], rax
    call bridge_log_call
    mov rcx, [rsp+30h]
    mov rdx, [rsp+38h]
    mov r8, [rsp+40h]
    mov r9, [rsp+48h]
    mov r11, [rsp+50h]
    mov r10, [rsp+58h]
    movups xmm0, [rsp+60h]
    movups xmm1, [rsp+70h]
    movups xmm2, [rsp+80h]
    movups xmm3, [rsp+90h]
    add rsp, 0A8h
    lea rax, bridge_list_pc_map
    movsx r11, WORD PTR [rax + r11*2]
    mov rcx, [rcx + 970h]
    mov rax, [rcx]
    jmp QWORD PTR [rax + r11*8]
fwd_list_console ENDP

high_common PROC PUBLIC
    sub rsp, 48h
    mov [rsp+20h], rcx
    mov [rsp+28h], rdx
    mov [rsp+30h], r8
    mov [rsp+38h], r9
    mov ecx, r11d
    mov edx, r10d
    lea r8, [rsp+20h]
    mov r9, [rsp+48h]
    call bridge_log_high
    add rsp, 48h
    ret
high_common ENDP

bop32_entry PROC PUBLIC
    mov rax, [rsp]
    mov bridge_last_bop_ret, rax
    jmp bridge_list_write32_bop
bop32_entry ENDP

bop64_entry PROC PUBLIC
    mov rax, [rsp]
    mov bridge_last_bop_ret, rax
    jmp bridge_list_write64_bop
bop64_entry ENDP

stub_bridge_fwd_list_map_tbl_0 PROC PUBLIC
    mov r10d, 0
    mov r11d, 0
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_0 ENDP

stub_bridge_fwd_list_map_tbl_1 PROC PUBLIC
    mov r10d, 0
    mov r11d, 1
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_1 ENDP

stub_bridge_fwd_list_map_tbl_2 PROC PUBLIC
    mov r10d, 0
    mov r11d, 2
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_2 ENDP

stub_bridge_fwd_list_map_tbl_3 PROC PUBLIC
    mov r10d, 0
    mov r11d, 3
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_3 ENDP

stub_bridge_fwd_list_map_tbl_4 PROC PUBLIC
    mov r10d, 0
    mov r11d, 4
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_4 ENDP

stub_bridge_fwd_list_map_tbl_5 PROC PUBLIC
    mov r10d, 0
    mov r11d, 5
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_5 ENDP

stub_bridge_fwd_list_map_tbl_6 PROC PUBLIC
    mov r10d, 0
    mov r11d, 6
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_6 ENDP

stub_bridge_fwd_list_map_tbl_7 PROC PUBLIC
    mov r10d, 0
    mov r11d, 7
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_7 ENDP

stub_bridge_fwd_list_map_tbl_8 PROC PUBLIC
    mov r10d, 0
    mov r11d, 8
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_8 ENDP

stub_bridge_fwd_list_map_tbl_9 PROC PUBLIC
    mov r10d, 0
    mov r11d, 9
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_9 ENDP

stub_bridge_fwd_list_map_tbl_10 PROC PUBLIC
    mov r10d, 0
    mov r11d, 10
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_10 ENDP

stub_bridge_fwd_list_map_tbl_11 PROC PUBLIC
    mov r10d, 0
    mov r11d, 11
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_11 ENDP

stub_bridge_fwd_list_map_tbl_12 PROC PUBLIC
    mov r10d, 0
    mov r11d, 12
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_12 ENDP

stub_bridge_fwd_list_map_tbl_13 PROC PUBLIC
    mov r10d, 0
    mov r11d, 13
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_13 ENDP

stub_bridge_fwd_list_map_tbl_14 PROC PUBLIC
    mov r10d, 0
    mov r11d, 14
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_14 ENDP

stub_bridge_fwd_list_map_tbl_15 PROC PUBLIC
    mov r10d, 0
    mov r11d, 15
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_15 ENDP

stub_bridge_fwd_list_map_tbl_16 PROC PUBLIC
    mov r10d, 0
    mov r11d, 16
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_16 ENDP

stub_bridge_fwd_list_map_tbl_17 PROC PUBLIC
    mov r10d, 0
    mov r11d, 17
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_17 ENDP

stub_bridge_fwd_list_map_tbl_18 PROC PUBLIC
    mov r10d, 0
    mov r11d, 18
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_18 ENDP

stub_bridge_fwd_list_map_tbl_19 PROC PUBLIC
    mov r10d, 0
    mov r11d, 19
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_19 ENDP

stub_bridge_fwd_list_map_tbl_20 PROC PUBLIC
    mov r10d, 0
    mov r11d, 20
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_20 ENDP

stub_bridge_fwd_list_map_tbl_21 PROC PUBLIC
    mov r10d, 0
    mov r11d, 21
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_21 ENDP

stub_bridge_fwd_list_map_tbl_22 PROC PUBLIC
    mov r10d, 0
    mov r11d, 22
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_22 ENDP

stub_bridge_fwd_list_map_tbl_23 PROC PUBLIC
    mov r10d, 0
    mov r11d, 23
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_23 ENDP

stub_bridge_fwd_list_map_tbl_24 PROC PUBLIC
    mov r10d, 0
    mov r11d, 24
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_24 ENDP

stub_bridge_fwd_list_map_tbl_25 PROC PUBLIC
    mov r10d, 0
    mov r11d, 25
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_25 ENDP

stub_bridge_fwd_list_map_tbl_26 PROC PUBLIC
    mov r10d, 0
    mov r11d, 26
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_26 ENDP

stub_bridge_fwd_list_map_tbl_27 PROC PUBLIC
    mov r10d, 0
    mov r11d, 27
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_27 ENDP

stub_bridge_fwd_list_map_tbl_28 PROC PUBLIC
    mov r10d, 0
    mov r11d, 28
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_28 ENDP

stub_bridge_fwd_list_map_tbl_29 PROC PUBLIC
    mov r10d, 0
    mov r11d, 29
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_29 ENDP

stub_bridge_fwd_list_map_tbl_30 PROC PUBLIC
    mov r10d, 0
    mov r11d, 30
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_30 ENDP

stub_bridge_fwd_list_map_tbl_31 PROC PUBLIC
    mov r10d, 0
    mov r11d, 31
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_31 ENDP

stub_bridge_fwd_list_map_tbl_32 PROC PUBLIC
    mov r10d, 0
    mov r11d, 32
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_32 ENDP

stub_bridge_fwd_list_map_tbl_33 PROC PUBLIC
    mov r10d, 0
    mov r11d, 33
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_33 ENDP

stub_bridge_fwd_list_map_tbl_34 PROC PUBLIC
    mov r10d, 0
    mov r11d, 34
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_34 ENDP

stub_bridge_fwd_list_map_tbl_35 PROC PUBLIC
    mov r10d, 0
    mov r11d, 35
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_35 ENDP

stub_bridge_fwd_list_map_tbl_36 PROC PUBLIC
    mov r10d, 0
    mov r11d, 36
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_36 ENDP

stub_bridge_fwd_list_map_tbl_37 PROC PUBLIC
    mov r10d, 0
    mov r11d, 37
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_37 ENDP

stub_bridge_fwd_list_map_tbl_38 PROC PUBLIC
    mov r10d, 0
    mov r11d, 38
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_38 ENDP

stub_bridge_fwd_list_map_tbl_39 PROC PUBLIC
    mov r10d, 0
    mov r11d, 39
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_39 ENDP

stub_bridge_fwd_list_map_tbl_40 PROC PUBLIC
    mov r10d, 0
    mov r11d, 40
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_40 ENDP

stub_bridge_fwd_list_map_tbl_41 PROC PUBLIC
    mov r10d, 0
    mov r11d, 41
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_41 ENDP

stub_bridge_fwd_list_map_tbl_42 PROC PUBLIC
    mov r10d, 0
    mov r11d, 42
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_42 ENDP

stub_bridge_fwd_list_map_tbl_43 PROC PUBLIC
    mov r10d, 0
    mov r11d, 43
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_43 ENDP

stub_bridge_fwd_list_map_tbl_44 PROC PUBLIC
    mov r10d, 0
    mov r11d, 44
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_44 ENDP

stub_bridge_fwd_list_map_tbl_45 PROC PUBLIC
    mov r10d, 0
    mov r11d, 45
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_45 ENDP

stub_bridge_fwd_list_map_tbl_46 PROC PUBLIC
    mov r10d, 0
    mov r11d, 46
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_46 ENDP

stub_bridge_fwd_list_map_tbl_47 PROC PUBLIC
    mov r10d, 0
    mov r11d, 47
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_47 ENDP

stub_bridge_fwd_list_map_tbl_48 PROC PUBLIC
    mov r10d, 0
    mov r11d, 48
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_48 ENDP

stub_bridge_fwd_list_map_tbl_49 PROC PUBLIC
    mov r10d, 0
    mov r11d, 49
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_49 ENDP

stub_bridge_fwd_list_map_tbl_50 PROC PUBLIC
    mov r10d, 0
    mov r11d, 50
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_50 ENDP

stub_bridge_fwd_list_map_tbl_51 PROC PUBLIC
    mov r10d, 0
    mov r11d, 51
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_51 ENDP

stub_bridge_fwd_list_map_tbl_52 PROC PUBLIC
    mov r10d, 0
    mov r11d, 52
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_52 ENDP

stub_bridge_fwd_list_map_tbl_53 PROC PUBLIC
    mov r10d, 0
    mov r11d, 53
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_53 ENDP

stub_bridge_fwd_list_map_tbl_54 PROC PUBLIC
    mov r10d, 0
    mov r11d, 54
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_54 ENDP

stub_bridge_fwd_list_map_tbl_55 PROC PUBLIC
    mov r10d, 0
    mov r11d, 55
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_55 ENDP

stub_bridge_fwd_list_map_tbl_56 PROC PUBLIC
    mov r10d, 0
    mov r11d, 56
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_56 ENDP

stub_bridge_fwd_list_map_tbl_57 PROC PUBLIC
    mov r10d, 0
    mov r11d, 57
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_57 ENDP

stub_bridge_fwd_list_map_tbl_58 PROC PUBLIC
    mov r10d, 0
    mov r11d, 58
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_58 ENDP

stub_bridge_fwd_list_map_tbl_59 PROC PUBLIC
    mov r10d, 0
    mov r11d, 59
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_59 ENDP

stub_bridge_fwd_list_map_tbl_60 PROC PUBLIC
    mov r10d, 0
    mov r11d, 60
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_60 ENDP

stub_bridge_fwd_list_map_tbl_61 PROC PUBLIC
    mov r10d, 0
    mov r11d, 61
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_61 ENDP

stub_bridge_fwd_list_map_tbl_62 PROC PUBLIC
    mov r10d, 0
    mov r11d, 62
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_62 ENDP

stub_bridge_fwd_list_map_tbl_63 PROC PUBLIC
    mov r10d, 0
    mov r11d, 63
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_63 ENDP

stub_bridge_fwd_list_map_tbl_64 PROC PUBLIC
    mov r10d, 0
    mov r11d, 64
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_64 ENDP

stub_bridge_fwd_list_map_tbl_65 PROC PUBLIC
    mov r10d, 0
    mov r11d, 65
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_65 ENDP

stub_bridge_fwd_list_map_tbl_66 PROC PUBLIC
    mov r10d, 0
    mov r11d, 66
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_66 ENDP

stub_bridge_fwd_list_map_tbl_67 PROC PUBLIC
    mov r10d, 0
    mov r11d, 67
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_67 ENDP

stub_bridge_fwd_list_map_tbl_68 PROC PUBLIC
    mov r10d, 0
    mov r11d, 68
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_68 ENDP

stub_bridge_fwd_list_map_tbl_69 PROC PUBLIC
    mov r10d, 0
    mov r11d, 69
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_69 ENDP

stub_bridge_fwd_list_map_tbl_70 PROC PUBLIC
    mov r10d, 0
    mov r11d, 70
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_70 ENDP

stub_bridge_fwd_list_map_tbl_71 PROC PUBLIC
    mov r10d, 0
    mov r11d, 71
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_71 ENDP

stub_bridge_fwd_list_map_tbl_72 PROC PUBLIC
    mov r10d, 0
    mov r11d, 72
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_72 ENDP

stub_bridge_fwd_list_map_tbl_73 PROC PUBLIC
    mov r10d, 0
    mov r11d, 73
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_73 ENDP

stub_bridge_fwd_list_map_tbl_74 PROC PUBLIC
    mov r10d, 0
    mov r11d, 74
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_74 ENDP

stub_bridge_fwd_list_map_tbl_75 PROC PUBLIC
    mov r10d, 0
    mov r11d, 75
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_75 ENDP

stub_bridge_fwd_list_map_tbl_76 PROC PUBLIC
    mov r10d, 0
    mov r11d, 76
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_76 ENDP

stub_bridge_fwd_list_map_tbl_77 PROC PUBLIC
    mov r10d, 0
    mov r11d, 77
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_77 ENDP

stub_bridge_fwd_list_map_tbl_78 PROC PUBLIC
    mov r10d, 0
    mov r11d, 78
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_78 ENDP

stub_bridge_fwd_list_map_tbl_79 PROC PUBLIC
    mov r10d, 0
    mov r11d, 79
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_79 ENDP

stub_bridge_fwd_list_map_tbl_80 PROC PUBLIC
    mov r10d, 0
    mov r11d, 80
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_80 ENDP

stub_bridge_fwd_list_map_tbl_81 PROC PUBLIC
    mov r10d, 0
    mov r11d, 81
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_81 ENDP

stub_bridge_fwd_list_map_tbl_82 PROC PUBLIC
    mov r10d, 0
    mov r11d, 82
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_82 ENDP

stub_bridge_fwd_list_map_tbl_83 PROC PUBLIC
    mov r10d, 0
    mov r11d, 83
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_83 ENDP

stub_bridge_fwd_list_map_tbl_84 PROC PUBLIC
    mov r10d, 0
    mov r11d, 84
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_84 ENDP

stub_bridge_fwd_list_map_tbl_85 PROC PUBLIC
    mov r10d, 0
    mov r11d, 85
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_85 ENDP

stub_bridge_fwd_list_map_tbl_86 PROC PUBLIC
    mov r10d, 0
    mov r11d, 86
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_86 ENDP

stub_bridge_fwd_list_map_tbl_87 PROC PUBLIC
    mov r10d, 0
    mov r11d, 87
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_87 ENDP

stub_bridge_fwd_list_map_tbl_88 PROC PUBLIC
    mov r10d, 0
    mov r11d, 88
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_88 ENDP

stub_bridge_fwd_list_map_tbl_89 PROC PUBLIC
    mov r10d, 0
    mov r11d, 89
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_89 ENDP

stub_bridge_fwd_list_map_tbl_90 PROC PUBLIC
    mov r10d, 0
    mov r11d, 90
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_90 ENDP

stub_bridge_fwd_list_map_tbl_91 PROC PUBLIC
    mov r10d, 0
    mov r11d, 91
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_91 ENDP

stub_bridge_fwd_list_map_tbl_92 PROC PUBLIC
    mov r10d, 0
    mov r11d, 92
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_92 ENDP

stub_bridge_fwd_list_map_tbl_93 PROC PUBLIC
    mov r10d, 0
    mov r11d, 93
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_93 ENDP

stub_bridge_fwd_list_map_tbl_94 PROC PUBLIC
    mov r10d, 0
    mov r11d, 94
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_94 ENDP

stub_bridge_fwd_list_map_tbl_95 PROC PUBLIC
    mov r10d, 0
    mov r11d, 95
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_95 ENDP

stub_bridge_fwd_list_map_tbl_96 PROC PUBLIC
    mov r10d, 0
    mov r11d, 96
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_96 ENDP

stub_bridge_fwd_list_map_tbl_97 PROC PUBLIC
    mov r10d, 0
    mov r11d, 97
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_97 ENDP

stub_bridge_fwd_list_map_tbl_98 PROC PUBLIC
    mov r10d, 0
    mov r11d, 98
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_98 ENDP

stub_bridge_fwd_list_map_tbl_99 PROC PUBLIC
    mov r10d, 0
    mov r11d, 99
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_99 ENDP

stub_bridge_fwd_list_map_tbl_100 PROC PUBLIC
    mov r10d, 0
    mov r11d, 100
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_100 ENDP

stub_bridge_fwd_list_map_tbl_101 PROC PUBLIC
    mov r10d, 0
    mov r11d, 101
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_101 ENDP

stub_bridge_fwd_list_map_tbl_102 PROC PUBLIC
    mov r10d, 0
    mov r11d, 102
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_102 ENDP

stub_bridge_fwd_list_map_tbl_103 PROC PUBLIC
    mov r10d, 0
    mov r11d, 103
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_103 ENDP

stub_bridge_fwd_list_map_tbl_104 PROC PUBLIC
    mov r10d, 0
    mov r11d, 104
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_104 ENDP

stub_bridge_fwd_list_map_tbl_105 PROC PUBLIC
    mov r10d, 0
    mov r11d, 105
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_105 ENDP

stub_bridge_fwd_list_map_tbl_106 PROC PUBLIC
    mov r10d, 0
    mov r11d, 106
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_106 ENDP

stub_bridge_fwd_list_map_tbl_107 PROC PUBLIC
    mov r10d, 0
    mov r11d, 107
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_107 ENDP

stub_bridge_fwd_list_map_tbl_108 PROC PUBLIC
    mov r10d, 0
    mov r11d, 108
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_108 ENDP

stub_bridge_fwd_list_map_tbl_109 PROC PUBLIC
    mov r10d, 0
    mov r11d, 109
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_109 ENDP

stub_bridge_fwd_list_map_tbl_110 PROC PUBLIC
    mov r10d, 0
    mov r11d, 110
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_110 ENDP

stub_bridge_fwd_list_map_tbl_111 PROC PUBLIC
    mov r10d, 0
    mov r11d, 111
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_111 ENDP

stub_bridge_fwd_list_map_tbl_112 PROC PUBLIC
    mov r10d, 0
    mov r11d, 112
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_112 ENDP

stub_bridge_fwd_list_map_tbl_113 PROC PUBLIC
    mov r10d, 0
    mov r11d, 113
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_113 ENDP

stub_bridge_fwd_list_map_tbl_114 PROC PUBLIC
    mov r10d, 0
    mov r11d, 114
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_114 ENDP

stub_bridge_fwd_list_map_tbl_115 PROC PUBLIC
    mov r10d, 0
    mov r11d, 115
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_115 ENDP

stub_bridge_fwd_list_map_tbl_116 PROC PUBLIC
    mov r10d, 0
    mov r11d, 116
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_116 ENDP

stub_bridge_fwd_list_map_tbl_117 PROC PUBLIC
    mov r10d, 0
    mov r11d, 117
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_117 ENDP

stub_bridge_fwd_list_map_tbl_118 PROC PUBLIC
    mov r10d, 0
    mov r11d, 118
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_118 ENDP

stub_bridge_fwd_list_map_tbl_119 PROC PUBLIC
    mov r10d, 0
    mov r11d, 119
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_119 ENDP

stub_bridge_fwd_list_map_tbl_120 PROC PUBLIC
    mov r10d, 0
    mov r11d, 120
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_120 ENDP

stub_bridge_fwd_list_map_tbl_121 PROC PUBLIC
    mov r10d, 0
    mov r11d, 121
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_121 ENDP

stub_bridge_fwd_list_map_tbl_122 PROC PUBLIC
    mov r10d, 0
    mov r11d, 122
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_122 ENDP

stub_bridge_fwd_list_map_tbl_123 PROC PUBLIC
    mov r10d, 0
    mov r11d, 123
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_123 ENDP

stub_bridge_fwd_list_map_tbl_124 PROC PUBLIC
    mov r10d, 0
    mov r11d, 124
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_124 ENDP

stub_bridge_fwd_list_map_tbl_125 PROC PUBLIC
    mov r10d, 0
    mov r11d, 125
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_125 ENDP

stub_bridge_fwd_list_map_tbl_126 PROC PUBLIC
    mov r10d, 0
    mov r11d, 126
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_126 ENDP

stub_bridge_fwd_list_map_tbl_127 PROC PUBLIC
    mov r10d, 0
    mov r11d, 127
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_127 ENDP

stub_bridge_fwd_list_map_tbl_128 PROC PUBLIC
    mov r10d, 0
    mov r11d, 128
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_128 ENDP

stub_bridge_fwd_list_map_tbl_129 PROC PUBLIC
    mov r10d, 0
    mov r11d, 129
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_129 ENDP

stub_bridge_fwd_list_map_tbl_130 PROC PUBLIC
    mov r10d, 0
    mov r11d, 130
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_130 ENDP

stub_bridge_fwd_list_map_tbl_131 PROC PUBLIC
    mov r10d, 0
    mov r11d, 131
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_131 ENDP

stub_bridge_fwd_list_map_tbl_132 PROC PUBLIC
    mov r10d, 0
    mov r11d, 132
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_132 ENDP

stub_bridge_fwd_list_map_tbl_133 PROC PUBLIC
    mov r10d, 0
    mov r11d, 133
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_133 ENDP

stub_bridge_fwd_list_map_tbl_134 PROC PUBLIC
    mov r10d, 0
    mov r11d, 134
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_134 ENDP

stub_bridge_fwd_list_map_tbl_135 PROC PUBLIC
    mov r10d, 0
    mov r11d, 135
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_135 ENDP

stub_bridge_fwd_list_map_tbl_136 PROC PUBLIC
    mov r10d, 0
    mov r11d, 136
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_136 ENDP

stub_bridge_fwd_list_map_tbl_137 PROC PUBLIC
    mov r10d, 0
    mov r11d, 137
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_137 ENDP

stub_bridge_fwd_list_map_tbl_138 PROC PUBLIC
    mov r10d, 0
    mov r11d, 138
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_138 ENDP

stub_bridge_fwd_list_map_tbl_139 PROC PUBLIC
    mov r10d, 0
    mov r11d, 139
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_139 ENDP

stub_bridge_fwd_list_map_tbl_140 PROC PUBLIC
    mov r10d, 0
    mov r11d, 140
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_140 ENDP

stub_bridge_fwd_list_map_tbl_141 PROC PUBLIC
    mov r10d, 0
    mov r11d, 141
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_141 ENDP

stub_bridge_fwd_list_map_tbl_142 PROC PUBLIC
    mov r10d, 0
    mov r11d, 142
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_142 ENDP

stub_bridge_fwd_list_map_tbl_143 PROC PUBLIC
    mov r10d, 0
    mov r11d, 143
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_143 ENDP

stub_bridge_fwd_list_map_tbl_144 PROC PUBLIC
    mov r10d, 0
    mov r11d, 144
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_144 ENDP

stub_bridge_fwd_list_map_tbl_145 PROC PUBLIC
    mov r10d, 0
    mov r11d, 145
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_145 ENDP

stub_bridge_fwd_list_map_tbl_146 PROC PUBLIC
    mov r10d, 0
    mov r11d, 146
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_146 ENDP

stub_bridge_fwd_list_map_tbl_147 PROC PUBLIC
    mov r10d, 0
    mov r11d, 147
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_147 ENDP

stub_bridge_fwd_list_map_tbl_148 PROC PUBLIC
    mov r10d, 0
    mov r11d, 148
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_148 ENDP

stub_bridge_fwd_list_map_tbl_149 PROC PUBLIC
    mov r10d, 0
    mov r11d, 149
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_149 ENDP

stub_bridge_fwd_list_map_tbl_150 PROC PUBLIC
    mov r10d, 0
    mov r11d, 150
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_150 ENDP

stub_bridge_fwd_list_map_tbl_151 PROC PUBLIC
    mov r10d, 0
    mov r11d, 151
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_151 ENDP

stub_bridge_fwd_list_map_tbl_152 PROC PUBLIC
    mov r10d, 0
    mov r11d, 152
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_152 ENDP

stub_bridge_fwd_list_map_tbl_153 PROC PUBLIC
    mov r10d, 0
    mov r11d, 153
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_153 ENDP

stub_bridge_fwd_list_map_tbl_154 PROC PUBLIC
    mov r10d, 0
    mov r11d, 154
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_154 ENDP

stub_bridge_fwd_list_map_tbl_155 PROC PUBLIC
    mov r10d, 0
    mov r11d, 155
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_155 ENDP

stub_bridge_fwd_list_map_tbl_156 PROC PUBLIC
    mov r10d, 0
    mov r11d, 156
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_156 ENDP

stub_bridge_fwd_list_map_tbl_157 PROC PUBLIC
    mov r10d, 0
    mov r11d, 157
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_157 ENDP

stub_bridge_fwd_list_map_tbl_158 PROC PUBLIC
    mov r10d, 0
    mov r11d, 158
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_158 ENDP

stub_bridge_fwd_list_map_tbl_159 PROC PUBLIC
    mov r10d, 0
    mov r11d, 159
    jmp fwd_list_map
stub_bridge_fwd_list_map_tbl_159 ENDP

stub_bridge_fwd_list_console_tbl_0 PROC PUBLIC
    mov r10d, 0
    mov r11d, 0
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_0 ENDP

stub_bridge_fwd_list_console_tbl_1 PROC PUBLIC
    mov r10d, 0
    mov r11d, 1
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_1 ENDP

stub_bridge_fwd_list_console_tbl_2 PROC PUBLIC
    mov r10d, 0
    mov r11d, 2
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_2 ENDP

stub_bridge_fwd_list_console_tbl_3 PROC PUBLIC
    mov r10d, 0
    mov r11d, 3
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_3 ENDP

stub_bridge_fwd_list_console_tbl_4 PROC PUBLIC
    mov r10d, 0
    mov r11d, 4
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_4 ENDP

stub_bridge_fwd_list_console_tbl_5 PROC PUBLIC
    mov r10d, 0
    mov r11d, 5
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_5 ENDP

stub_bridge_fwd_list_console_tbl_6 PROC PUBLIC
    mov r10d, 0
    mov r11d, 6
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_6 ENDP

stub_bridge_fwd_list_console_tbl_7 PROC PUBLIC
    mov r10d, 0
    mov r11d, 7
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_7 ENDP

stub_bridge_fwd_list_console_tbl_8 PROC PUBLIC
    mov r10d, 0
    mov r11d, 8
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_8 ENDP

stub_bridge_fwd_list_console_tbl_9 PROC PUBLIC
    mov r10d, 0
    mov r11d, 9
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_9 ENDP

stub_bridge_fwd_list_console_tbl_10 PROC PUBLIC
    mov r10d, 0
    mov r11d, 10
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_10 ENDP

stub_bridge_fwd_list_console_tbl_11 PROC PUBLIC
    mov r10d, 0
    mov r11d, 11
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_11 ENDP

stub_bridge_fwd_list_console_tbl_12 PROC PUBLIC
    mov r10d, 0
    mov r11d, 12
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_12 ENDP

stub_bridge_fwd_list_console_tbl_13 PROC PUBLIC
    mov r10d, 0
    mov r11d, 13
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_13 ENDP

stub_bridge_fwd_list_console_tbl_14 PROC PUBLIC
    mov r10d, 0
    mov r11d, 14
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_14 ENDP

stub_bridge_fwd_list_console_tbl_15 PROC PUBLIC
    mov r10d, 0
    mov r11d, 15
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_15 ENDP

stub_bridge_fwd_list_console_tbl_16 PROC PUBLIC
    mov r10d, 0
    mov r11d, 16
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_16 ENDP

stub_bridge_fwd_list_console_tbl_17 PROC PUBLIC
    mov r10d, 0
    mov r11d, 17
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_17 ENDP

stub_bridge_fwd_list_console_tbl_18 PROC PUBLIC
    mov r10d, 0
    mov r11d, 18
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_18 ENDP

stub_bridge_fwd_list_console_tbl_19 PROC PUBLIC
    mov r10d, 0
    mov r11d, 19
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_19 ENDP

stub_bridge_fwd_list_console_tbl_20 PROC PUBLIC
    mov r10d, 0
    mov r11d, 20
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_20 ENDP

stub_bridge_fwd_list_console_tbl_21 PROC PUBLIC
    mov r10d, 0
    mov r11d, 21
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_21 ENDP

stub_bridge_fwd_list_console_tbl_22 PROC PUBLIC
    mov r10d, 0
    mov r11d, 22
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_22 ENDP

stub_bridge_fwd_list_console_tbl_23 PROC PUBLIC
    mov r10d, 0
    mov r11d, 23
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_23 ENDP

stub_bridge_fwd_list_console_tbl_24 PROC PUBLIC
    mov r10d, 0
    mov r11d, 24
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_24 ENDP

stub_bridge_fwd_list_console_tbl_25 PROC PUBLIC
    mov r10d, 0
    mov r11d, 25
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_25 ENDP

stub_bridge_fwd_list_console_tbl_26 PROC PUBLIC
    mov r10d, 0
    mov r11d, 26
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_26 ENDP

stub_bridge_fwd_list_console_tbl_27 PROC PUBLIC
    mov r10d, 0
    mov r11d, 27
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_27 ENDP

stub_bridge_fwd_list_console_tbl_28 PROC PUBLIC
    mov r10d, 0
    mov r11d, 28
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_28 ENDP

stub_bridge_fwd_list_console_tbl_29 PROC PUBLIC
    mov r10d, 0
    mov r11d, 29
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_29 ENDP

stub_bridge_fwd_list_console_tbl_30 PROC PUBLIC
    mov r10d, 0
    mov r11d, 30
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_30 ENDP

stub_bridge_fwd_list_console_tbl_31 PROC PUBLIC
    mov r10d, 0
    mov r11d, 31
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_31 ENDP

stub_bridge_fwd_list_console_tbl_32 PROC PUBLIC
    mov r10d, 0
    mov r11d, 32
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_32 ENDP

stub_bridge_fwd_list_console_tbl_33 PROC PUBLIC
    mov r10d, 0
    mov r11d, 33
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_33 ENDP

stub_bridge_fwd_list_console_tbl_34 PROC PUBLIC
    mov r10d, 0
    mov r11d, 34
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_34 ENDP

stub_bridge_fwd_list_console_tbl_35 PROC PUBLIC
    mov r10d, 0
    mov r11d, 35
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_35 ENDP

stub_bridge_fwd_list_console_tbl_36 PROC PUBLIC
    mov r10d, 0
    mov r11d, 36
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_36 ENDP

stub_bridge_fwd_list_console_tbl_37 PROC PUBLIC
    mov r10d, 0
    mov r11d, 37
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_37 ENDP

stub_bridge_fwd_list_console_tbl_38 PROC PUBLIC
    mov r10d, 0
    mov r11d, 38
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_38 ENDP

stub_bridge_fwd_list_console_tbl_39 PROC PUBLIC
    mov r10d, 0
    mov r11d, 39
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_39 ENDP

stub_bridge_fwd_list_console_tbl_40 PROC PUBLIC
    mov r10d, 0
    mov r11d, 40
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_40 ENDP

stub_bridge_fwd_list_console_tbl_41 PROC PUBLIC
    mov r10d, 0
    mov r11d, 41
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_41 ENDP

stub_bridge_fwd_list_console_tbl_42 PROC PUBLIC
    mov r10d, 0
    mov r11d, 42
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_42 ENDP

stub_bridge_fwd_list_console_tbl_43 PROC PUBLIC
    mov r10d, 0
    mov r11d, 43
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_43 ENDP

stub_bridge_fwd_list_console_tbl_44 PROC PUBLIC
    mov r10d, 0
    mov r11d, 44
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_44 ENDP

stub_bridge_fwd_list_console_tbl_45 PROC PUBLIC
    mov r10d, 0
    mov r11d, 45
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_45 ENDP

stub_bridge_fwd_list_console_tbl_46 PROC PUBLIC
    mov r10d, 0
    mov r11d, 46
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_46 ENDP

stub_bridge_fwd_list_console_tbl_47 PROC PUBLIC
    mov r10d, 0
    mov r11d, 47
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_47 ENDP

stub_bridge_fwd_list_console_tbl_48 PROC PUBLIC
    mov r10d, 0
    mov r11d, 48
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_48 ENDP

stub_bridge_fwd_list_console_tbl_49 PROC PUBLIC
    mov r10d, 0
    mov r11d, 49
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_49 ENDP

stub_bridge_fwd_list_console_tbl_50 PROC PUBLIC
    mov r10d, 0
    mov r11d, 50
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_50 ENDP

stub_bridge_fwd_list_console_tbl_51 PROC PUBLIC
    mov r10d, 0
    mov r11d, 51
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_51 ENDP

stub_bridge_fwd_list_console_tbl_52 PROC PUBLIC
    mov r10d, 0
    mov r11d, 52
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_52 ENDP

stub_bridge_fwd_list_console_tbl_53 PROC PUBLIC
    mov r10d, 0
    mov r11d, 53
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_53 ENDP

stub_bridge_fwd_list_console_tbl_54 PROC PUBLIC
    mov r10d, 0
    mov r11d, 54
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_54 ENDP

stub_bridge_fwd_list_console_tbl_55 PROC PUBLIC
    mov r10d, 0
    mov r11d, 55
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_55 ENDP

stub_bridge_fwd_list_console_tbl_56 PROC PUBLIC
    mov r10d, 0
    mov r11d, 56
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_56 ENDP

stub_bridge_fwd_list_console_tbl_57 PROC PUBLIC
    mov r10d, 0
    mov r11d, 57
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_57 ENDP

stub_bridge_fwd_list_console_tbl_58 PROC PUBLIC
    mov r10d, 0
    mov r11d, 58
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_58 ENDP

stub_bridge_fwd_list_console_tbl_59 PROC PUBLIC
    mov r10d, 0
    mov r11d, 59
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_59 ENDP

stub_bridge_fwd_list_console_tbl_60 PROC PUBLIC
    mov r10d, 0
    mov r11d, 60
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_60 ENDP

stub_bridge_fwd_list_console_tbl_61 PROC PUBLIC
    mov r10d, 0
    mov r11d, 61
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_61 ENDP

stub_bridge_fwd_list_console_tbl_62 PROC PUBLIC
    mov r10d, 0
    mov r11d, 62
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_62 ENDP

stub_bridge_fwd_list_console_tbl_63 PROC PUBLIC
    mov r10d, 0
    mov r11d, 63
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_63 ENDP

stub_bridge_fwd_list_console_tbl_64 PROC PUBLIC
    mov r10d, 0
    mov r11d, 64
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_64 ENDP

stub_bridge_fwd_list_console_tbl_65 PROC PUBLIC
    mov r10d, 0
    mov r11d, 65
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_65 ENDP

stub_bridge_fwd_list_console_tbl_66 PROC PUBLIC
    mov r10d, 0
    mov r11d, 66
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_66 ENDP

stub_bridge_fwd_list_console_tbl_67 PROC PUBLIC
    mov r10d, 0
    mov r11d, 67
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_67 ENDP

stub_bridge_fwd_list_console_tbl_68 PROC PUBLIC
    mov r10d, 0
    mov r11d, 68
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_68 ENDP

stub_bridge_fwd_list_console_tbl_69 PROC PUBLIC
    mov r10d, 0
    mov r11d, 69
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_69 ENDP

stub_bridge_fwd_list_console_tbl_70 PROC PUBLIC
    mov r10d, 0
    mov r11d, 70
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_70 ENDP

stub_bridge_fwd_list_console_tbl_71 PROC PUBLIC
    mov r10d, 0
    mov r11d, 71
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_71 ENDP

stub_bridge_fwd_list_console_tbl_72 PROC PUBLIC
    mov r10d, 0
    mov r11d, 72
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_72 ENDP

stub_bridge_fwd_list_console_tbl_73 PROC PUBLIC
    mov r10d, 0
    mov r11d, 73
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_73 ENDP

stub_bridge_fwd_list_console_tbl_74 PROC PUBLIC
    mov r10d, 0
    mov r11d, 74
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_74 ENDP

stub_bridge_fwd_list_console_tbl_75 PROC PUBLIC
    mov r10d, 0
    mov r11d, 75
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_75 ENDP

stub_bridge_fwd_list_console_tbl_76 PROC PUBLIC
    mov r10d, 0
    mov r11d, 76
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_76 ENDP

stub_bridge_fwd_list_console_tbl_77 PROC PUBLIC
    mov r10d, 0
    mov r11d, 77
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_77 ENDP

stub_bridge_fwd_list_console_tbl_78 PROC PUBLIC
    mov r10d, 0
    mov r11d, 78
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_78 ENDP

stub_bridge_fwd_list_console_tbl_79 PROC PUBLIC
    mov r10d, 0
    mov r11d, 79
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_79 ENDP

stub_bridge_fwd_list_console_tbl_80 PROC PUBLIC
    mov r10d, 0
    mov r11d, 80
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_80 ENDP

stub_bridge_fwd_list_console_tbl_81 PROC PUBLIC
    mov r10d, 0
    mov r11d, 81
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_81 ENDP

stub_bridge_fwd_list_console_tbl_82 PROC PUBLIC
    mov r10d, 0
    mov r11d, 82
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_82 ENDP

stub_bridge_fwd_list_console_tbl_83 PROC PUBLIC
    mov r10d, 0
    mov r11d, 83
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_83 ENDP

stub_bridge_fwd_list_console_tbl_84 PROC PUBLIC
    mov r10d, 0
    mov r11d, 84
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_84 ENDP

stub_bridge_fwd_list_console_tbl_85 PROC PUBLIC
    mov r10d, 0
    mov r11d, 85
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_85 ENDP

stub_bridge_fwd_list_console_tbl_86 PROC PUBLIC
    mov r10d, 0
    mov r11d, 86
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_86 ENDP

stub_bridge_fwd_list_console_tbl_87 PROC PUBLIC
    mov r10d, 0
    mov r11d, 87
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_87 ENDP

stub_bridge_fwd_list_console_tbl_88 PROC PUBLIC
    mov r10d, 0
    mov r11d, 88
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_88 ENDP

stub_bridge_fwd_list_console_tbl_89 PROC PUBLIC
    mov r10d, 0
    mov r11d, 89
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_89 ENDP

stub_bridge_fwd_list_console_tbl_90 PROC PUBLIC
    mov r10d, 0
    mov r11d, 90
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_90 ENDP

stub_bridge_fwd_list_console_tbl_91 PROC PUBLIC
    mov r10d, 0
    mov r11d, 91
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_91 ENDP

stub_bridge_fwd_list_console_tbl_92 PROC PUBLIC
    mov r10d, 0
    mov r11d, 92
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_92 ENDP

stub_bridge_fwd_list_console_tbl_93 PROC PUBLIC
    mov r10d, 0
    mov r11d, 93
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_93 ENDP

stub_bridge_fwd_list_console_tbl_94 PROC PUBLIC
    mov r10d, 0
    mov r11d, 94
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_94 ENDP

stub_bridge_fwd_list_console_tbl_95 PROC PUBLIC
    mov r10d, 0
    mov r11d, 95
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_95 ENDP

stub_bridge_fwd_list_console_tbl_96 PROC PUBLIC
    mov r10d, 0
    mov r11d, 96
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_96 ENDP

stub_bridge_fwd_list_console_tbl_97 PROC PUBLIC
    mov r10d, 0
    mov r11d, 97
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_97 ENDP

stub_bridge_fwd_list_console_tbl_98 PROC PUBLIC
    mov r10d, 0
    mov r11d, 98
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_98 ENDP

stub_bridge_fwd_list_console_tbl_99 PROC PUBLIC
    mov r10d, 0
    mov r11d, 99
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_99 ENDP

stub_bridge_fwd_list_console_tbl_100 PROC PUBLIC
    mov r10d, 0
    mov r11d, 100
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_100 ENDP

stub_bridge_fwd_list_console_tbl_101 PROC PUBLIC
    mov r10d, 0
    mov r11d, 101
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_101 ENDP

stub_bridge_fwd_list_console_tbl_102 PROC PUBLIC
    mov r10d, 0
    mov r11d, 102
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_102 ENDP

stub_bridge_fwd_list_console_tbl_103 PROC PUBLIC
    mov r10d, 0
    mov r11d, 103
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_103 ENDP

stub_bridge_fwd_list_console_tbl_104 PROC PUBLIC
    mov r10d, 0
    mov r11d, 104
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_104 ENDP

stub_bridge_fwd_list_console_tbl_105 PROC PUBLIC
    mov r10d, 0
    mov r11d, 105
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_105 ENDP

stub_bridge_fwd_list_console_tbl_106 PROC PUBLIC
    mov r10d, 0
    mov r11d, 106
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_106 ENDP

stub_bridge_fwd_list_console_tbl_107 PROC PUBLIC
    mov r10d, 0
    mov r11d, 107
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_107 ENDP

stub_bridge_fwd_list_console_tbl_108 PROC PUBLIC
    mov r10d, 0
    mov r11d, 108
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_108 ENDP

stub_bridge_fwd_list_console_tbl_109 PROC PUBLIC
    mov r10d, 0
    mov r11d, 109
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_109 ENDP

stub_bridge_fwd_list_console_tbl_110 PROC PUBLIC
    mov r10d, 0
    mov r11d, 110
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_110 ENDP

stub_bridge_fwd_list_console_tbl_111 PROC PUBLIC
    mov r10d, 0
    mov r11d, 111
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_111 ENDP

stub_bridge_fwd_list_console_tbl_112 PROC PUBLIC
    mov r10d, 0
    mov r11d, 112
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_112 ENDP

stub_bridge_fwd_list_console_tbl_113 PROC PUBLIC
    mov r10d, 0
    mov r11d, 113
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_113 ENDP

stub_bridge_fwd_list_console_tbl_114 PROC PUBLIC
    mov r10d, 0
    mov r11d, 114
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_114 ENDP

stub_bridge_fwd_list_console_tbl_115 PROC PUBLIC
    mov r10d, 0
    mov r11d, 115
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_115 ENDP

stub_bridge_fwd_list_console_tbl_116 PROC PUBLIC
    mov r10d, 0
    mov r11d, 116
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_116 ENDP

stub_bridge_fwd_list_console_tbl_117 PROC PUBLIC
    mov r10d, 0
    mov r11d, 117
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_117 ENDP

stub_bridge_fwd_list_console_tbl_118 PROC PUBLIC
    mov r10d, 0
    mov r11d, 118
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_118 ENDP

stub_bridge_fwd_list_console_tbl_119 PROC PUBLIC
    mov r10d, 0
    mov r11d, 119
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_119 ENDP

stub_bridge_fwd_list_console_tbl_120 PROC PUBLIC
    mov r10d, 0
    mov r11d, 120
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_120 ENDP

stub_bridge_fwd_list_console_tbl_121 PROC PUBLIC
    mov r10d, 0
    mov r11d, 121
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_121 ENDP

stub_bridge_fwd_list_console_tbl_122 PROC PUBLIC
    mov r10d, 0
    mov r11d, 122
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_122 ENDP

stub_bridge_fwd_list_console_tbl_123 PROC PUBLIC
    mov r10d, 0
    mov r11d, 123
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_123 ENDP

stub_bridge_fwd_list_console_tbl_124 PROC PUBLIC
    mov r10d, 0
    mov r11d, 124
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_124 ENDP

stub_bridge_fwd_list_console_tbl_125 PROC PUBLIC
    mov r10d, 0
    mov r11d, 125
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_125 ENDP

stub_bridge_fwd_list_console_tbl_126 PROC PUBLIC
    mov r10d, 0
    mov r11d, 126
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_126 ENDP

stub_bridge_fwd_list_console_tbl_127 PROC PUBLIC
    mov r10d, 0
    mov r11d, 127
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_127 ENDP

stub_bridge_fwd_list_console_tbl_128 PROC PUBLIC
    mov r10d, 0
    mov r11d, 128
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_128 ENDP

stub_bridge_fwd_list_console_tbl_129 PROC PUBLIC
    mov r10d, 0
    mov r11d, 129
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_129 ENDP

stub_bridge_fwd_list_console_tbl_130 PROC PUBLIC
    mov r10d, 0
    mov r11d, 130
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_130 ENDP

stub_bridge_fwd_list_console_tbl_131 PROC PUBLIC
    mov r10d, 0
    mov r11d, 131
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_131 ENDP

stub_bridge_fwd_list_console_tbl_132 PROC PUBLIC
    mov r10d, 0
    mov r11d, 132
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_132 ENDP

stub_bridge_fwd_list_console_tbl_133 PROC PUBLIC
    mov r10d, 0
    mov r11d, 133
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_133 ENDP

stub_bridge_fwd_list_console_tbl_134 PROC PUBLIC
    mov r10d, 0
    mov r11d, 134
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_134 ENDP

stub_bridge_fwd_list_console_tbl_135 PROC PUBLIC
    mov r10d, 0
    mov r11d, 135
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_135 ENDP

stub_bridge_fwd_list_console_tbl_136 PROC PUBLIC
    mov r10d, 0
    mov r11d, 136
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_136 ENDP

stub_bridge_fwd_list_console_tbl_137 PROC PUBLIC
    mov r10d, 0
    mov r11d, 137
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_137 ENDP

stub_bridge_fwd_list_console_tbl_138 PROC PUBLIC
    mov r10d, 0
    mov r11d, 138
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_138 ENDP

stub_bridge_fwd_list_console_tbl_139 PROC PUBLIC
    mov r10d, 0
    mov r11d, 139
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_139 ENDP

stub_bridge_fwd_list_console_tbl_140 PROC PUBLIC
    mov r10d, 0
    mov r11d, 140
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_140 ENDP

stub_bridge_fwd_list_console_tbl_141 PROC PUBLIC
    mov r10d, 0
    mov r11d, 141
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_141 ENDP

stub_bridge_fwd_list_console_tbl_142 PROC PUBLIC
    mov r10d, 0
    mov r11d, 142
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_142 ENDP

stub_bridge_fwd_list_console_tbl_143 PROC PUBLIC
    mov r10d, 0
    mov r11d, 143
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_143 ENDP

stub_bridge_fwd_list_console_tbl_144 PROC PUBLIC
    mov r10d, 0
    mov r11d, 144
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_144 ENDP

stub_bridge_fwd_list_console_tbl_145 PROC PUBLIC
    mov r10d, 0
    mov r11d, 145
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_145 ENDP

stub_bridge_fwd_list_console_tbl_146 PROC PUBLIC
    mov r10d, 0
    mov r11d, 146
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_146 ENDP

stub_bridge_fwd_list_console_tbl_147 PROC PUBLIC
    mov r10d, 0
    mov r11d, 147
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_147 ENDP

stub_bridge_fwd_list_console_tbl_148 PROC PUBLIC
    mov r10d, 0
    mov r11d, 148
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_148 ENDP

stub_bridge_fwd_list_console_tbl_149 PROC PUBLIC
    mov r10d, 0
    mov r11d, 149
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_149 ENDP

stub_bridge_fwd_list_console_tbl_150 PROC PUBLIC
    mov r10d, 0
    mov r11d, 150
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_150 ENDP

stub_bridge_fwd_list_console_tbl_151 PROC PUBLIC
    mov r10d, 0
    mov r11d, 151
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_151 ENDP

stub_bridge_fwd_list_console_tbl_152 PROC PUBLIC
    mov r10d, 0
    mov r11d, 152
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_152 ENDP

stub_bridge_fwd_list_console_tbl_153 PROC PUBLIC
    mov r10d, 0
    mov r11d, 153
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_153 ENDP

stub_bridge_fwd_list_console_tbl_154 PROC PUBLIC
    mov r10d, 0
    mov r11d, 154
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_154 ENDP

stub_bridge_fwd_list_console_tbl_155 PROC PUBLIC
    mov r10d, 0
    mov r11d, 155
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_155 ENDP

stub_bridge_fwd_list_console_tbl_156 PROC PUBLIC
    mov r10d, 0
    mov r11d, 156
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_156 ENDP

stub_bridge_fwd_list_console_tbl_157 PROC PUBLIC
    mov r10d, 0
    mov r11d, 157
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_157 ENDP

stub_bridge_fwd_list_console_tbl_158 PROC PUBLIC
    mov r10d, 0
    mov r11d, 158
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_158 ENDP

stub_bridge_fwd_list_console_tbl_159 PROC PUBLIC
    mov r10d, 0
    mov r11d, 159
    jmp fwd_list_console
stub_bridge_fwd_list_console_tbl_159 ENDP

stub_bridge_fwd_queue_tbl_0 PROC PUBLIC
    mov r10d, 1
    mov r11d, 0
    jmp fwd_child
stub_bridge_fwd_queue_tbl_0 ENDP

stub_bridge_fwd_queue_tbl_1 PROC PUBLIC
    mov r10d, 1
    mov r11d, 1
    jmp fwd_child
stub_bridge_fwd_queue_tbl_1 ENDP

stub_bridge_fwd_queue_tbl_2 PROC PUBLIC
    mov r10d, 1
    mov r11d, 2
    jmp fwd_child
stub_bridge_fwd_queue_tbl_2 ENDP

stub_bridge_fwd_queue_tbl_3 PROC PUBLIC
    mov r10d, 1
    mov r11d, 3
    jmp fwd_child
stub_bridge_fwd_queue_tbl_3 ENDP

stub_bridge_fwd_queue_tbl_4 PROC PUBLIC
    mov r10d, 1
    mov r11d, 4
    jmp fwd_child
stub_bridge_fwd_queue_tbl_4 ENDP

stub_bridge_fwd_queue_tbl_5 PROC PUBLIC
    mov r10d, 1
    mov r11d, 5
    jmp fwd_child
stub_bridge_fwd_queue_tbl_5 ENDP

stub_bridge_fwd_queue_tbl_6 PROC PUBLIC
    mov r10d, 1
    mov r11d, 6
    jmp fwd_child
stub_bridge_fwd_queue_tbl_6 ENDP

stub_bridge_fwd_queue_tbl_7 PROC PUBLIC
    mov r10d, 1
    mov r11d, 7
    jmp fwd_child
stub_bridge_fwd_queue_tbl_7 ENDP

stub_bridge_fwd_queue_tbl_8 PROC PUBLIC
    mov r10d, 1
    mov r11d, 8
    jmp fwd_child
stub_bridge_fwd_queue_tbl_8 ENDP

stub_bridge_fwd_queue_tbl_9 PROC PUBLIC
    mov r10d, 1
    mov r11d, 9
    jmp fwd_child
stub_bridge_fwd_queue_tbl_9 ENDP

stub_bridge_fwd_queue_tbl_10 PROC PUBLIC
    mov r10d, 1
    mov r11d, 10
    jmp fwd_child
stub_bridge_fwd_queue_tbl_10 ENDP

stub_bridge_fwd_queue_tbl_11 PROC PUBLIC
    mov r10d, 1
    mov r11d, 11
    jmp fwd_child
stub_bridge_fwd_queue_tbl_11 ENDP

stub_bridge_fwd_queue_tbl_12 PROC PUBLIC
    mov r10d, 1
    mov r11d, 12
    jmp fwd_child
stub_bridge_fwd_queue_tbl_12 ENDP

stub_bridge_fwd_queue_tbl_13 PROC PUBLIC
    mov r10d, 1
    mov r11d, 13
    jmp fwd_child
stub_bridge_fwd_queue_tbl_13 ENDP

stub_bridge_fwd_queue_tbl_14 PROC PUBLIC
    mov r10d, 1
    mov r11d, 14
    jmp fwd_child
stub_bridge_fwd_queue_tbl_14 ENDP

stub_bridge_fwd_queue_tbl_15 PROC PUBLIC
    mov r10d, 1
    mov r11d, 15
    jmp fwd_child
stub_bridge_fwd_queue_tbl_15 ENDP

stub_bridge_fwd_queue_tbl_16 PROC PUBLIC
    mov r10d, 1
    mov r11d, 16
    jmp fwd_child
stub_bridge_fwd_queue_tbl_16 ENDP

stub_bridge_fwd_queue_tbl_17 PROC PUBLIC
    mov r10d, 1
    mov r11d, 17
    jmp fwd_child
stub_bridge_fwd_queue_tbl_17 ENDP

stub_bridge_fwd_queue_tbl_18 PROC PUBLIC
    mov r10d, 1
    mov r11d, 18
    jmp fwd_child
stub_bridge_fwd_queue_tbl_18 ENDP

stub_bridge_fwd_queue_tbl_19 PROC PUBLIC
    mov r10d, 1
    mov r11d, 19
    jmp fwd_child
stub_bridge_fwd_queue_tbl_19 ENDP

stub_bridge_fwd_queue_tbl_20 PROC PUBLIC
    mov r10d, 1
    mov r11d, 20
    jmp fwd_child
stub_bridge_fwd_queue_tbl_20 ENDP

stub_bridge_fwd_queue_tbl_21 PROC PUBLIC
    mov r10d, 1
    mov r11d, 21
    jmp fwd_child
stub_bridge_fwd_queue_tbl_21 ENDP

stub_bridge_fwd_queue_tbl_22 PROC PUBLIC
    mov r10d, 1
    mov r11d, 22
    jmp fwd_child
stub_bridge_fwd_queue_tbl_22 ENDP

stub_bridge_fwd_queue_tbl_23 PROC PUBLIC
    mov r10d, 1
    mov r11d, 23
    jmp fwd_child
stub_bridge_fwd_queue_tbl_23 ENDP

stub_bridge_fwd_queue_tbl_24 PROC PUBLIC
    mov r10d, 1
    mov r11d, 24
    jmp fwd_child
stub_bridge_fwd_queue_tbl_24 ENDP

stub_bridge_fwd_queue_tbl_25 PROC PUBLIC
    mov r10d, 1
    mov r11d, 25
    jmp fwd_child
stub_bridge_fwd_queue_tbl_25 ENDP

stub_bridge_fwd_queue_tbl_26 PROC PUBLIC
    mov r10d, 1
    mov r11d, 26
    jmp fwd_child
stub_bridge_fwd_queue_tbl_26 ENDP

stub_bridge_fwd_queue_tbl_27 PROC PUBLIC
    mov r10d, 1
    mov r11d, 27
    jmp fwd_child
stub_bridge_fwd_queue_tbl_27 ENDP

stub_bridge_fwd_queue_tbl_28 PROC PUBLIC
    mov r10d, 1
    mov r11d, 28
    jmp fwd_child
stub_bridge_fwd_queue_tbl_28 ENDP

stub_bridge_fwd_queue_tbl_29 PROC PUBLIC
    mov r10d, 1
    mov r11d, 29
    jmp fwd_child
stub_bridge_fwd_queue_tbl_29 ENDP

stub_bridge_fwd_queue_tbl_30 PROC PUBLIC
    mov r10d, 1
    mov r11d, 30
    jmp fwd_child
stub_bridge_fwd_queue_tbl_30 ENDP

stub_bridge_fwd_queue_tbl_31 PROC PUBLIC
    mov r10d, 1
    mov r11d, 31
    jmp fwd_child
stub_bridge_fwd_queue_tbl_31 ENDP

stub_bridge_fwd_queue_tbl_32 PROC PUBLIC
    mov r10d, 1
    mov r11d, 32
    jmp fwd_child
stub_bridge_fwd_queue_tbl_32 ENDP

stub_bridge_fwd_queue_tbl_33 PROC PUBLIC
    mov r10d, 1
    mov r11d, 33
    jmp fwd_child
stub_bridge_fwd_queue_tbl_33 ENDP

stub_bridge_fwd_queue_tbl_34 PROC PUBLIC
    mov r10d, 1
    mov r11d, 34
    jmp fwd_child
stub_bridge_fwd_queue_tbl_34 ENDP

stub_bridge_fwd_queue_tbl_35 PROC PUBLIC
    mov r10d, 1
    mov r11d, 35
    jmp fwd_child
stub_bridge_fwd_queue_tbl_35 ENDP

stub_bridge_fwd_queue_tbl_36 PROC PUBLIC
    mov r10d, 1
    mov r11d, 36
    jmp fwd_child
stub_bridge_fwd_queue_tbl_36 ENDP

stub_bridge_fwd_queue_tbl_37 PROC PUBLIC
    mov r10d, 1
    mov r11d, 37
    jmp fwd_child
stub_bridge_fwd_queue_tbl_37 ENDP

stub_bridge_fwd_queue_tbl_38 PROC PUBLIC
    mov r10d, 1
    mov r11d, 38
    jmp fwd_child
stub_bridge_fwd_queue_tbl_38 ENDP

stub_bridge_fwd_queue_tbl_39 PROC PUBLIC
    mov r10d, 1
    mov r11d, 39
    jmp fwd_child
stub_bridge_fwd_queue_tbl_39 ENDP

stub_bridge_fwd_queue_tbl_40 PROC PUBLIC
    mov r10d, 1
    mov r11d, 40
    jmp fwd_child
stub_bridge_fwd_queue_tbl_40 ENDP

stub_bridge_fwd_queue_tbl_41 PROC PUBLIC
    mov r10d, 1
    mov r11d, 41
    jmp fwd_child
stub_bridge_fwd_queue_tbl_41 ENDP

stub_bridge_fwd_queue_tbl_42 PROC PUBLIC
    mov r10d, 1
    mov r11d, 42
    jmp fwd_child
stub_bridge_fwd_queue_tbl_42 ENDP

stub_bridge_fwd_queue_tbl_43 PROC PUBLIC
    mov r10d, 1
    mov r11d, 43
    jmp fwd_child
stub_bridge_fwd_queue_tbl_43 ENDP

stub_bridge_fwd_queue_tbl_44 PROC PUBLIC
    mov r10d, 1
    mov r11d, 44
    jmp fwd_child
stub_bridge_fwd_queue_tbl_44 ENDP

stub_bridge_fwd_queue_tbl_45 PROC PUBLIC
    mov r10d, 1
    mov r11d, 45
    jmp fwd_child
stub_bridge_fwd_queue_tbl_45 ENDP

stub_bridge_fwd_queue_tbl_46 PROC PUBLIC
    mov r10d, 1
    mov r11d, 46
    jmp fwd_child
stub_bridge_fwd_queue_tbl_46 ENDP

stub_bridge_fwd_queue_tbl_47 PROC PUBLIC
    mov r10d, 1
    mov r11d, 47
    jmp fwd_child
stub_bridge_fwd_queue_tbl_47 ENDP

stub_bridge_fwd_queue_tbl_48 PROC PUBLIC
    mov r10d, 1
    mov r11d, 48
    jmp fwd_child
stub_bridge_fwd_queue_tbl_48 ENDP

stub_bridge_fwd_queue_tbl_49 PROC PUBLIC
    mov r10d, 1
    mov r11d, 49
    jmp fwd_child
stub_bridge_fwd_queue_tbl_49 ENDP

stub_bridge_fwd_queue_tbl_50 PROC PUBLIC
    mov r10d, 1
    mov r11d, 50
    jmp fwd_child
stub_bridge_fwd_queue_tbl_50 ENDP

stub_bridge_fwd_queue_tbl_51 PROC PUBLIC
    mov r10d, 1
    mov r11d, 51
    jmp fwd_child
stub_bridge_fwd_queue_tbl_51 ENDP

stub_bridge_fwd_queue_tbl_52 PROC PUBLIC
    mov r10d, 1
    mov r11d, 52
    jmp fwd_child
stub_bridge_fwd_queue_tbl_52 ENDP

stub_bridge_fwd_queue_tbl_53 PROC PUBLIC
    mov r10d, 1
    mov r11d, 53
    jmp fwd_child
stub_bridge_fwd_queue_tbl_53 ENDP

stub_bridge_fwd_queue_tbl_54 PROC PUBLIC
    mov r10d, 1
    mov r11d, 54
    jmp fwd_child
stub_bridge_fwd_queue_tbl_54 ENDP

stub_bridge_fwd_queue_tbl_55 PROC PUBLIC
    mov r10d, 1
    mov r11d, 55
    jmp fwd_child
stub_bridge_fwd_queue_tbl_55 ENDP

stub_bridge_fwd_queue_tbl_56 PROC PUBLIC
    mov r10d, 1
    mov r11d, 56
    jmp fwd_child
stub_bridge_fwd_queue_tbl_56 ENDP

stub_bridge_fwd_queue_tbl_57 PROC PUBLIC
    mov r10d, 1
    mov r11d, 57
    jmp fwd_child
stub_bridge_fwd_queue_tbl_57 ENDP

stub_bridge_fwd_queue_tbl_58 PROC PUBLIC
    mov r10d, 1
    mov r11d, 58
    jmp fwd_child
stub_bridge_fwd_queue_tbl_58 ENDP

stub_bridge_fwd_queue_tbl_59 PROC PUBLIC
    mov r10d, 1
    mov r11d, 59
    jmp fwd_child
stub_bridge_fwd_queue_tbl_59 ENDP

stub_bridge_fwd_queue_tbl_60 PROC PUBLIC
    mov r10d, 1
    mov r11d, 60
    jmp fwd_child
stub_bridge_fwd_queue_tbl_60 ENDP

stub_bridge_fwd_queue_tbl_61 PROC PUBLIC
    mov r10d, 1
    mov r11d, 61
    jmp fwd_child
stub_bridge_fwd_queue_tbl_61 ENDP

stub_bridge_fwd_queue_tbl_62 PROC PUBLIC
    mov r10d, 1
    mov r11d, 62
    jmp fwd_child
stub_bridge_fwd_queue_tbl_62 ENDP

stub_bridge_fwd_queue_tbl_63 PROC PUBLIC
    mov r10d, 1
    mov r11d, 63
    jmp fwd_child
stub_bridge_fwd_queue_tbl_63 ENDP

stub_bridge_fwd_queue_tbl_64 PROC PUBLIC
    mov r10d, 1
    mov r11d, 64
    jmp fwd_child
stub_bridge_fwd_queue_tbl_64 ENDP

stub_bridge_fwd_queue_tbl_65 PROC PUBLIC
    mov r10d, 1
    mov r11d, 65
    jmp fwd_child
stub_bridge_fwd_queue_tbl_65 ENDP

stub_bridge_fwd_queue_tbl_66 PROC PUBLIC
    mov r10d, 1
    mov r11d, 66
    jmp fwd_child
stub_bridge_fwd_queue_tbl_66 ENDP

stub_bridge_fwd_queue_tbl_67 PROC PUBLIC
    mov r10d, 1
    mov r11d, 67
    jmp fwd_child
stub_bridge_fwd_queue_tbl_67 ENDP

stub_bridge_fwd_queue_tbl_68 PROC PUBLIC
    mov r10d, 1
    mov r11d, 68
    jmp fwd_child
stub_bridge_fwd_queue_tbl_68 ENDP

stub_bridge_fwd_queue_tbl_69 PROC PUBLIC
    mov r10d, 1
    mov r11d, 69
    jmp fwd_child
stub_bridge_fwd_queue_tbl_69 ENDP

stub_bridge_fwd_queue_tbl_70 PROC PUBLIC
    mov r10d, 1
    mov r11d, 70
    jmp fwd_child
stub_bridge_fwd_queue_tbl_70 ENDP

stub_bridge_fwd_queue_tbl_71 PROC PUBLIC
    mov r10d, 1
    mov r11d, 71
    jmp fwd_child
stub_bridge_fwd_queue_tbl_71 ENDP

stub_bridge_fwd_queue_tbl_72 PROC PUBLIC
    mov r10d, 1
    mov r11d, 72
    jmp fwd_child
stub_bridge_fwd_queue_tbl_72 ENDP

stub_bridge_fwd_queue_tbl_73 PROC PUBLIC
    mov r10d, 1
    mov r11d, 73
    jmp fwd_child
stub_bridge_fwd_queue_tbl_73 ENDP

stub_bridge_fwd_queue_tbl_74 PROC PUBLIC
    mov r10d, 1
    mov r11d, 74
    jmp fwd_child
stub_bridge_fwd_queue_tbl_74 ENDP

stub_bridge_fwd_queue_tbl_75 PROC PUBLIC
    mov r10d, 1
    mov r11d, 75
    jmp fwd_child
stub_bridge_fwd_queue_tbl_75 ENDP

stub_bridge_fwd_queue_tbl_76 PROC PUBLIC
    mov r10d, 1
    mov r11d, 76
    jmp fwd_child
stub_bridge_fwd_queue_tbl_76 ENDP

stub_bridge_fwd_queue_tbl_77 PROC PUBLIC
    mov r10d, 1
    mov r11d, 77
    jmp fwd_child
stub_bridge_fwd_queue_tbl_77 ENDP

stub_bridge_fwd_queue_tbl_78 PROC PUBLIC
    mov r10d, 1
    mov r11d, 78
    jmp fwd_child
stub_bridge_fwd_queue_tbl_78 ENDP

stub_bridge_fwd_queue_tbl_79 PROC PUBLIC
    mov r10d, 1
    mov r11d, 79
    jmp fwd_child
stub_bridge_fwd_queue_tbl_79 ENDP

stub_bridge_fwd_queue_tbl_80 PROC PUBLIC
    mov r10d, 1
    mov r11d, 80
    jmp fwd_child
stub_bridge_fwd_queue_tbl_80 ENDP

stub_bridge_fwd_queue_tbl_81 PROC PUBLIC
    mov r10d, 1
    mov r11d, 81
    jmp fwd_child
stub_bridge_fwd_queue_tbl_81 ENDP

stub_bridge_fwd_queue_tbl_82 PROC PUBLIC
    mov r10d, 1
    mov r11d, 82
    jmp fwd_child
stub_bridge_fwd_queue_tbl_82 ENDP

stub_bridge_fwd_queue_tbl_83 PROC PUBLIC
    mov r10d, 1
    mov r11d, 83
    jmp fwd_child
stub_bridge_fwd_queue_tbl_83 ENDP

stub_bridge_fwd_queue_tbl_84 PROC PUBLIC
    mov r10d, 1
    mov r11d, 84
    jmp fwd_child
stub_bridge_fwd_queue_tbl_84 ENDP

stub_bridge_fwd_queue_tbl_85 PROC PUBLIC
    mov r10d, 1
    mov r11d, 85
    jmp fwd_child
stub_bridge_fwd_queue_tbl_85 ENDP

stub_bridge_fwd_queue_tbl_86 PROC PUBLIC
    mov r10d, 1
    mov r11d, 86
    jmp fwd_child
stub_bridge_fwd_queue_tbl_86 ENDP

stub_bridge_fwd_queue_tbl_87 PROC PUBLIC
    mov r10d, 1
    mov r11d, 87
    jmp fwd_child
stub_bridge_fwd_queue_tbl_87 ENDP

stub_bridge_fwd_queue_tbl_88 PROC PUBLIC
    mov r10d, 1
    mov r11d, 88
    jmp fwd_child
stub_bridge_fwd_queue_tbl_88 ENDP

stub_bridge_fwd_queue_tbl_89 PROC PUBLIC
    mov r10d, 1
    mov r11d, 89
    jmp fwd_child
stub_bridge_fwd_queue_tbl_89 ENDP

stub_bridge_fwd_queue_tbl_90 PROC PUBLIC
    mov r10d, 1
    mov r11d, 90
    jmp fwd_child
stub_bridge_fwd_queue_tbl_90 ENDP

stub_bridge_fwd_queue_tbl_91 PROC PUBLIC
    mov r10d, 1
    mov r11d, 91
    jmp fwd_child
stub_bridge_fwd_queue_tbl_91 ENDP

stub_bridge_fwd_queue_tbl_92 PROC PUBLIC
    mov r10d, 1
    mov r11d, 92
    jmp fwd_child
stub_bridge_fwd_queue_tbl_92 ENDP

stub_bridge_fwd_queue_tbl_93 PROC PUBLIC
    mov r10d, 1
    mov r11d, 93
    jmp fwd_child
stub_bridge_fwd_queue_tbl_93 ENDP

stub_bridge_fwd_queue_tbl_94 PROC PUBLIC
    mov r10d, 1
    mov r11d, 94
    jmp fwd_child
stub_bridge_fwd_queue_tbl_94 ENDP

stub_bridge_fwd_queue_tbl_95 PROC PUBLIC
    mov r10d, 1
    mov r11d, 95
    jmp fwd_child
stub_bridge_fwd_queue_tbl_95 ENDP

stub_bridge_fwd_queue_tbl_96 PROC PUBLIC
    mov r10d, 1
    mov r11d, 96
    jmp fwd_child
stub_bridge_fwd_queue_tbl_96 ENDP

stub_bridge_fwd_queue_tbl_97 PROC PUBLIC
    mov r10d, 1
    mov r11d, 97
    jmp fwd_child
stub_bridge_fwd_queue_tbl_97 ENDP

stub_bridge_fwd_queue_tbl_98 PROC PUBLIC
    mov r10d, 1
    mov r11d, 98
    jmp fwd_child
stub_bridge_fwd_queue_tbl_98 ENDP

stub_bridge_fwd_queue_tbl_99 PROC PUBLIC
    mov r10d, 1
    mov r11d, 99
    jmp fwd_child
stub_bridge_fwd_queue_tbl_99 ENDP

stub_bridge_fwd_queue_tbl_100 PROC PUBLIC
    mov r10d, 1
    mov r11d, 100
    jmp fwd_child
stub_bridge_fwd_queue_tbl_100 ENDP

stub_bridge_fwd_queue_tbl_101 PROC PUBLIC
    mov r10d, 1
    mov r11d, 101
    jmp fwd_child
stub_bridge_fwd_queue_tbl_101 ENDP

stub_bridge_fwd_queue_tbl_102 PROC PUBLIC
    mov r10d, 1
    mov r11d, 102
    jmp fwd_child
stub_bridge_fwd_queue_tbl_102 ENDP

stub_bridge_fwd_queue_tbl_103 PROC PUBLIC
    mov r10d, 1
    mov r11d, 103
    jmp fwd_child
stub_bridge_fwd_queue_tbl_103 ENDP

stub_bridge_fwd_queue_tbl_104 PROC PUBLIC
    mov r10d, 1
    mov r11d, 104
    jmp fwd_child
stub_bridge_fwd_queue_tbl_104 ENDP

stub_bridge_fwd_queue_tbl_105 PROC PUBLIC
    mov r10d, 1
    mov r11d, 105
    jmp fwd_child
stub_bridge_fwd_queue_tbl_105 ENDP

stub_bridge_fwd_queue_tbl_106 PROC PUBLIC
    mov r10d, 1
    mov r11d, 106
    jmp fwd_child
stub_bridge_fwd_queue_tbl_106 ENDP

stub_bridge_fwd_queue_tbl_107 PROC PUBLIC
    mov r10d, 1
    mov r11d, 107
    jmp fwd_child
stub_bridge_fwd_queue_tbl_107 ENDP

stub_bridge_fwd_queue_tbl_108 PROC PUBLIC
    mov r10d, 1
    mov r11d, 108
    jmp fwd_child
stub_bridge_fwd_queue_tbl_108 ENDP

stub_bridge_fwd_queue_tbl_109 PROC PUBLIC
    mov r10d, 1
    mov r11d, 109
    jmp fwd_child
stub_bridge_fwd_queue_tbl_109 ENDP

stub_bridge_fwd_queue_tbl_110 PROC PUBLIC
    mov r10d, 1
    mov r11d, 110
    jmp fwd_child
stub_bridge_fwd_queue_tbl_110 ENDP

stub_bridge_fwd_queue_tbl_111 PROC PUBLIC
    mov r10d, 1
    mov r11d, 111
    jmp fwd_child
stub_bridge_fwd_queue_tbl_111 ENDP

stub_bridge_fwd_queue_tbl_112 PROC PUBLIC
    mov r10d, 1
    mov r11d, 112
    jmp fwd_child
stub_bridge_fwd_queue_tbl_112 ENDP

stub_bridge_fwd_queue_tbl_113 PROC PUBLIC
    mov r10d, 1
    mov r11d, 113
    jmp fwd_child
stub_bridge_fwd_queue_tbl_113 ENDP

stub_bridge_fwd_queue_tbl_114 PROC PUBLIC
    mov r10d, 1
    mov r11d, 114
    jmp fwd_child
stub_bridge_fwd_queue_tbl_114 ENDP

stub_bridge_fwd_queue_tbl_115 PROC PUBLIC
    mov r10d, 1
    mov r11d, 115
    jmp fwd_child
stub_bridge_fwd_queue_tbl_115 ENDP

stub_bridge_fwd_queue_tbl_116 PROC PUBLIC
    mov r10d, 1
    mov r11d, 116
    jmp fwd_child
stub_bridge_fwd_queue_tbl_116 ENDP

stub_bridge_fwd_queue_tbl_117 PROC PUBLIC
    mov r10d, 1
    mov r11d, 117
    jmp fwd_child
stub_bridge_fwd_queue_tbl_117 ENDP

stub_bridge_fwd_queue_tbl_118 PROC PUBLIC
    mov r10d, 1
    mov r11d, 118
    jmp fwd_child
stub_bridge_fwd_queue_tbl_118 ENDP

stub_bridge_fwd_queue_tbl_119 PROC PUBLIC
    mov r10d, 1
    mov r11d, 119
    jmp fwd_child
stub_bridge_fwd_queue_tbl_119 ENDP

stub_bridge_fwd_queue_tbl_120 PROC PUBLIC
    mov r10d, 1
    mov r11d, 120
    jmp fwd_child
stub_bridge_fwd_queue_tbl_120 ENDP

stub_bridge_fwd_queue_tbl_121 PROC PUBLIC
    mov r10d, 1
    mov r11d, 121
    jmp fwd_child
stub_bridge_fwd_queue_tbl_121 ENDP

stub_bridge_fwd_queue_tbl_122 PROC PUBLIC
    mov r10d, 1
    mov r11d, 122
    jmp fwd_child
stub_bridge_fwd_queue_tbl_122 ENDP

stub_bridge_fwd_queue_tbl_123 PROC PUBLIC
    mov r10d, 1
    mov r11d, 123
    jmp fwd_child
stub_bridge_fwd_queue_tbl_123 ENDP

stub_bridge_fwd_queue_tbl_124 PROC PUBLIC
    mov r10d, 1
    mov r11d, 124
    jmp fwd_child
stub_bridge_fwd_queue_tbl_124 ENDP

stub_bridge_fwd_queue_tbl_125 PROC PUBLIC
    mov r10d, 1
    mov r11d, 125
    jmp fwd_child
stub_bridge_fwd_queue_tbl_125 ENDP

stub_bridge_fwd_queue_tbl_126 PROC PUBLIC
    mov r10d, 1
    mov r11d, 126
    jmp fwd_child
stub_bridge_fwd_queue_tbl_126 ENDP

stub_bridge_fwd_queue_tbl_127 PROC PUBLIC
    mov r10d, 1
    mov r11d, 127
    jmp fwd_child
stub_bridge_fwd_queue_tbl_127 ENDP

stub_bridge_fwd_queue_tbl_128 PROC PUBLIC
    mov r10d, 1
    mov r11d, 128
    jmp fwd_child
stub_bridge_fwd_queue_tbl_128 ENDP

stub_bridge_fwd_queue_tbl_129 PROC PUBLIC
    mov r10d, 1
    mov r11d, 129
    jmp fwd_child
stub_bridge_fwd_queue_tbl_129 ENDP

stub_bridge_fwd_queue_tbl_130 PROC PUBLIC
    mov r10d, 1
    mov r11d, 130
    jmp fwd_child
stub_bridge_fwd_queue_tbl_130 ENDP

stub_bridge_fwd_queue_tbl_131 PROC PUBLIC
    mov r10d, 1
    mov r11d, 131
    jmp fwd_child
stub_bridge_fwd_queue_tbl_131 ENDP

stub_bridge_fwd_queue_tbl_132 PROC PUBLIC
    mov r10d, 1
    mov r11d, 132
    jmp fwd_child
stub_bridge_fwd_queue_tbl_132 ENDP

stub_bridge_fwd_queue_tbl_133 PROC PUBLIC
    mov r10d, 1
    mov r11d, 133
    jmp fwd_child
stub_bridge_fwd_queue_tbl_133 ENDP

stub_bridge_fwd_queue_tbl_134 PROC PUBLIC
    mov r10d, 1
    mov r11d, 134
    jmp fwd_child
stub_bridge_fwd_queue_tbl_134 ENDP

stub_bridge_fwd_queue_tbl_135 PROC PUBLIC
    mov r10d, 1
    mov r11d, 135
    jmp fwd_child
stub_bridge_fwd_queue_tbl_135 ENDP

stub_bridge_fwd_queue_tbl_136 PROC PUBLIC
    mov r10d, 1
    mov r11d, 136
    jmp fwd_child
stub_bridge_fwd_queue_tbl_136 ENDP

stub_bridge_fwd_queue_tbl_137 PROC PUBLIC
    mov r10d, 1
    mov r11d, 137
    jmp fwd_child
stub_bridge_fwd_queue_tbl_137 ENDP

stub_bridge_fwd_queue_tbl_138 PROC PUBLIC
    mov r10d, 1
    mov r11d, 138
    jmp fwd_child
stub_bridge_fwd_queue_tbl_138 ENDP

stub_bridge_fwd_queue_tbl_139 PROC PUBLIC
    mov r10d, 1
    mov r11d, 139
    jmp fwd_child
stub_bridge_fwd_queue_tbl_139 ENDP

stub_bridge_fwd_queue_tbl_140 PROC PUBLIC
    mov r10d, 1
    mov r11d, 140
    jmp fwd_child
stub_bridge_fwd_queue_tbl_140 ENDP

stub_bridge_fwd_queue_tbl_141 PROC PUBLIC
    mov r10d, 1
    mov r11d, 141
    jmp fwd_child
stub_bridge_fwd_queue_tbl_141 ENDP

stub_bridge_fwd_queue_tbl_142 PROC PUBLIC
    mov r10d, 1
    mov r11d, 142
    jmp fwd_child
stub_bridge_fwd_queue_tbl_142 ENDP

stub_bridge_fwd_queue_tbl_143 PROC PUBLIC
    mov r10d, 1
    mov r11d, 143
    jmp fwd_child
stub_bridge_fwd_queue_tbl_143 ENDP

stub_bridge_fwd_queue_tbl_144 PROC PUBLIC
    mov r10d, 1
    mov r11d, 144
    jmp fwd_child
stub_bridge_fwd_queue_tbl_144 ENDP

stub_bridge_fwd_queue_tbl_145 PROC PUBLIC
    mov r10d, 1
    mov r11d, 145
    jmp fwd_child
stub_bridge_fwd_queue_tbl_145 ENDP

stub_bridge_fwd_queue_tbl_146 PROC PUBLIC
    mov r10d, 1
    mov r11d, 146
    jmp fwd_child
stub_bridge_fwd_queue_tbl_146 ENDP

stub_bridge_fwd_queue_tbl_147 PROC PUBLIC
    mov r10d, 1
    mov r11d, 147
    jmp fwd_child
stub_bridge_fwd_queue_tbl_147 ENDP

stub_bridge_fwd_queue_tbl_148 PROC PUBLIC
    mov r10d, 1
    mov r11d, 148
    jmp fwd_child
stub_bridge_fwd_queue_tbl_148 ENDP

stub_bridge_fwd_queue_tbl_149 PROC PUBLIC
    mov r10d, 1
    mov r11d, 149
    jmp fwd_child
stub_bridge_fwd_queue_tbl_149 ENDP

stub_bridge_fwd_queue_tbl_150 PROC PUBLIC
    mov r10d, 1
    mov r11d, 150
    jmp fwd_child
stub_bridge_fwd_queue_tbl_150 ENDP

stub_bridge_fwd_queue_tbl_151 PROC PUBLIC
    mov r10d, 1
    mov r11d, 151
    jmp fwd_child
stub_bridge_fwd_queue_tbl_151 ENDP

stub_bridge_fwd_queue_tbl_152 PROC PUBLIC
    mov r10d, 1
    mov r11d, 152
    jmp fwd_child
stub_bridge_fwd_queue_tbl_152 ENDP

stub_bridge_fwd_queue_tbl_153 PROC PUBLIC
    mov r10d, 1
    mov r11d, 153
    jmp fwd_child
stub_bridge_fwd_queue_tbl_153 ENDP

stub_bridge_fwd_queue_tbl_154 PROC PUBLIC
    mov r10d, 1
    mov r11d, 154
    jmp fwd_child
stub_bridge_fwd_queue_tbl_154 ENDP

stub_bridge_fwd_queue_tbl_155 PROC PUBLIC
    mov r10d, 1
    mov r11d, 155
    jmp fwd_child
stub_bridge_fwd_queue_tbl_155 ENDP

stub_bridge_fwd_queue_tbl_156 PROC PUBLIC
    mov r10d, 1
    mov r11d, 156
    jmp fwd_child
stub_bridge_fwd_queue_tbl_156 ENDP

stub_bridge_fwd_queue_tbl_157 PROC PUBLIC
    mov r10d, 1
    mov r11d, 157
    jmp fwd_child
stub_bridge_fwd_queue_tbl_157 ENDP

stub_bridge_fwd_queue_tbl_158 PROC PUBLIC
    mov r10d, 1
    mov r11d, 158
    jmp fwd_child
stub_bridge_fwd_queue_tbl_158 ENDP

stub_bridge_fwd_queue_tbl_159 PROC PUBLIC
    mov r10d, 1
    mov r11d, 159
    jmp fwd_child
stub_bridge_fwd_queue_tbl_159 ENDP

stub_bridge_fwd_fence_tbl_0 PROC PUBLIC
    mov r10d, 2
    mov r11d, 0
    jmp fwd_child
stub_bridge_fwd_fence_tbl_0 ENDP

stub_bridge_fwd_fence_tbl_1 PROC PUBLIC
    mov r10d, 2
    mov r11d, 1
    jmp fwd_child
stub_bridge_fwd_fence_tbl_1 ENDP

stub_bridge_fwd_fence_tbl_2 PROC PUBLIC
    mov r10d, 2
    mov r11d, 2
    jmp fwd_child
stub_bridge_fwd_fence_tbl_2 ENDP

stub_bridge_fwd_fence_tbl_3 PROC PUBLIC
    mov r10d, 2
    mov r11d, 3
    jmp fwd_child
stub_bridge_fwd_fence_tbl_3 ENDP

stub_bridge_fwd_fence_tbl_4 PROC PUBLIC
    mov r10d, 2
    mov r11d, 4
    jmp fwd_child
stub_bridge_fwd_fence_tbl_4 ENDP

stub_bridge_fwd_fence_tbl_5 PROC PUBLIC
    mov r10d, 2
    mov r11d, 5
    jmp fwd_child
stub_bridge_fwd_fence_tbl_5 ENDP

stub_bridge_fwd_fence_tbl_6 PROC PUBLIC
    mov r10d, 2
    mov r11d, 6
    jmp fwd_child
stub_bridge_fwd_fence_tbl_6 ENDP

stub_bridge_fwd_fence_tbl_7 PROC PUBLIC
    mov r10d, 2
    mov r11d, 7
    jmp fwd_child
stub_bridge_fwd_fence_tbl_7 ENDP

stub_bridge_fwd_fence_tbl_8 PROC PUBLIC
    mov r10d, 2
    mov r11d, 8
    jmp fwd_child
stub_bridge_fwd_fence_tbl_8 ENDP

stub_bridge_fwd_fence_tbl_9 PROC PUBLIC
    mov r10d, 2
    mov r11d, 9
    jmp fwd_child
stub_bridge_fwd_fence_tbl_9 ENDP

stub_bridge_fwd_fence_tbl_10 PROC PUBLIC
    mov r10d, 2
    mov r11d, 10
    jmp fwd_child
stub_bridge_fwd_fence_tbl_10 ENDP

stub_bridge_fwd_fence_tbl_11 PROC PUBLIC
    mov r10d, 2
    mov r11d, 11
    jmp fwd_child
stub_bridge_fwd_fence_tbl_11 ENDP

stub_bridge_fwd_fence_tbl_12 PROC PUBLIC
    mov r10d, 2
    mov r11d, 12
    jmp fwd_child
stub_bridge_fwd_fence_tbl_12 ENDP

stub_bridge_fwd_fence_tbl_13 PROC PUBLIC
    mov r10d, 2
    mov r11d, 13
    jmp fwd_child
stub_bridge_fwd_fence_tbl_13 ENDP

stub_bridge_fwd_fence_tbl_14 PROC PUBLIC
    mov r10d, 2
    mov r11d, 14
    jmp fwd_child
stub_bridge_fwd_fence_tbl_14 ENDP

stub_bridge_fwd_fence_tbl_15 PROC PUBLIC
    mov r10d, 2
    mov r11d, 15
    jmp fwd_child
stub_bridge_fwd_fence_tbl_15 ENDP

stub_bridge_fwd_fence_tbl_16 PROC PUBLIC
    mov r10d, 2
    mov r11d, 16
    jmp fwd_child
stub_bridge_fwd_fence_tbl_16 ENDP

stub_bridge_fwd_fence_tbl_17 PROC PUBLIC
    mov r10d, 2
    mov r11d, 17
    jmp fwd_child
stub_bridge_fwd_fence_tbl_17 ENDP

stub_bridge_fwd_fence_tbl_18 PROC PUBLIC
    mov r10d, 2
    mov r11d, 18
    jmp fwd_child
stub_bridge_fwd_fence_tbl_18 ENDP

stub_bridge_fwd_fence_tbl_19 PROC PUBLIC
    mov r10d, 2
    mov r11d, 19
    jmp fwd_child
stub_bridge_fwd_fence_tbl_19 ENDP

stub_bridge_fwd_fence_tbl_20 PROC PUBLIC
    mov r10d, 2
    mov r11d, 20
    jmp fwd_child
stub_bridge_fwd_fence_tbl_20 ENDP

stub_bridge_fwd_fence_tbl_21 PROC PUBLIC
    mov r10d, 2
    mov r11d, 21
    jmp fwd_child
stub_bridge_fwd_fence_tbl_21 ENDP

stub_bridge_fwd_fence_tbl_22 PROC PUBLIC
    mov r10d, 2
    mov r11d, 22
    jmp fwd_child
stub_bridge_fwd_fence_tbl_22 ENDP

stub_bridge_fwd_fence_tbl_23 PROC PUBLIC
    mov r10d, 2
    mov r11d, 23
    jmp fwd_child
stub_bridge_fwd_fence_tbl_23 ENDP

stub_bridge_fwd_fence_tbl_24 PROC PUBLIC
    mov r10d, 2
    mov r11d, 24
    jmp fwd_child
stub_bridge_fwd_fence_tbl_24 ENDP

stub_bridge_fwd_fence_tbl_25 PROC PUBLIC
    mov r10d, 2
    mov r11d, 25
    jmp fwd_child
stub_bridge_fwd_fence_tbl_25 ENDP

stub_bridge_fwd_fence_tbl_26 PROC PUBLIC
    mov r10d, 2
    mov r11d, 26
    jmp fwd_child
stub_bridge_fwd_fence_tbl_26 ENDP

stub_bridge_fwd_fence_tbl_27 PROC PUBLIC
    mov r10d, 2
    mov r11d, 27
    jmp fwd_child
stub_bridge_fwd_fence_tbl_27 ENDP

stub_bridge_fwd_fence_tbl_28 PROC PUBLIC
    mov r10d, 2
    mov r11d, 28
    jmp fwd_child
stub_bridge_fwd_fence_tbl_28 ENDP

stub_bridge_fwd_fence_tbl_29 PROC PUBLIC
    mov r10d, 2
    mov r11d, 29
    jmp fwd_child
stub_bridge_fwd_fence_tbl_29 ENDP

stub_bridge_fwd_fence_tbl_30 PROC PUBLIC
    mov r10d, 2
    mov r11d, 30
    jmp fwd_child
stub_bridge_fwd_fence_tbl_30 ENDP

stub_bridge_fwd_fence_tbl_31 PROC PUBLIC
    mov r10d, 2
    mov r11d, 31
    jmp fwd_child
stub_bridge_fwd_fence_tbl_31 ENDP

stub_bridge_fwd_fence_tbl_32 PROC PUBLIC
    mov r10d, 2
    mov r11d, 32
    jmp fwd_child
stub_bridge_fwd_fence_tbl_32 ENDP

stub_bridge_fwd_fence_tbl_33 PROC PUBLIC
    mov r10d, 2
    mov r11d, 33
    jmp fwd_child
stub_bridge_fwd_fence_tbl_33 ENDP

stub_bridge_fwd_fence_tbl_34 PROC PUBLIC
    mov r10d, 2
    mov r11d, 34
    jmp fwd_child
stub_bridge_fwd_fence_tbl_34 ENDP

stub_bridge_fwd_fence_tbl_35 PROC PUBLIC
    mov r10d, 2
    mov r11d, 35
    jmp fwd_child
stub_bridge_fwd_fence_tbl_35 ENDP

stub_bridge_fwd_fence_tbl_36 PROC PUBLIC
    mov r10d, 2
    mov r11d, 36
    jmp fwd_child
stub_bridge_fwd_fence_tbl_36 ENDP

stub_bridge_fwd_fence_tbl_37 PROC PUBLIC
    mov r10d, 2
    mov r11d, 37
    jmp fwd_child
stub_bridge_fwd_fence_tbl_37 ENDP

stub_bridge_fwd_fence_tbl_38 PROC PUBLIC
    mov r10d, 2
    mov r11d, 38
    jmp fwd_child
stub_bridge_fwd_fence_tbl_38 ENDP

stub_bridge_fwd_fence_tbl_39 PROC PUBLIC
    mov r10d, 2
    mov r11d, 39
    jmp fwd_child
stub_bridge_fwd_fence_tbl_39 ENDP

stub_bridge_fwd_fence_tbl_40 PROC PUBLIC
    mov r10d, 2
    mov r11d, 40
    jmp fwd_child
stub_bridge_fwd_fence_tbl_40 ENDP

stub_bridge_fwd_fence_tbl_41 PROC PUBLIC
    mov r10d, 2
    mov r11d, 41
    jmp fwd_child
stub_bridge_fwd_fence_tbl_41 ENDP

stub_bridge_fwd_fence_tbl_42 PROC PUBLIC
    mov r10d, 2
    mov r11d, 42
    jmp fwd_child
stub_bridge_fwd_fence_tbl_42 ENDP

stub_bridge_fwd_fence_tbl_43 PROC PUBLIC
    mov r10d, 2
    mov r11d, 43
    jmp fwd_child
stub_bridge_fwd_fence_tbl_43 ENDP

stub_bridge_fwd_fence_tbl_44 PROC PUBLIC
    mov r10d, 2
    mov r11d, 44
    jmp fwd_child
stub_bridge_fwd_fence_tbl_44 ENDP

stub_bridge_fwd_fence_tbl_45 PROC PUBLIC
    mov r10d, 2
    mov r11d, 45
    jmp fwd_child
stub_bridge_fwd_fence_tbl_45 ENDP

stub_bridge_fwd_fence_tbl_46 PROC PUBLIC
    mov r10d, 2
    mov r11d, 46
    jmp fwd_child
stub_bridge_fwd_fence_tbl_46 ENDP

stub_bridge_fwd_fence_tbl_47 PROC PUBLIC
    mov r10d, 2
    mov r11d, 47
    jmp fwd_child
stub_bridge_fwd_fence_tbl_47 ENDP

stub_bridge_fwd_fence_tbl_48 PROC PUBLIC
    mov r10d, 2
    mov r11d, 48
    jmp fwd_child
stub_bridge_fwd_fence_tbl_48 ENDP

stub_bridge_fwd_fence_tbl_49 PROC PUBLIC
    mov r10d, 2
    mov r11d, 49
    jmp fwd_child
stub_bridge_fwd_fence_tbl_49 ENDP

stub_bridge_fwd_fence_tbl_50 PROC PUBLIC
    mov r10d, 2
    mov r11d, 50
    jmp fwd_child
stub_bridge_fwd_fence_tbl_50 ENDP

stub_bridge_fwd_fence_tbl_51 PROC PUBLIC
    mov r10d, 2
    mov r11d, 51
    jmp fwd_child
stub_bridge_fwd_fence_tbl_51 ENDP

stub_bridge_fwd_fence_tbl_52 PROC PUBLIC
    mov r10d, 2
    mov r11d, 52
    jmp fwd_child
stub_bridge_fwd_fence_tbl_52 ENDP

stub_bridge_fwd_fence_tbl_53 PROC PUBLIC
    mov r10d, 2
    mov r11d, 53
    jmp fwd_child
stub_bridge_fwd_fence_tbl_53 ENDP

stub_bridge_fwd_fence_tbl_54 PROC PUBLIC
    mov r10d, 2
    mov r11d, 54
    jmp fwd_child
stub_bridge_fwd_fence_tbl_54 ENDP

stub_bridge_fwd_fence_tbl_55 PROC PUBLIC
    mov r10d, 2
    mov r11d, 55
    jmp fwd_child
stub_bridge_fwd_fence_tbl_55 ENDP

stub_bridge_fwd_fence_tbl_56 PROC PUBLIC
    mov r10d, 2
    mov r11d, 56
    jmp fwd_child
stub_bridge_fwd_fence_tbl_56 ENDP

stub_bridge_fwd_fence_tbl_57 PROC PUBLIC
    mov r10d, 2
    mov r11d, 57
    jmp fwd_child
stub_bridge_fwd_fence_tbl_57 ENDP

stub_bridge_fwd_fence_tbl_58 PROC PUBLIC
    mov r10d, 2
    mov r11d, 58
    jmp fwd_child
stub_bridge_fwd_fence_tbl_58 ENDP

stub_bridge_fwd_fence_tbl_59 PROC PUBLIC
    mov r10d, 2
    mov r11d, 59
    jmp fwd_child
stub_bridge_fwd_fence_tbl_59 ENDP

stub_bridge_fwd_fence_tbl_60 PROC PUBLIC
    mov r10d, 2
    mov r11d, 60
    jmp fwd_child
stub_bridge_fwd_fence_tbl_60 ENDP

stub_bridge_fwd_fence_tbl_61 PROC PUBLIC
    mov r10d, 2
    mov r11d, 61
    jmp fwd_child
stub_bridge_fwd_fence_tbl_61 ENDP

stub_bridge_fwd_fence_tbl_62 PROC PUBLIC
    mov r10d, 2
    mov r11d, 62
    jmp fwd_child
stub_bridge_fwd_fence_tbl_62 ENDP

stub_bridge_fwd_fence_tbl_63 PROC PUBLIC
    mov r10d, 2
    mov r11d, 63
    jmp fwd_child
stub_bridge_fwd_fence_tbl_63 ENDP

stub_bridge_fwd_fence_tbl_64 PROC PUBLIC
    mov r10d, 2
    mov r11d, 64
    jmp fwd_child
stub_bridge_fwd_fence_tbl_64 ENDP

stub_bridge_fwd_fence_tbl_65 PROC PUBLIC
    mov r10d, 2
    mov r11d, 65
    jmp fwd_child
stub_bridge_fwd_fence_tbl_65 ENDP

stub_bridge_fwd_fence_tbl_66 PROC PUBLIC
    mov r10d, 2
    mov r11d, 66
    jmp fwd_child
stub_bridge_fwd_fence_tbl_66 ENDP

stub_bridge_fwd_fence_tbl_67 PROC PUBLIC
    mov r10d, 2
    mov r11d, 67
    jmp fwd_child
stub_bridge_fwd_fence_tbl_67 ENDP

stub_bridge_fwd_fence_tbl_68 PROC PUBLIC
    mov r10d, 2
    mov r11d, 68
    jmp fwd_child
stub_bridge_fwd_fence_tbl_68 ENDP

stub_bridge_fwd_fence_tbl_69 PROC PUBLIC
    mov r10d, 2
    mov r11d, 69
    jmp fwd_child
stub_bridge_fwd_fence_tbl_69 ENDP

stub_bridge_fwd_fence_tbl_70 PROC PUBLIC
    mov r10d, 2
    mov r11d, 70
    jmp fwd_child
stub_bridge_fwd_fence_tbl_70 ENDP

stub_bridge_fwd_fence_tbl_71 PROC PUBLIC
    mov r10d, 2
    mov r11d, 71
    jmp fwd_child
stub_bridge_fwd_fence_tbl_71 ENDP

stub_bridge_fwd_fence_tbl_72 PROC PUBLIC
    mov r10d, 2
    mov r11d, 72
    jmp fwd_child
stub_bridge_fwd_fence_tbl_72 ENDP

stub_bridge_fwd_fence_tbl_73 PROC PUBLIC
    mov r10d, 2
    mov r11d, 73
    jmp fwd_child
stub_bridge_fwd_fence_tbl_73 ENDP

stub_bridge_fwd_fence_tbl_74 PROC PUBLIC
    mov r10d, 2
    mov r11d, 74
    jmp fwd_child
stub_bridge_fwd_fence_tbl_74 ENDP

stub_bridge_fwd_fence_tbl_75 PROC PUBLIC
    mov r10d, 2
    mov r11d, 75
    jmp fwd_child
stub_bridge_fwd_fence_tbl_75 ENDP

stub_bridge_fwd_fence_tbl_76 PROC PUBLIC
    mov r10d, 2
    mov r11d, 76
    jmp fwd_child
stub_bridge_fwd_fence_tbl_76 ENDP

stub_bridge_fwd_fence_tbl_77 PROC PUBLIC
    mov r10d, 2
    mov r11d, 77
    jmp fwd_child
stub_bridge_fwd_fence_tbl_77 ENDP

stub_bridge_fwd_fence_tbl_78 PROC PUBLIC
    mov r10d, 2
    mov r11d, 78
    jmp fwd_child
stub_bridge_fwd_fence_tbl_78 ENDP

stub_bridge_fwd_fence_tbl_79 PROC PUBLIC
    mov r10d, 2
    mov r11d, 79
    jmp fwd_child
stub_bridge_fwd_fence_tbl_79 ENDP

stub_bridge_fwd_fence_tbl_80 PROC PUBLIC
    mov r10d, 2
    mov r11d, 80
    jmp fwd_child
stub_bridge_fwd_fence_tbl_80 ENDP

stub_bridge_fwd_fence_tbl_81 PROC PUBLIC
    mov r10d, 2
    mov r11d, 81
    jmp fwd_child
stub_bridge_fwd_fence_tbl_81 ENDP

stub_bridge_fwd_fence_tbl_82 PROC PUBLIC
    mov r10d, 2
    mov r11d, 82
    jmp fwd_child
stub_bridge_fwd_fence_tbl_82 ENDP

stub_bridge_fwd_fence_tbl_83 PROC PUBLIC
    mov r10d, 2
    mov r11d, 83
    jmp fwd_child
stub_bridge_fwd_fence_tbl_83 ENDP

stub_bridge_fwd_fence_tbl_84 PROC PUBLIC
    mov r10d, 2
    mov r11d, 84
    jmp fwd_child
stub_bridge_fwd_fence_tbl_84 ENDP

stub_bridge_fwd_fence_tbl_85 PROC PUBLIC
    mov r10d, 2
    mov r11d, 85
    jmp fwd_child
stub_bridge_fwd_fence_tbl_85 ENDP

stub_bridge_fwd_fence_tbl_86 PROC PUBLIC
    mov r10d, 2
    mov r11d, 86
    jmp fwd_child
stub_bridge_fwd_fence_tbl_86 ENDP

stub_bridge_fwd_fence_tbl_87 PROC PUBLIC
    mov r10d, 2
    mov r11d, 87
    jmp fwd_child
stub_bridge_fwd_fence_tbl_87 ENDP

stub_bridge_fwd_fence_tbl_88 PROC PUBLIC
    mov r10d, 2
    mov r11d, 88
    jmp fwd_child
stub_bridge_fwd_fence_tbl_88 ENDP

stub_bridge_fwd_fence_tbl_89 PROC PUBLIC
    mov r10d, 2
    mov r11d, 89
    jmp fwd_child
stub_bridge_fwd_fence_tbl_89 ENDP

stub_bridge_fwd_fence_tbl_90 PROC PUBLIC
    mov r10d, 2
    mov r11d, 90
    jmp fwd_child
stub_bridge_fwd_fence_tbl_90 ENDP

stub_bridge_fwd_fence_tbl_91 PROC PUBLIC
    mov r10d, 2
    mov r11d, 91
    jmp fwd_child
stub_bridge_fwd_fence_tbl_91 ENDP

stub_bridge_fwd_fence_tbl_92 PROC PUBLIC
    mov r10d, 2
    mov r11d, 92
    jmp fwd_child
stub_bridge_fwd_fence_tbl_92 ENDP

stub_bridge_fwd_fence_tbl_93 PROC PUBLIC
    mov r10d, 2
    mov r11d, 93
    jmp fwd_child
stub_bridge_fwd_fence_tbl_93 ENDP

stub_bridge_fwd_fence_tbl_94 PROC PUBLIC
    mov r10d, 2
    mov r11d, 94
    jmp fwd_child
stub_bridge_fwd_fence_tbl_94 ENDP

stub_bridge_fwd_fence_tbl_95 PROC PUBLIC
    mov r10d, 2
    mov r11d, 95
    jmp fwd_child
stub_bridge_fwd_fence_tbl_95 ENDP

stub_bridge_fwd_fence_tbl_96 PROC PUBLIC
    mov r10d, 2
    mov r11d, 96
    jmp fwd_child
stub_bridge_fwd_fence_tbl_96 ENDP

stub_bridge_fwd_fence_tbl_97 PROC PUBLIC
    mov r10d, 2
    mov r11d, 97
    jmp fwd_child
stub_bridge_fwd_fence_tbl_97 ENDP

stub_bridge_fwd_fence_tbl_98 PROC PUBLIC
    mov r10d, 2
    mov r11d, 98
    jmp fwd_child
stub_bridge_fwd_fence_tbl_98 ENDP

stub_bridge_fwd_fence_tbl_99 PROC PUBLIC
    mov r10d, 2
    mov r11d, 99
    jmp fwd_child
stub_bridge_fwd_fence_tbl_99 ENDP

stub_bridge_fwd_fence_tbl_100 PROC PUBLIC
    mov r10d, 2
    mov r11d, 100
    jmp fwd_child
stub_bridge_fwd_fence_tbl_100 ENDP

stub_bridge_fwd_fence_tbl_101 PROC PUBLIC
    mov r10d, 2
    mov r11d, 101
    jmp fwd_child
stub_bridge_fwd_fence_tbl_101 ENDP

stub_bridge_fwd_fence_tbl_102 PROC PUBLIC
    mov r10d, 2
    mov r11d, 102
    jmp fwd_child
stub_bridge_fwd_fence_tbl_102 ENDP

stub_bridge_fwd_fence_tbl_103 PROC PUBLIC
    mov r10d, 2
    mov r11d, 103
    jmp fwd_child
stub_bridge_fwd_fence_tbl_103 ENDP

stub_bridge_fwd_fence_tbl_104 PROC PUBLIC
    mov r10d, 2
    mov r11d, 104
    jmp fwd_child
stub_bridge_fwd_fence_tbl_104 ENDP

stub_bridge_fwd_fence_tbl_105 PROC PUBLIC
    mov r10d, 2
    mov r11d, 105
    jmp fwd_child
stub_bridge_fwd_fence_tbl_105 ENDP

stub_bridge_fwd_fence_tbl_106 PROC PUBLIC
    mov r10d, 2
    mov r11d, 106
    jmp fwd_child
stub_bridge_fwd_fence_tbl_106 ENDP

stub_bridge_fwd_fence_tbl_107 PROC PUBLIC
    mov r10d, 2
    mov r11d, 107
    jmp fwd_child
stub_bridge_fwd_fence_tbl_107 ENDP

stub_bridge_fwd_fence_tbl_108 PROC PUBLIC
    mov r10d, 2
    mov r11d, 108
    jmp fwd_child
stub_bridge_fwd_fence_tbl_108 ENDP

stub_bridge_fwd_fence_tbl_109 PROC PUBLIC
    mov r10d, 2
    mov r11d, 109
    jmp fwd_child
stub_bridge_fwd_fence_tbl_109 ENDP

stub_bridge_fwd_fence_tbl_110 PROC PUBLIC
    mov r10d, 2
    mov r11d, 110
    jmp fwd_child
stub_bridge_fwd_fence_tbl_110 ENDP

stub_bridge_fwd_fence_tbl_111 PROC PUBLIC
    mov r10d, 2
    mov r11d, 111
    jmp fwd_child
stub_bridge_fwd_fence_tbl_111 ENDP

stub_bridge_fwd_fence_tbl_112 PROC PUBLIC
    mov r10d, 2
    mov r11d, 112
    jmp fwd_child
stub_bridge_fwd_fence_tbl_112 ENDP

stub_bridge_fwd_fence_tbl_113 PROC PUBLIC
    mov r10d, 2
    mov r11d, 113
    jmp fwd_child
stub_bridge_fwd_fence_tbl_113 ENDP

stub_bridge_fwd_fence_tbl_114 PROC PUBLIC
    mov r10d, 2
    mov r11d, 114
    jmp fwd_child
stub_bridge_fwd_fence_tbl_114 ENDP

stub_bridge_fwd_fence_tbl_115 PROC PUBLIC
    mov r10d, 2
    mov r11d, 115
    jmp fwd_child
stub_bridge_fwd_fence_tbl_115 ENDP

stub_bridge_fwd_fence_tbl_116 PROC PUBLIC
    mov r10d, 2
    mov r11d, 116
    jmp fwd_child
stub_bridge_fwd_fence_tbl_116 ENDP

stub_bridge_fwd_fence_tbl_117 PROC PUBLIC
    mov r10d, 2
    mov r11d, 117
    jmp fwd_child
stub_bridge_fwd_fence_tbl_117 ENDP

stub_bridge_fwd_fence_tbl_118 PROC PUBLIC
    mov r10d, 2
    mov r11d, 118
    jmp fwd_child
stub_bridge_fwd_fence_tbl_118 ENDP

stub_bridge_fwd_fence_tbl_119 PROC PUBLIC
    mov r10d, 2
    mov r11d, 119
    jmp fwd_child
stub_bridge_fwd_fence_tbl_119 ENDP

stub_bridge_fwd_fence_tbl_120 PROC PUBLIC
    mov r10d, 2
    mov r11d, 120
    jmp fwd_child
stub_bridge_fwd_fence_tbl_120 ENDP

stub_bridge_fwd_fence_tbl_121 PROC PUBLIC
    mov r10d, 2
    mov r11d, 121
    jmp fwd_child
stub_bridge_fwd_fence_tbl_121 ENDP

stub_bridge_fwd_fence_tbl_122 PROC PUBLIC
    mov r10d, 2
    mov r11d, 122
    jmp fwd_child
stub_bridge_fwd_fence_tbl_122 ENDP

stub_bridge_fwd_fence_tbl_123 PROC PUBLIC
    mov r10d, 2
    mov r11d, 123
    jmp fwd_child
stub_bridge_fwd_fence_tbl_123 ENDP

stub_bridge_fwd_fence_tbl_124 PROC PUBLIC
    mov r10d, 2
    mov r11d, 124
    jmp fwd_child
stub_bridge_fwd_fence_tbl_124 ENDP

stub_bridge_fwd_fence_tbl_125 PROC PUBLIC
    mov r10d, 2
    mov r11d, 125
    jmp fwd_child
stub_bridge_fwd_fence_tbl_125 ENDP

stub_bridge_fwd_fence_tbl_126 PROC PUBLIC
    mov r10d, 2
    mov r11d, 126
    jmp fwd_child
stub_bridge_fwd_fence_tbl_126 ENDP

stub_bridge_fwd_fence_tbl_127 PROC PUBLIC
    mov r10d, 2
    mov r11d, 127
    jmp fwd_child
stub_bridge_fwd_fence_tbl_127 ENDP

stub_bridge_fwd_fence_tbl_128 PROC PUBLIC
    mov r10d, 2
    mov r11d, 128
    jmp fwd_child
stub_bridge_fwd_fence_tbl_128 ENDP

stub_bridge_fwd_fence_tbl_129 PROC PUBLIC
    mov r10d, 2
    mov r11d, 129
    jmp fwd_child
stub_bridge_fwd_fence_tbl_129 ENDP

stub_bridge_fwd_fence_tbl_130 PROC PUBLIC
    mov r10d, 2
    mov r11d, 130
    jmp fwd_child
stub_bridge_fwd_fence_tbl_130 ENDP

stub_bridge_fwd_fence_tbl_131 PROC PUBLIC
    mov r10d, 2
    mov r11d, 131
    jmp fwd_child
stub_bridge_fwd_fence_tbl_131 ENDP

stub_bridge_fwd_fence_tbl_132 PROC PUBLIC
    mov r10d, 2
    mov r11d, 132
    jmp fwd_child
stub_bridge_fwd_fence_tbl_132 ENDP

stub_bridge_fwd_fence_tbl_133 PROC PUBLIC
    mov r10d, 2
    mov r11d, 133
    jmp fwd_child
stub_bridge_fwd_fence_tbl_133 ENDP

stub_bridge_fwd_fence_tbl_134 PROC PUBLIC
    mov r10d, 2
    mov r11d, 134
    jmp fwd_child
stub_bridge_fwd_fence_tbl_134 ENDP

stub_bridge_fwd_fence_tbl_135 PROC PUBLIC
    mov r10d, 2
    mov r11d, 135
    jmp fwd_child
stub_bridge_fwd_fence_tbl_135 ENDP

stub_bridge_fwd_fence_tbl_136 PROC PUBLIC
    mov r10d, 2
    mov r11d, 136
    jmp fwd_child
stub_bridge_fwd_fence_tbl_136 ENDP

stub_bridge_fwd_fence_tbl_137 PROC PUBLIC
    mov r10d, 2
    mov r11d, 137
    jmp fwd_child
stub_bridge_fwd_fence_tbl_137 ENDP

stub_bridge_fwd_fence_tbl_138 PROC PUBLIC
    mov r10d, 2
    mov r11d, 138
    jmp fwd_child
stub_bridge_fwd_fence_tbl_138 ENDP

stub_bridge_fwd_fence_tbl_139 PROC PUBLIC
    mov r10d, 2
    mov r11d, 139
    jmp fwd_child
stub_bridge_fwd_fence_tbl_139 ENDP

stub_bridge_fwd_fence_tbl_140 PROC PUBLIC
    mov r10d, 2
    mov r11d, 140
    jmp fwd_child
stub_bridge_fwd_fence_tbl_140 ENDP

stub_bridge_fwd_fence_tbl_141 PROC PUBLIC
    mov r10d, 2
    mov r11d, 141
    jmp fwd_child
stub_bridge_fwd_fence_tbl_141 ENDP

stub_bridge_fwd_fence_tbl_142 PROC PUBLIC
    mov r10d, 2
    mov r11d, 142
    jmp fwd_child
stub_bridge_fwd_fence_tbl_142 ENDP

stub_bridge_fwd_fence_tbl_143 PROC PUBLIC
    mov r10d, 2
    mov r11d, 143
    jmp fwd_child
stub_bridge_fwd_fence_tbl_143 ENDP

stub_bridge_fwd_fence_tbl_144 PROC PUBLIC
    mov r10d, 2
    mov r11d, 144
    jmp fwd_child
stub_bridge_fwd_fence_tbl_144 ENDP

stub_bridge_fwd_fence_tbl_145 PROC PUBLIC
    mov r10d, 2
    mov r11d, 145
    jmp fwd_child
stub_bridge_fwd_fence_tbl_145 ENDP

stub_bridge_fwd_fence_tbl_146 PROC PUBLIC
    mov r10d, 2
    mov r11d, 146
    jmp fwd_child
stub_bridge_fwd_fence_tbl_146 ENDP

stub_bridge_fwd_fence_tbl_147 PROC PUBLIC
    mov r10d, 2
    mov r11d, 147
    jmp fwd_child
stub_bridge_fwd_fence_tbl_147 ENDP

stub_bridge_fwd_fence_tbl_148 PROC PUBLIC
    mov r10d, 2
    mov r11d, 148
    jmp fwd_child
stub_bridge_fwd_fence_tbl_148 ENDP

stub_bridge_fwd_fence_tbl_149 PROC PUBLIC
    mov r10d, 2
    mov r11d, 149
    jmp fwd_child
stub_bridge_fwd_fence_tbl_149 ENDP

stub_bridge_fwd_fence_tbl_150 PROC PUBLIC
    mov r10d, 2
    mov r11d, 150
    jmp fwd_child
stub_bridge_fwd_fence_tbl_150 ENDP

stub_bridge_fwd_fence_tbl_151 PROC PUBLIC
    mov r10d, 2
    mov r11d, 151
    jmp fwd_child
stub_bridge_fwd_fence_tbl_151 ENDP

stub_bridge_fwd_fence_tbl_152 PROC PUBLIC
    mov r10d, 2
    mov r11d, 152
    jmp fwd_child
stub_bridge_fwd_fence_tbl_152 ENDP

stub_bridge_fwd_fence_tbl_153 PROC PUBLIC
    mov r10d, 2
    mov r11d, 153
    jmp fwd_child
stub_bridge_fwd_fence_tbl_153 ENDP

stub_bridge_fwd_fence_tbl_154 PROC PUBLIC
    mov r10d, 2
    mov r11d, 154
    jmp fwd_child
stub_bridge_fwd_fence_tbl_154 ENDP

stub_bridge_fwd_fence_tbl_155 PROC PUBLIC
    mov r10d, 2
    mov r11d, 155
    jmp fwd_child
stub_bridge_fwd_fence_tbl_155 ENDP

stub_bridge_fwd_fence_tbl_156 PROC PUBLIC
    mov r10d, 2
    mov r11d, 156
    jmp fwd_child
stub_bridge_fwd_fence_tbl_156 ENDP

stub_bridge_fwd_fence_tbl_157 PROC PUBLIC
    mov r10d, 2
    mov r11d, 157
    jmp fwd_child
stub_bridge_fwd_fence_tbl_157 ENDP

stub_bridge_fwd_fence_tbl_158 PROC PUBLIC
    mov r10d, 2
    mov r11d, 158
    jmp fwd_child
stub_bridge_fwd_fence_tbl_158 ENDP

stub_bridge_fwd_fence_tbl_159 PROC PUBLIC
    mov r10d, 2
    mov r11d, 159
    jmp fwd_child
stub_bridge_fwd_fence_tbl_159 ENDP

stub_bridge_fwd_allocator_tbl_0 PROC PUBLIC
    mov r10d, 3
    mov r11d, 0
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_0 ENDP

stub_bridge_fwd_allocator_tbl_1 PROC PUBLIC
    mov r10d, 3
    mov r11d, 1
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_1 ENDP

stub_bridge_fwd_allocator_tbl_2 PROC PUBLIC
    mov r10d, 3
    mov r11d, 2
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_2 ENDP

stub_bridge_fwd_allocator_tbl_3 PROC PUBLIC
    mov r10d, 3
    mov r11d, 3
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_3 ENDP

stub_bridge_fwd_allocator_tbl_4 PROC PUBLIC
    mov r10d, 3
    mov r11d, 4
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_4 ENDP

stub_bridge_fwd_allocator_tbl_5 PROC PUBLIC
    mov r10d, 3
    mov r11d, 5
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_5 ENDP

stub_bridge_fwd_allocator_tbl_6 PROC PUBLIC
    mov r10d, 3
    mov r11d, 6
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_6 ENDP

stub_bridge_fwd_allocator_tbl_7 PROC PUBLIC
    mov r10d, 3
    mov r11d, 7
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_7 ENDP

stub_bridge_fwd_allocator_tbl_8 PROC PUBLIC
    mov r10d, 3
    mov r11d, 8
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_8 ENDP

stub_bridge_fwd_allocator_tbl_9 PROC PUBLIC
    mov r10d, 3
    mov r11d, 9
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_9 ENDP

stub_bridge_fwd_allocator_tbl_10 PROC PUBLIC
    mov r10d, 3
    mov r11d, 10
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_10 ENDP

stub_bridge_fwd_allocator_tbl_11 PROC PUBLIC
    mov r10d, 3
    mov r11d, 11
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_11 ENDP

stub_bridge_fwd_allocator_tbl_12 PROC PUBLIC
    mov r10d, 3
    mov r11d, 12
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_12 ENDP

stub_bridge_fwd_allocator_tbl_13 PROC PUBLIC
    mov r10d, 3
    mov r11d, 13
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_13 ENDP

stub_bridge_fwd_allocator_tbl_14 PROC PUBLIC
    mov r10d, 3
    mov r11d, 14
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_14 ENDP

stub_bridge_fwd_allocator_tbl_15 PROC PUBLIC
    mov r10d, 3
    mov r11d, 15
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_15 ENDP

stub_bridge_fwd_allocator_tbl_16 PROC PUBLIC
    mov r10d, 3
    mov r11d, 16
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_16 ENDP

stub_bridge_fwd_allocator_tbl_17 PROC PUBLIC
    mov r10d, 3
    mov r11d, 17
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_17 ENDP

stub_bridge_fwd_allocator_tbl_18 PROC PUBLIC
    mov r10d, 3
    mov r11d, 18
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_18 ENDP

stub_bridge_fwd_allocator_tbl_19 PROC PUBLIC
    mov r10d, 3
    mov r11d, 19
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_19 ENDP

stub_bridge_fwd_allocator_tbl_20 PROC PUBLIC
    mov r10d, 3
    mov r11d, 20
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_20 ENDP

stub_bridge_fwd_allocator_tbl_21 PROC PUBLIC
    mov r10d, 3
    mov r11d, 21
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_21 ENDP

stub_bridge_fwd_allocator_tbl_22 PROC PUBLIC
    mov r10d, 3
    mov r11d, 22
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_22 ENDP

stub_bridge_fwd_allocator_tbl_23 PROC PUBLIC
    mov r10d, 3
    mov r11d, 23
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_23 ENDP

stub_bridge_fwd_allocator_tbl_24 PROC PUBLIC
    mov r10d, 3
    mov r11d, 24
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_24 ENDP

stub_bridge_fwd_allocator_tbl_25 PROC PUBLIC
    mov r10d, 3
    mov r11d, 25
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_25 ENDP

stub_bridge_fwd_allocator_tbl_26 PROC PUBLIC
    mov r10d, 3
    mov r11d, 26
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_26 ENDP

stub_bridge_fwd_allocator_tbl_27 PROC PUBLIC
    mov r10d, 3
    mov r11d, 27
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_27 ENDP

stub_bridge_fwd_allocator_tbl_28 PROC PUBLIC
    mov r10d, 3
    mov r11d, 28
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_28 ENDP

stub_bridge_fwd_allocator_tbl_29 PROC PUBLIC
    mov r10d, 3
    mov r11d, 29
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_29 ENDP

stub_bridge_fwd_allocator_tbl_30 PROC PUBLIC
    mov r10d, 3
    mov r11d, 30
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_30 ENDP

stub_bridge_fwd_allocator_tbl_31 PROC PUBLIC
    mov r10d, 3
    mov r11d, 31
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_31 ENDP

stub_bridge_fwd_allocator_tbl_32 PROC PUBLIC
    mov r10d, 3
    mov r11d, 32
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_32 ENDP

stub_bridge_fwd_allocator_tbl_33 PROC PUBLIC
    mov r10d, 3
    mov r11d, 33
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_33 ENDP

stub_bridge_fwd_allocator_tbl_34 PROC PUBLIC
    mov r10d, 3
    mov r11d, 34
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_34 ENDP

stub_bridge_fwd_allocator_tbl_35 PROC PUBLIC
    mov r10d, 3
    mov r11d, 35
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_35 ENDP

stub_bridge_fwd_allocator_tbl_36 PROC PUBLIC
    mov r10d, 3
    mov r11d, 36
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_36 ENDP

stub_bridge_fwd_allocator_tbl_37 PROC PUBLIC
    mov r10d, 3
    mov r11d, 37
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_37 ENDP

stub_bridge_fwd_allocator_tbl_38 PROC PUBLIC
    mov r10d, 3
    mov r11d, 38
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_38 ENDP

stub_bridge_fwd_allocator_tbl_39 PROC PUBLIC
    mov r10d, 3
    mov r11d, 39
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_39 ENDP

stub_bridge_fwd_allocator_tbl_40 PROC PUBLIC
    mov r10d, 3
    mov r11d, 40
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_40 ENDP

stub_bridge_fwd_allocator_tbl_41 PROC PUBLIC
    mov r10d, 3
    mov r11d, 41
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_41 ENDP

stub_bridge_fwd_allocator_tbl_42 PROC PUBLIC
    mov r10d, 3
    mov r11d, 42
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_42 ENDP

stub_bridge_fwd_allocator_tbl_43 PROC PUBLIC
    mov r10d, 3
    mov r11d, 43
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_43 ENDP

stub_bridge_fwd_allocator_tbl_44 PROC PUBLIC
    mov r10d, 3
    mov r11d, 44
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_44 ENDP

stub_bridge_fwd_allocator_tbl_45 PROC PUBLIC
    mov r10d, 3
    mov r11d, 45
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_45 ENDP

stub_bridge_fwd_allocator_tbl_46 PROC PUBLIC
    mov r10d, 3
    mov r11d, 46
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_46 ENDP

stub_bridge_fwd_allocator_tbl_47 PROC PUBLIC
    mov r10d, 3
    mov r11d, 47
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_47 ENDP

stub_bridge_fwd_allocator_tbl_48 PROC PUBLIC
    mov r10d, 3
    mov r11d, 48
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_48 ENDP

stub_bridge_fwd_allocator_tbl_49 PROC PUBLIC
    mov r10d, 3
    mov r11d, 49
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_49 ENDP

stub_bridge_fwd_allocator_tbl_50 PROC PUBLIC
    mov r10d, 3
    mov r11d, 50
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_50 ENDP

stub_bridge_fwd_allocator_tbl_51 PROC PUBLIC
    mov r10d, 3
    mov r11d, 51
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_51 ENDP

stub_bridge_fwd_allocator_tbl_52 PROC PUBLIC
    mov r10d, 3
    mov r11d, 52
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_52 ENDP

stub_bridge_fwd_allocator_tbl_53 PROC PUBLIC
    mov r10d, 3
    mov r11d, 53
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_53 ENDP

stub_bridge_fwd_allocator_tbl_54 PROC PUBLIC
    mov r10d, 3
    mov r11d, 54
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_54 ENDP

stub_bridge_fwd_allocator_tbl_55 PROC PUBLIC
    mov r10d, 3
    mov r11d, 55
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_55 ENDP

stub_bridge_fwd_allocator_tbl_56 PROC PUBLIC
    mov r10d, 3
    mov r11d, 56
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_56 ENDP

stub_bridge_fwd_allocator_tbl_57 PROC PUBLIC
    mov r10d, 3
    mov r11d, 57
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_57 ENDP

stub_bridge_fwd_allocator_tbl_58 PROC PUBLIC
    mov r10d, 3
    mov r11d, 58
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_58 ENDP

stub_bridge_fwd_allocator_tbl_59 PROC PUBLIC
    mov r10d, 3
    mov r11d, 59
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_59 ENDP

stub_bridge_fwd_allocator_tbl_60 PROC PUBLIC
    mov r10d, 3
    mov r11d, 60
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_60 ENDP

stub_bridge_fwd_allocator_tbl_61 PROC PUBLIC
    mov r10d, 3
    mov r11d, 61
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_61 ENDP

stub_bridge_fwd_allocator_tbl_62 PROC PUBLIC
    mov r10d, 3
    mov r11d, 62
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_62 ENDP

stub_bridge_fwd_allocator_tbl_63 PROC PUBLIC
    mov r10d, 3
    mov r11d, 63
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_63 ENDP

stub_bridge_fwd_allocator_tbl_64 PROC PUBLIC
    mov r10d, 3
    mov r11d, 64
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_64 ENDP

stub_bridge_fwd_allocator_tbl_65 PROC PUBLIC
    mov r10d, 3
    mov r11d, 65
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_65 ENDP

stub_bridge_fwd_allocator_tbl_66 PROC PUBLIC
    mov r10d, 3
    mov r11d, 66
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_66 ENDP

stub_bridge_fwd_allocator_tbl_67 PROC PUBLIC
    mov r10d, 3
    mov r11d, 67
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_67 ENDP

stub_bridge_fwd_allocator_tbl_68 PROC PUBLIC
    mov r10d, 3
    mov r11d, 68
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_68 ENDP

stub_bridge_fwd_allocator_tbl_69 PROC PUBLIC
    mov r10d, 3
    mov r11d, 69
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_69 ENDP

stub_bridge_fwd_allocator_tbl_70 PROC PUBLIC
    mov r10d, 3
    mov r11d, 70
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_70 ENDP

stub_bridge_fwd_allocator_tbl_71 PROC PUBLIC
    mov r10d, 3
    mov r11d, 71
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_71 ENDP

stub_bridge_fwd_allocator_tbl_72 PROC PUBLIC
    mov r10d, 3
    mov r11d, 72
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_72 ENDP

stub_bridge_fwd_allocator_tbl_73 PROC PUBLIC
    mov r10d, 3
    mov r11d, 73
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_73 ENDP

stub_bridge_fwd_allocator_tbl_74 PROC PUBLIC
    mov r10d, 3
    mov r11d, 74
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_74 ENDP

stub_bridge_fwd_allocator_tbl_75 PROC PUBLIC
    mov r10d, 3
    mov r11d, 75
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_75 ENDP

stub_bridge_fwd_allocator_tbl_76 PROC PUBLIC
    mov r10d, 3
    mov r11d, 76
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_76 ENDP

stub_bridge_fwd_allocator_tbl_77 PROC PUBLIC
    mov r10d, 3
    mov r11d, 77
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_77 ENDP

stub_bridge_fwd_allocator_tbl_78 PROC PUBLIC
    mov r10d, 3
    mov r11d, 78
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_78 ENDP

stub_bridge_fwd_allocator_tbl_79 PROC PUBLIC
    mov r10d, 3
    mov r11d, 79
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_79 ENDP

stub_bridge_fwd_allocator_tbl_80 PROC PUBLIC
    mov r10d, 3
    mov r11d, 80
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_80 ENDP

stub_bridge_fwd_allocator_tbl_81 PROC PUBLIC
    mov r10d, 3
    mov r11d, 81
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_81 ENDP

stub_bridge_fwd_allocator_tbl_82 PROC PUBLIC
    mov r10d, 3
    mov r11d, 82
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_82 ENDP

stub_bridge_fwd_allocator_tbl_83 PROC PUBLIC
    mov r10d, 3
    mov r11d, 83
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_83 ENDP

stub_bridge_fwd_allocator_tbl_84 PROC PUBLIC
    mov r10d, 3
    mov r11d, 84
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_84 ENDP

stub_bridge_fwd_allocator_tbl_85 PROC PUBLIC
    mov r10d, 3
    mov r11d, 85
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_85 ENDP

stub_bridge_fwd_allocator_tbl_86 PROC PUBLIC
    mov r10d, 3
    mov r11d, 86
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_86 ENDP

stub_bridge_fwd_allocator_tbl_87 PROC PUBLIC
    mov r10d, 3
    mov r11d, 87
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_87 ENDP

stub_bridge_fwd_allocator_tbl_88 PROC PUBLIC
    mov r10d, 3
    mov r11d, 88
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_88 ENDP

stub_bridge_fwd_allocator_tbl_89 PROC PUBLIC
    mov r10d, 3
    mov r11d, 89
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_89 ENDP

stub_bridge_fwd_allocator_tbl_90 PROC PUBLIC
    mov r10d, 3
    mov r11d, 90
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_90 ENDP

stub_bridge_fwd_allocator_tbl_91 PROC PUBLIC
    mov r10d, 3
    mov r11d, 91
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_91 ENDP

stub_bridge_fwd_allocator_tbl_92 PROC PUBLIC
    mov r10d, 3
    mov r11d, 92
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_92 ENDP

stub_bridge_fwd_allocator_tbl_93 PROC PUBLIC
    mov r10d, 3
    mov r11d, 93
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_93 ENDP

stub_bridge_fwd_allocator_tbl_94 PROC PUBLIC
    mov r10d, 3
    mov r11d, 94
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_94 ENDP

stub_bridge_fwd_allocator_tbl_95 PROC PUBLIC
    mov r10d, 3
    mov r11d, 95
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_95 ENDP

stub_bridge_fwd_allocator_tbl_96 PROC PUBLIC
    mov r10d, 3
    mov r11d, 96
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_96 ENDP

stub_bridge_fwd_allocator_tbl_97 PROC PUBLIC
    mov r10d, 3
    mov r11d, 97
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_97 ENDP

stub_bridge_fwd_allocator_tbl_98 PROC PUBLIC
    mov r10d, 3
    mov r11d, 98
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_98 ENDP

stub_bridge_fwd_allocator_tbl_99 PROC PUBLIC
    mov r10d, 3
    mov r11d, 99
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_99 ENDP

stub_bridge_fwd_allocator_tbl_100 PROC PUBLIC
    mov r10d, 3
    mov r11d, 100
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_100 ENDP

stub_bridge_fwd_allocator_tbl_101 PROC PUBLIC
    mov r10d, 3
    mov r11d, 101
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_101 ENDP

stub_bridge_fwd_allocator_tbl_102 PROC PUBLIC
    mov r10d, 3
    mov r11d, 102
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_102 ENDP

stub_bridge_fwd_allocator_tbl_103 PROC PUBLIC
    mov r10d, 3
    mov r11d, 103
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_103 ENDP

stub_bridge_fwd_allocator_tbl_104 PROC PUBLIC
    mov r10d, 3
    mov r11d, 104
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_104 ENDP

stub_bridge_fwd_allocator_tbl_105 PROC PUBLIC
    mov r10d, 3
    mov r11d, 105
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_105 ENDP

stub_bridge_fwd_allocator_tbl_106 PROC PUBLIC
    mov r10d, 3
    mov r11d, 106
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_106 ENDP

stub_bridge_fwd_allocator_tbl_107 PROC PUBLIC
    mov r10d, 3
    mov r11d, 107
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_107 ENDP

stub_bridge_fwd_allocator_tbl_108 PROC PUBLIC
    mov r10d, 3
    mov r11d, 108
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_108 ENDP

stub_bridge_fwd_allocator_tbl_109 PROC PUBLIC
    mov r10d, 3
    mov r11d, 109
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_109 ENDP

stub_bridge_fwd_allocator_tbl_110 PROC PUBLIC
    mov r10d, 3
    mov r11d, 110
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_110 ENDP

stub_bridge_fwd_allocator_tbl_111 PROC PUBLIC
    mov r10d, 3
    mov r11d, 111
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_111 ENDP

stub_bridge_fwd_allocator_tbl_112 PROC PUBLIC
    mov r10d, 3
    mov r11d, 112
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_112 ENDP

stub_bridge_fwd_allocator_tbl_113 PROC PUBLIC
    mov r10d, 3
    mov r11d, 113
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_113 ENDP

stub_bridge_fwd_allocator_tbl_114 PROC PUBLIC
    mov r10d, 3
    mov r11d, 114
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_114 ENDP

stub_bridge_fwd_allocator_tbl_115 PROC PUBLIC
    mov r10d, 3
    mov r11d, 115
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_115 ENDP

stub_bridge_fwd_allocator_tbl_116 PROC PUBLIC
    mov r10d, 3
    mov r11d, 116
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_116 ENDP

stub_bridge_fwd_allocator_tbl_117 PROC PUBLIC
    mov r10d, 3
    mov r11d, 117
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_117 ENDP

stub_bridge_fwd_allocator_tbl_118 PROC PUBLIC
    mov r10d, 3
    mov r11d, 118
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_118 ENDP

stub_bridge_fwd_allocator_tbl_119 PROC PUBLIC
    mov r10d, 3
    mov r11d, 119
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_119 ENDP

stub_bridge_fwd_allocator_tbl_120 PROC PUBLIC
    mov r10d, 3
    mov r11d, 120
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_120 ENDP

stub_bridge_fwd_allocator_tbl_121 PROC PUBLIC
    mov r10d, 3
    mov r11d, 121
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_121 ENDP

stub_bridge_fwd_allocator_tbl_122 PROC PUBLIC
    mov r10d, 3
    mov r11d, 122
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_122 ENDP

stub_bridge_fwd_allocator_tbl_123 PROC PUBLIC
    mov r10d, 3
    mov r11d, 123
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_123 ENDP

stub_bridge_fwd_allocator_tbl_124 PROC PUBLIC
    mov r10d, 3
    mov r11d, 124
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_124 ENDP

stub_bridge_fwd_allocator_tbl_125 PROC PUBLIC
    mov r10d, 3
    mov r11d, 125
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_125 ENDP

stub_bridge_fwd_allocator_tbl_126 PROC PUBLIC
    mov r10d, 3
    mov r11d, 126
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_126 ENDP

stub_bridge_fwd_allocator_tbl_127 PROC PUBLIC
    mov r10d, 3
    mov r11d, 127
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_127 ENDP

stub_bridge_fwd_allocator_tbl_128 PROC PUBLIC
    mov r10d, 3
    mov r11d, 128
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_128 ENDP

stub_bridge_fwd_allocator_tbl_129 PROC PUBLIC
    mov r10d, 3
    mov r11d, 129
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_129 ENDP

stub_bridge_fwd_allocator_tbl_130 PROC PUBLIC
    mov r10d, 3
    mov r11d, 130
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_130 ENDP

stub_bridge_fwd_allocator_tbl_131 PROC PUBLIC
    mov r10d, 3
    mov r11d, 131
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_131 ENDP

stub_bridge_fwd_allocator_tbl_132 PROC PUBLIC
    mov r10d, 3
    mov r11d, 132
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_132 ENDP

stub_bridge_fwd_allocator_tbl_133 PROC PUBLIC
    mov r10d, 3
    mov r11d, 133
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_133 ENDP

stub_bridge_fwd_allocator_tbl_134 PROC PUBLIC
    mov r10d, 3
    mov r11d, 134
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_134 ENDP

stub_bridge_fwd_allocator_tbl_135 PROC PUBLIC
    mov r10d, 3
    mov r11d, 135
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_135 ENDP

stub_bridge_fwd_allocator_tbl_136 PROC PUBLIC
    mov r10d, 3
    mov r11d, 136
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_136 ENDP

stub_bridge_fwd_allocator_tbl_137 PROC PUBLIC
    mov r10d, 3
    mov r11d, 137
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_137 ENDP

stub_bridge_fwd_allocator_tbl_138 PROC PUBLIC
    mov r10d, 3
    mov r11d, 138
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_138 ENDP

stub_bridge_fwd_allocator_tbl_139 PROC PUBLIC
    mov r10d, 3
    mov r11d, 139
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_139 ENDP

stub_bridge_fwd_allocator_tbl_140 PROC PUBLIC
    mov r10d, 3
    mov r11d, 140
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_140 ENDP

stub_bridge_fwd_allocator_tbl_141 PROC PUBLIC
    mov r10d, 3
    mov r11d, 141
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_141 ENDP

stub_bridge_fwd_allocator_tbl_142 PROC PUBLIC
    mov r10d, 3
    mov r11d, 142
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_142 ENDP

stub_bridge_fwd_allocator_tbl_143 PROC PUBLIC
    mov r10d, 3
    mov r11d, 143
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_143 ENDP

stub_bridge_fwd_allocator_tbl_144 PROC PUBLIC
    mov r10d, 3
    mov r11d, 144
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_144 ENDP

stub_bridge_fwd_allocator_tbl_145 PROC PUBLIC
    mov r10d, 3
    mov r11d, 145
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_145 ENDP

stub_bridge_fwd_allocator_tbl_146 PROC PUBLIC
    mov r10d, 3
    mov r11d, 146
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_146 ENDP

stub_bridge_fwd_allocator_tbl_147 PROC PUBLIC
    mov r10d, 3
    mov r11d, 147
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_147 ENDP

stub_bridge_fwd_allocator_tbl_148 PROC PUBLIC
    mov r10d, 3
    mov r11d, 148
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_148 ENDP

stub_bridge_fwd_allocator_tbl_149 PROC PUBLIC
    mov r10d, 3
    mov r11d, 149
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_149 ENDP

stub_bridge_fwd_allocator_tbl_150 PROC PUBLIC
    mov r10d, 3
    mov r11d, 150
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_150 ENDP

stub_bridge_fwd_allocator_tbl_151 PROC PUBLIC
    mov r10d, 3
    mov r11d, 151
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_151 ENDP

stub_bridge_fwd_allocator_tbl_152 PROC PUBLIC
    mov r10d, 3
    mov r11d, 152
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_152 ENDP

stub_bridge_fwd_allocator_tbl_153 PROC PUBLIC
    mov r10d, 3
    mov r11d, 153
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_153 ENDP

stub_bridge_fwd_allocator_tbl_154 PROC PUBLIC
    mov r10d, 3
    mov r11d, 154
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_154 ENDP

stub_bridge_fwd_allocator_tbl_155 PROC PUBLIC
    mov r10d, 3
    mov r11d, 155
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_155 ENDP

stub_bridge_fwd_allocator_tbl_156 PROC PUBLIC
    mov r10d, 3
    mov r11d, 156
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_156 ENDP

stub_bridge_fwd_allocator_tbl_157 PROC PUBLIC
    mov r10d, 3
    mov r11d, 157
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_157 ENDP

stub_bridge_fwd_allocator_tbl_158 PROC PUBLIC
    mov r10d, 3
    mov r11d, 158
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_158 ENDP

stub_bridge_fwd_allocator_tbl_159 PROC PUBLIC
    mov r10d, 3
    mov r11d, 159
    jmp fwd_child
stub_bridge_fwd_allocator_tbl_159 ENDP

stub_bridge_high_list_tbl_0 PROC PUBLIC
    mov r10d, 0
    mov r11d, 0
    jmp high_common
stub_bridge_high_list_tbl_0 ENDP

stub_bridge_high_list_tbl_1 PROC PUBLIC
    mov r10d, 0
    mov r11d, 1
    jmp high_common
stub_bridge_high_list_tbl_1 ENDP

stub_bridge_high_list_tbl_2 PROC PUBLIC
    mov r10d, 0
    mov r11d, 2
    jmp high_common
stub_bridge_high_list_tbl_2 ENDP

stub_bridge_high_list_tbl_3 PROC PUBLIC
    mov r10d, 0
    mov r11d, 3
    jmp high_common
stub_bridge_high_list_tbl_3 ENDP

stub_bridge_high_list_tbl_4 PROC PUBLIC
    mov r10d, 0
    mov r11d, 4
    jmp high_common
stub_bridge_high_list_tbl_4 ENDP

stub_bridge_high_list_tbl_5 PROC PUBLIC
    mov r10d, 0
    mov r11d, 5
    jmp high_common
stub_bridge_high_list_tbl_5 ENDP

stub_bridge_high_list_tbl_6 PROC PUBLIC
    mov r10d, 0
    mov r11d, 6
    jmp high_common
stub_bridge_high_list_tbl_6 ENDP

stub_bridge_high_list_tbl_7 PROC PUBLIC
    mov r10d, 0
    mov r11d, 7
    jmp high_common
stub_bridge_high_list_tbl_7 ENDP

stub_bridge_high_list_tbl_8 PROC PUBLIC
    mov r10d, 0
    mov r11d, 8
    jmp high_common
stub_bridge_high_list_tbl_8 ENDP

stub_bridge_high_list_tbl_9 PROC PUBLIC
    mov r10d, 0
    mov r11d, 9
    jmp high_common
stub_bridge_high_list_tbl_9 ENDP

stub_bridge_high_list_tbl_10 PROC PUBLIC
    mov r10d, 0
    mov r11d, 10
    jmp high_common
stub_bridge_high_list_tbl_10 ENDP

stub_bridge_high_list_tbl_11 PROC PUBLIC
    mov r10d, 0
    mov r11d, 11
    jmp high_common
stub_bridge_high_list_tbl_11 ENDP

stub_bridge_high_list_tbl_12 PROC PUBLIC
    mov r10d, 0
    mov r11d, 12
    jmp high_common
stub_bridge_high_list_tbl_12 ENDP

stub_bridge_high_list_tbl_13 PROC PUBLIC
    mov r10d, 0
    mov r11d, 13
    jmp high_common
stub_bridge_high_list_tbl_13 ENDP

stub_bridge_high_list_tbl_14 PROC PUBLIC
    mov r10d, 0
    mov r11d, 14
    jmp high_common
stub_bridge_high_list_tbl_14 ENDP

stub_bridge_high_list_tbl_15 PROC PUBLIC
    mov r10d, 0
    mov r11d, 15
    jmp high_common
stub_bridge_high_list_tbl_15 ENDP

stub_bridge_high_list_tbl_16 PROC PUBLIC
    mov r10d, 0
    mov r11d, 16
    jmp high_common
stub_bridge_high_list_tbl_16 ENDP

stub_bridge_high_list_tbl_17 PROC PUBLIC
    mov r10d, 0
    mov r11d, 17
    jmp high_common
stub_bridge_high_list_tbl_17 ENDP

stub_bridge_high_list_tbl_18 PROC PUBLIC
    mov r10d, 0
    mov r11d, 18
    jmp high_common
stub_bridge_high_list_tbl_18 ENDP

stub_bridge_high_list_tbl_19 PROC PUBLIC
    mov r10d, 0
    mov r11d, 19
    jmp high_common
stub_bridge_high_list_tbl_19 ENDP

stub_bridge_high_list_tbl_20 PROC PUBLIC
    mov r10d, 0
    mov r11d, 20
    jmp high_common
stub_bridge_high_list_tbl_20 ENDP

stub_bridge_high_list_tbl_21 PROC PUBLIC
    mov r10d, 0
    mov r11d, 21
    jmp high_common
stub_bridge_high_list_tbl_21 ENDP

stub_bridge_high_list_tbl_22 PROC PUBLIC
    mov r10d, 0
    mov r11d, 22
    jmp high_common
stub_bridge_high_list_tbl_22 ENDP

stub_bridge_high_list_tbl_23 PROC PUBLIC
    mov r10d, 0
    mov r11d, 23
    jmp high_common
stub_bridge_high_list_tbl_23 ENDP

stub_bridge_high_list_tbl_24 PROC PUBLIC
    mov r10d, 0
    mov r11d, 24
    jmp high_common
stub_bridge_high_list_tbl_24 ENDP

stub_bridge_high_list_tbl_25 PROC PUBLIC
    mov r10d, 0
    mov r11d, 25
    jmp high_common
stub_bridge_high_list_tbl_25 ENDP

stub_bridge_high_list_tbl_26 PROC PUBLIC
    mov r10d, 0
    mov r11d, 26
    jmp high_common
stub_bridge_high_list_tbl_26 ENDP

stub_bridge_high_list_tbl_27 PROC PUBLIC
    mov r10d, 0
    mov r11d, 27
    jmp high_common
stub_bridge_high_list_tbl_27 ENDP

stub_bridge_high_list_tbl_28 PROC PUBLIC
    mov r10d, 0
    mov r11d, 28
    jmp high_common
stub_bridge_high_list_tbl_28 ENDP

stub_bridge_high_list_tbl_29 PROC PUBLIC
    mov r10d, 0
    mov r11d, 29
    jmp high_common
stub_bridge_high_list_tbl_29 ENDP

stub_bridge_high_list_tbl_30 PROC PUBLIC
    mov r10d, 0
    mov r11d, 30
    jmp high_common
stub_bridge_high_list_tbl_30 ENDP

stub_bridge_high_list_tbl_31 PROC PUBLIC
    mov r10d, 0
    mov r11d, 31
    jmp high_common
stub_bridge_high_list_tbl_31 ENDP

stub_bridge_high_list_tbl_32 PROC PUBLIC
    mov r10d, 0
    mov r11d, 32
    jmp high_common
stub_bridge_high_list_tbl_32 ENDP

stub_bridge_high_list_tbl_33 PROC PUBLIC
    mov r10d, 0
    mov r11d, 33
    jmp high_common
stub_bridge_high_list_tbl_33 ENDP

stub_bridge_high_list_tbl_34 PROC PUBLIC
    mov r10d, 0
    mov r11d, 34
    jmp high_common
stub_bridge_high_list_tbl_34 ENDP

stub_bridge_high_list_tbl_35 PROC PUBLIC
    mov r10d, 0
    mov r11d, 35
    jmp high_common
stub_bridge_high_list_tbl_35 ENDP

stub_bridge_high_list_tbl_36 PROC PUBLIC
    mov r10d, 0
    mov r11d, 36
    jmp high_common
stub_bridge_high_list_tbl_36 ENDP

stub_bridge_high_list_tbl_37 PROC PUBLIC
    mov r10d, 0
    mov r11d, 37
    jmp high_common
stub_bridge_high_list_tbl_37 ENDP

stub_bridge_high_list_tbl_38 PROC PUBLIC
    mov r10d, 0
    mov r11d, 38
    jmp high_common
stub_bridge_high_list_tbl_38 ENDP

stub_bridge_high_list_tbl_39 PROC PUBLIC
    mov r10d, 0
    mov r11d, 39
    jmp high_common
stub_bridge_high_list_tbl_39 ENDP

stub_bridge_high_list_tbl_40 PROC PUBLIC
    mov r10d, 0
    mov r11d, 40
    jmp high_common
stub_bridge_high_list_tbl_40 ENDP

stub_bridge_high_list_tbl_41 PROC PUBLIC
    mov r10d, 0
    mov r11d, 41
    jmp high_common
stub_bridge_high_list_tbl_41 ENDP

stub_bridge_high_list_tbl_42 PROC PUBLIC
    mov r10d, 0
    mov r11d, 42
    jmp high_common
stub_bridge_high_list_tbl_42 ENDP

stub_bridge_high_list_tbl_43 PROC PUBLIC
    mov r10d, 0
    mov r11d, 43
    jmp high_common
stub_bridge_high_list_tbl_43 ENDP

stub_bridge_high_list_tbl_44 PROC PUBLIC
    mov r10d, 0
    mov r11d, 44
    jmp high_common
stub_bridge_high_list_tbl_44 ENDP

stub_bridge_high_list_tbl_45 PROC PUBLIC
    mov r10d, 0
    mov r11d, 45
    jmp high_common
stub_bridge_high_list_tbl_45 ENDP

stub_bridge_high_list_tbl_46 PROC PUBLIC
    mov r10d, 0
    mov r11d, 46
    jmp high_common
stub_bridge_high_list_tbl_46 ENDP

stub_bridge_high_list_tbl_47 PROC PUBLIC
    mov r10d, 0
    mov r11d, 47
    jmp high_common
stub_bridge_high_list_tbl_47 ENDP

stub_bridge_high_list_tbl_48 PROC PUBLIC
    mov r10d, 0
    mov r11d, 48
    jmp high_common
stub_bridge_high_list_tbl_48 ENDP

stub_bridge_high_list_tbl_49 PROC PUBLIC
    mov r10d, 0
    mov r11d, 49
    jmp high_common
stub_bridge_high_list_tbl_49 ENDP

stub_bridge_high_list_tbl_50 PROC PUBLIC
    mov r10d, 0
    mov r11d, 50
    jmp high_common
stub_bridge_high_list_tbl_50 ENDP

stub_bridge_high_list_tbl_51 PROC PUBLIC
    mov r10d, 0
    mov r11d, 51
    jmp high_common
stub_bridge_high_list_tbl_51 ENDP

stub_bridge_high_list_tbl_52 PROC PUBLIC
    mov r10d, 0
    mov r11d, 52
    jmp high_common
stub_bridge_high_list_tbl_52 ENDP

stub_bridge_high_list_tbl_53 PROC PUBLIC
    mov r10d, 0
    mov r11d, 53
    jmp high_common
stub_bridge_high_list_tbl_53 ENDP

stub_bridge_high_list_tbl_54 PROC PUBLIC
    mov r10d, 0
    mov r11d, 54
    jmp high_common
stub_bridge_high_list_tbl_54 ENDP

stub_bridge_high_list_tbl_55 PROC PUBLIC
    mov r10d, 0
    mov r11d, 55
    jmp high_common
stub_bridge_high_list_tbl_55 ENDP

stub_bridge_high_list_tbl_56 PROC PUBLIC
    mov r10d, 0
    mov r11d, 56
    jmp high_common
stub_bridge_high_list_tbl_56 ENDP

stub_bridge_high_list_tbl_57 PROC PUBLIC
    mov r10d, 0
    mov r11d, 57
    jmp high_common
stub_bridge_high_list_tbl_57 ENDP

stub_bridge_high_list_tbl_58 PROC PUBLIC
    mov r10d, 0
    mov r11d, 58
    jmp high_common
stub_bridge_high_list_tbl_58 ENDP

stub_bridge_high_list_tbl_59 PROC PUBLIC
    mov r10d, 0
    mov r11d, 59
    jmp high_common
stub_bridge_high_list_tbl_59 ENDP

stub_bridge_high_list_tbl_60 PROC PUBLIC
    mov r10d, 0
    mov r11d, 60
    jmp high_common
stub_bridge_high_list_tbl_60 ENDP

stub_bridge_high_list_tbl_61 PROC PUBLIC
    mov r10d, 0
    mov r11d, 61
    jmp high_common
stub_bridge_high_list_tbl_61 ENDP

stub_bridge_high_list_tbl_62 PROC PUBLIC
    mov r10d, 0
    mov r11d, 62
    jmp high_common
stub_bridge_high_list_tbl_62 ENDP

stub_bridge_high_list_tbl_63 PROC PUBLIC
    mov r10d, 0
    mov r11d, 63
    jmp high_common
stub_bridge_high_list_tbl_63 ENDP

stub_bridge_high_list_tbl_64 PROC PUBLIC
    mov r10d, 0
    mov r11d, 64
    jmp high_common
stub_bridge_high_list_tbl_64 ENDP

stub_bridge_high_list_tbl_65 PROC PUBLIC
    mov r10d, 0
    mov r11d, 65
    jmp high_common
stub_bridge_high_list_tbl_65 ENDP

stub_bridge_high_list_tbl_66 PROC PUBLIC
    mov r10d, 0
    mov r11d, 66
    jmp high_common
stub_bridge_high_list_tbl_66 ENDP

stub_bridge_high_list_tbl_67 PROC PUBLIC
    mov r10d, 0
    mov r11d, 67
    jmp high_common
stub_bridge_high_list_tbl_67 ENDP

stub_bridge_high_list_tbl_68 PROC PUBLIC
    mov r10d, 0
    mov r11d, 68
    jmp high_common
stub_bridge_high_list_tbl_68 ENDP

stub_bridge_high_list_tbl_69 PROC PUBLIC
    mov r10d, 0
    mov r11d, 69
    jmp high_common
stub_bridge_high_list_tbl_69 ENDP

stub_bridge_high_list_tbl_70 PROC PUBLIC
    mov r10d, 0
    mov r11d, 70
    jmp high_common
stub_bridge_high_list_tbl_70 ENDP

stub_bridge_high_list_tbl_71 PROC PUBLIC
    mov r10d, 0
    mov r11d, 71
    jmp high_common
stub_bridge_high_list_tbl_71 ENDP

stub_bridge_high_list_tbl_72 PROC PUBLIC
    mov r10d, 0
    mov r11d, 72
    jmp high_common
stub_bridge_high_list_tbl_72 ENDP

stub_bridge_high_list_tbl_73 PROC PUBLIC
    mov r10d, 0
    mov r11d, 73
    jmp high_common
stub_bridge_high_list_tbl_73 ENDP

stub_bridge_high_list_tbl_74 PROC PUBLIC
    mov r10d, 0
    mov r11d, 74
    jmp high_common
stub_bridge_high_list_tbl_74 ENDP

stub_bridge_high_list_tbl_75 PROC PUBLIC
    mov r10d, 0
    mov r11d, 75
    jmp high_common
stub_bridge_high_list_tbl_75 ENDP

stub_bridge_high_list_tbl_76 PROC PUBLIC
    mov r10d, 0
    mov r11d, 76
    jmp high_common
stub_bridge_high_list_tbl_76 ENDP

stub_bridge_high_list_tbl_77 PROC PUBLIC
    mov r10d, 0
    mov r11d, 77
    jmp high_common
stub_bridge_high_list_tbl_77 ENDP

stub_bridge_high_list_tbl_78 PROC PUBLIC
    mov r10d, 0
    mov r11d, 78
    jmp high_common
stub_bridge_high_list_tbl_78 ENDP

stub_bridge_high_list_tbl_79 PROC PUBLIC
    mov r10d, 0
    mov r11d, 79
    jmp high_common
stub_bridge_high_list_tbl_79 ENDP

stub_bridge_high_list_tbl_80 PROC PUBLIC
    mov r10d, 0
    mov r11d, 80
    jmp high_common
stub_bridge_high_list_tbl_80 ENDP

stub_bridge_high_list_tbl_81 PROC PUBLIC
    mov r10d, 0
    mov r11d, 81
    jmp high_common
stub_bridge_high_list_tbl_81 ENDP

stub_bridge_high_list_tbl_82 PROC PUBLIC
    mov r10d, 0
    mov r11d, 82
    jmp high_common
stub_bridge_high_list_tbl_82 ENDP

stub_bridge_high_list_tbl_83 PROC PUBLIC
    mov r10d, 0
    mov r11d, 83
    jmp high_common
stub_bridge_high_list_tbl_83 ENDP

stub_bridge_high_list_tbl_84 PROC PUBLIC
    mov r10d, 0
    mov r11d, 84
    jmp high_common
stub_bridge_high_list_tbl_84 ENDP

stub_bridge_high_list_tbl_85 PROC PUBLIC
    mov r10d, 0
    mov r11d, 85
    jmp high_common
stub_bridge_high_list_tbl_85 ENDP

stub_bridge_high_list_tbl_86 PROC PUBLIC
    mov r10d, 0
    mov r11d, 86
    jmp high_common
stub_bridge_high_list_tbl_86 ENDP

stub_bridge_high_list_tbl_87 PROC PUBLIC
    mov r10d, 0
    mov r11d, 87
    jmp high_common
stub_bridge_high_list_tbl_87 ENDP

stub_bridge_high_list_tbl_88 PROC PUBLIC
    mov r10d, 0
    mov r11d, 88
    jmp high_common
stub_bridge_high_list_tbl_88 ENDP

stub_bridge_high_list_tbl_89 PROC PUBLIC
    mov r10d, 0
    mov r11d, 89
    jmp high_common
stub_bridge_high_list_tbl_89 ENDP

stub_bridge_high_list_tbl_90 PROC PUBLIC
    mov r10d, 0
    mov r11d, 90
    jmp high_common
stub_bridge_high_list_tbl_90 ENDP

stub_bridge_high_list_tbl_91 PROC PUBLIC
    mov r10d, 0
    mov r11d, 91
    jmp high_common
stub_bridge_high_list_tbl_91 ENDP

stub_bridge_high_list_tbl_92 PROC PUBLIC
    mov r10d, 0
    mov r11d, 92
    jmp high_common
stub_bridge_high_list_tbl_92 ENDP

stub_bridge_high_list_tbl_93 PROC PUBLIC
    mov r10d, 0
    mov r11d, 93
    jmp high_common
stub_bridge_high_list_tbl_93 ENDP

stub_bridge_high_list_tbl_94 PROC PUBLIC
    mov r10d, 0
    mov r11d, 94
    jmp high_common
stub_bridge_high_list_tbl_94 ENDP

stub_bridge_high_list_tbl_95 PROC PUBLIC
    mov r10d, 0
    mov r11d, 95
    jmp high_common
stub_bridge_high_list_tbl_95 ENDP

stub_bridge_high_list_tbl_96 PROC PUBLIC
    mov r10d, 0
    mov r11d, 96
    jmp high_common
stub_bridge_high_list_tbl_96 ENDP

stub_bridge_high_list_tbl_97 PROC PUBLIC
    mov r10d, 0
    mov r11d, 97
    jmp high_common
stub_bridge_high_list_tbl_97 ENDP

stub_bridge_high_list_tbl_98 PROC PUBLIC
    mov r10d, 0
    mov r11d, 98
    jmp high_common
stub_bridge_high_list_tbl_98 ENDP

stub_bridge_high_list_tbl_99 PROC PUBLIC
    mov r10d, 0
    mov r11d, 99
    jmp high_common
stub_bridge_high_list_tbl_99 ENDP

stub_bridge_high_list_tbl_100 PROC PUBLIC
    mov r10d, 0
    mov r11d, 100
    jmp high_common
stub_bridge_high_list_tbl_100 ENDP

stub_bridge_high_list_tbl_101 PROC PUBLIC
    mov r10d, 0
    mov r11d, 101
    jmp high_common
stub_bridge_high_list_tbl_101 ENDP

stub_bridge_high_list_tbl_102 PROC PUBLIC
    mov r10d, 0
    mov r11d, 102
    jmp high_common
stub_bridge_high_list_tbl_102 ENDP

stub_bridge_high_list_tbl_103 PROC PUBLIC
    mov r10d, 0
    mov r11d, 103
    jmp high_common
stub_bridge_high_list_tbl_103 ENDP

stub_bridge_high_list_tbl_104 PROC PUBLIC
    mov r10d, 0
    mov r11d, 104
    jmp high_common
stub_bridge_high_list_tbl_104 ENDP

stub_bridge_high_list_tbl_105 PROC PUBLIC
    mov r10d, 0
    mov r11d, 105
    jmp high_common
stub_bridge_high_list_tbl_105 ENDP

stub_bridge_high_list_tbl_106 PROC PUBLIC
    mov r10d, 0
    mov r11d, 106
    jmp high_common
stub_bridge_high_list_tbl_106 ENDP

stub_bridge_high_list_tbl_107 PROC PUBLIC
    mov r10d, 0
    mov r11d, 107
    jmp high_common
stub_bridge_high_list_tbl_107 ENDP

stub_bridge_high_list_tbl_108 PROC PUBLIC
    mov r10d, 0
    mov r11d, 108
    jmp high_common
stub_bridge_high_list_tbl_108 ENDP

stub_bridge_high_list_tbl_109 PROC PUBLIC
    mov r10d, 0
    mov r11d, 109
    jmp high_common
stub_bridge_high_list_tbl_109 ENDP

stub_bridge_high_list_tbl_110 PROC PUBLIC
    mov r10d, 0
    mov r11d, 110
    jmp high_common
stub_bridge_high_list_tbl_110 ENDP

stub_bridge_high_list_tbl_111 PROC PUBLIC
    mov r10d, 0
    mov r11d, 111
    jmp high_common
stub_bridge_high_list_tbl_111 ENDP

stub_bridge_high_list_tbl_112 PROC PUBLIC
    mov r10d, 0
    mov r11d, 112
    jmp high_common
stub_bridge_high_list_tbl_112 ENDP

stub_bridge_high_list_tbl_113 PROC PUBLIC
    mov r10d, 0
    mov r11d, 113
    jmp high_common
stub_bridge_high_list_tbl_113 ENDP

stub_bridge_high_list_tbl_114 PROC PUBLIC
    mov r10d, 0
    mov r11d, 114
    jmp high_common
stub_bridge_high_list_tbl_114 ENDP

stub_bridge_high_list_tbl_115 PROC PUBLIC
    mov r10d, 0
    mov r11d, 115
    jmp high_common
stub_bridge_high_list_tbl_115 ENDP

stub_bridge_high_list_tbl_116 PROC PUBLIC
    mov r10d, 0
    mov r11d, 116
    jmp high_common
stub_bridge_high_list_tbl_116 ENDP

stub_bridge_high_list_tbl_117 PROC PUBLIC
    mov r10d, 0
    mov r11d, 117
    jmp high_common
stub_bridge_high_list_tbl_117 ENDP

stub_bridge_high_list_tbl_118 PROC PUBLIC
    mov r10d, 0
    mov r11d, 118
    jmp high_common
stub_bridge_high_list_tbl_118 ENDP

stub_bridge_high_list_tbl_119 PROC PUBLIC
    mov r10d, 0
    mov r11d, 119
    jmp high_common
stub_bridge_high_list_tbl_119 ENDP

stub_bridge_high_list_tbl_120 PROC PUBLIC
    mov r10d, 0
    mov r11d, 120
    jmp high_common
stub_bridge_high_list_tbl_120 ENDP

stub_bridge_high_list_tbl_121 PROC PUBLIC
    mov r10d, 0
    mov r11d, 121
    jmp high_common
stub_bridge_high_list_tbl_121 ENDP

stub_bridge_high_list_tbl_122 PROC PUBLIC
    mov r10d, 0
    mov r11d, 122
    jmp high_common
stub_bridge_high_list_tbl_122 ENDP

stub_bridge_high_list_tbl_123 PROC PUBLIC
    mov r10d, 0
    mov r11d, 123
    jmp high_common
stub_bridge_high_list_tbl_123 ENDP

stub_bridge_high_list_tbl_124 PROC PUBLIC
    mov r10d, 0
    mov r11d, 124
    jmp high_common
stub_bridge_high_list_tbl_124 ENDP

stub_bridge_high_list_tbl_125 PROC PUBLIC
    mov r10d, 0
    mov r11d, 125
    jmp high_common
stub_bridge_high_list_tbl_125 ENDP

stub_bridge_high_list_tbl_126 PROC PUBLIC
    mov r10d, 0
    mov r11d, 126
    jmp high_common
stub_bridge_high_list_tbl_126 ENDP

stub_bridge_high_list_tbl_127 PROC PUBLIC
    mov r10d, 0
    mov r11d, 127
    jmp high_common
stub_bridge_high_list_tbl_127 ENDP

stub_bridge_high_list_tbl_128 PROC PUBLIC
    mov r10d, 0
    mov r11d, 128
    jmp high_common
stub_bridge_high_list_tbl_128 ENDP

stub_bridge_high_list_tbl_129 PROC PUBLIC
    mov r10d, 0
    mov r11d, 129
    jmp high_common
stub_bridge_high_list_tbl_129 ENDP

stub_bridge_high_list_tbl_130 PROC PUBLIC
    mov r10d, 0
    mov r11d, 130
    jmp high_common
stub_bridge_high_list_tbl_130 ENDP

stub_bridge_high_list_tbl_131 PROC PUBLIC
    mov r10d, 0
    mov r11d, 131
    jmp high_common
stub_bridge_high_list_tbl_131 ENDP

stub_bridge_high_list_tbl_132 PROC PUBLIC
    mov r10d, 0
    mov r11d, 132
    jmp high_common
stub_bridge_high_list_tbl_132 ENDP

stub_bridge_high_list_tbl_133 PROC PUBLIC
    mov r10d, 0
    mov r11d, 133
    jmp high_common
stub_bridge_high_list_tbl_133 ENDP

stub_bridge_high_list_tbl_134 PROC PUBLIC
    mov r10d, 0
    mov r11d, 134
    jmp high_common
stub_bridge_high_list_tbl_134 ENDP

stub_bridge_high_list_tbl_135 PROC PUBLIC
    mov r10d, 0
    mov r11d, 135
    jmp high_common
stub_bridge_high_list_tbl_135 ENDP

stub_bridge_high_list_tbl_136 PROC PUBLIC
    mov r10d, 0
    mov r11d, 136
    jmp high_common
stub_bridge_high_list_tbl_136 ENDP

stub_bridge_high_list_tbl_137 PROC PUBLIC
    mov r10d, 0
    mov r11d, 137
    jmp high_common
stub_bridge_high_list_tbl_137 ENDP

stub_bridge_high_list_tbl_138 PROC PUBLIC
    mov r10d, 0
    mov r11d, 138
    jmp high_common
stub_bridge_high_list_tbl_138 ENDP

stub_bridge_high_list_tbl_139 PROC PUBLIC
    mov r10d, 0
    mov r11d, 139
    jmp high_common
stub_bridge_high_list_tbl_139 ENDP

stub_bridge_high_list_tbl_140 PROC PUBLIC
    mov r10d, 0
    mov r11d, 140
    jmp high_common
stub_bridge_high_list_tbl_140 ENDP

stub_bridge_high_list_tbl_141 PROC PUBLIC
    mov r10d, 0
    mov r11d, 141
    jmp high_common
stub_bridge_high_list_tbl_141 ENDP

stub_bridge_high_list_tbl_142 PROC PUBLIC
    mov r10d, 0
    mov r11d, 142
    jmp high_common
stub_bridge_high_list_tbl_142 ENDP

stub_bridge_high_list_tbl_143 PROC PUBLIC
    mov r10d, 0
    mov r11d, 143
    jmp high_common
stub_bridge_high_list_tbl_143 ENDP

stub_bridge_high_list_tbl_144 PROC PUBLIC
    mov r10d, 0
    mov r11d, 144
    jmp high_common
stub_bridge_high_list_tbl_144 ENDP

stub_bridge_high_list_tbl_145 PROC PUBLIC
    mov r10d, 0
    mov r11d, 145
    jmp high_common
stub_bridge_high_list_tbl_145 ENDP

stub_bridge_high_list_tbl_146 PROC PUBLIC
    mov r10d, 0
    mov r11d, 146
    jmp high_common
stub_bridge_high_list_tbl_146 ENDP

stub_bridge_high_list_tbl_147 PROC PUBLIC
    mov r10d, 0
    mov r11d, 147
    jmp high_common
stub_bridge_high_list_tbl_147 ENDP

stub_bridge_high_list_tbl_148 PROC PUBLIC
    mov r10d, 0
    mov r11d, 148
    jmp high_common
stub_bridge_high_list_tbl_148 ENDP

stub_bridge_high_list_tbl_149 PROC PUBLIC
    mov r10d, 0
    mov r11d, 149
    jmp high_common
stub_bridge_high_list_tbl_149 ENDP

stub_bridge_high_list_tbl_150 PROC PUBLIC
    mov r10d, 0
    mov r11d, 150
    jmp high_common
stub_bridge_high_list_tbl_150 ENDP

stub_bridge_high_list_tbl_151 PROC PUBLIC
    mov r10d, 0
    mov r11d, 151
    jmp high_common
stub_bridge_high_list_tbl_151 ENDP

stub_bridge_high_list_tbl_152 PROC PUBLIC
    mov r10d, 0
    mov r11d, 152
    jmp high_common
stub_bridge_high_list_tbl_152 ENDP

stub_bridge_high_list_tbl_153 PROC PUBLIC
    mov r10d, 0
    mov r11d, 153
    jmp high_common
stub_bridge_high_list_tbl_153 ENDP

stub_bridge_high_list_tbl_154 PROC PUBLIC
    mov r10d, 0
    mov r11d, 154
    jmp high_common
stub_bridge_high_list_tbl_154 ENDP

stub_bridge_high_list_tbl_155 PROC PUBLIC
    mov r10d, 0
    mov r11d, 155
    jmp high_common
stub_bridge_high_list_tbl_155 ENDP

stub_bridge_high_list_tbl_156 PROC PUBLIC
    mov r10d, 0
    mov r11d, 156
    jmp high_common
stub_bridge_high_list_tbl_156 ENDP

stub_bridge_high_list_tbl_157 PROC PUBLIC
    mov r10d, 0
    mov r11d, 157
    jmp high_common
stub_bridge_high_list_tbl_157 ENDP

stub_bridge_high_list_tbl_158 PROC PUBLIC
    mov r10d, 0
    mov r11d, 158
    jmp high_common
stub_bridge_high_list_tbl_158 ENDP

stub_bridge_high_list_tbl_159 PROC PUBLIC
    mov r10d, 0
    mov r11d, 159
    jmp high_common
stub_bridge_high_list_tbl_159 ENDP

stub_bridge_high_queue_tbl_0 PROC PUBLIC
    mov r10d, 1
    mov r11d, 0
    jmp high_common
stub_bridge_high_queue_tbl_0 ENDP

stub_bridge_high_queue_tbl_1 PROC PUBLIC
    mov r10d, 1
    mov r11d, 1
    jmp high_common
stub_bridge_high_queue_tbl_1 ENDP

stub_bridge_high_queue_tbl_2 PROC PUBLIC
    mov r10d, 1
    mov r11d, 2
    jmp high_common
stub_bridge_high_queue_tbl_2 ENDP

stub_bridge_high_queue_tbl_3 PROC PUBLIC
    mov r10d, 1
    mov r11d, 3
    jmp high_common
stub_bridge_high_queue_tbl_3 ENDP

stub_bridge_high_queue_tbl_4 PROC PUBLIC
    mov r10d, 1
    mov r11d, 4
    jmp high_common
stub_bridge_high_queue_tbl_4 ENDP

stub_bridge_high_queue_tbl_5 PROC PUBLIC
    mov r10d, 1
    mov r11d, 5
    jmp high_common
stub_bridge_high_queue_tbl_5 ENDP

stub_bridge_high_queue_tbl_6 PROC PUBLIC
    mov r10d, 1
    mov r11d, 6
    jmp high_common
stub_bridge_high_queue_tbl_6 ENDP

stub_bridge_high_queue_tbl_7 PROC PUBLIC
    mov r10d, 1
    mov r11d, 7
    jmp high_common
stub_bridge_high_queue_tbl_7 ENDP

stub_bridge_high_queue_tbl_8 PROC PUBLIC
    mov r10d, 1
    mov r11d, 8
    jmp high_common
stub_bridge_high_queue_tbl_8 ENDP

stub_bridge_high_queue_tbl_9 PROC PUBLIC
    mov r10d, 1
    mov r11d, 9
    jmp high_common
stub_bridge_high_queue_tbl_9 ENDP

stub_bridge_high_queue_tbl_10 PROC PUBLIC
    mov r10d, 1
    mov r11d, 10
    jmp high_common
stub_bridge_high_queue_tbl_10 ENDP

stub_bridge_high_queue_tbl_11 PROC PUBLIC
    mov r10d, 1
    mov r11d, 11
    jmp high_common
stub_bridge_high_queue_tbl_11 ENDP

stub_bridge_high_queue_tbl_12 PROC PUBLIC
    mov r10d, 1
    mov r11d, 12
    jmp high_common
stub_bridge_high_queue_tbl_12 ENDP

stub_bridge_high_queue_tbl_13 PROC PUBLIC
    mov r10d, 1
    mov r11d, 13
    jmp high_common
stub_bridge_high_queue_tbl_13 ENDP

stub_bridge_high_queue_tbl_14 PROC PUBLIC
    mov r10d, 1
    mov r11d, 14
    jmp high_common
stub_bridge_high_queue_tbl_14 ENDP

stub_bridge_high_queue_tbl_15 PROC PUBLIC
    mov r10d, 1
    mov r11d, 15
    jmp high_common
stub_bridge_high_queue_tbl_15 ENDP

stub_bridge_high_queue_tbl_16 PROC PUBLIC
    mov r10d, 1
    mov r11d, 16
    jmp high_common
stub_bridge_high_queue_tbl_16 ENDP

stub_bridge_high_queue_tbl_17 PROC PUBLIC
    mov r10d, 1
    mov r11d, 17
    jmp high_common
stub_bridge_high_queue_tbl_17 ENDP

stub_bridge_high_queue_tbl_18 PROC PUBLIC
    mov r10d, 1
    mov r11d, 18
    jmp high_common
stub_bridge_high_queue_tbl_18 ENDP

stub_bridge_high_queue_tbl_19 PROC PUBLIC
    mov r10d, 1
    mov r11d, 19
    jmp high_common
stub_bridge_high_queue_tbl_19 ENDP

stub_bridge_high_queue_tbl_20 PROC PUBLIC
    mov r10d, 1
    mov r11d, 20
    jmp high_common
stub_bridge_high_queue_tbl_20 ENDP

stub_bridge_high_queue_tbl_21 PROC PUBLIC
    mov r10d, 1
    mov r11d, 21
    jmp high_common
stub_bridge_high_queue_tbl_21 ENDP

stub_bridge_high_queue_tbl_22 PROC PUBLIC
    mov r10d, 1
    mov r11d, 22
    jmp high_common
stub_bridge_high_queue_tbl_22 ENDP

stub_bridge_high_queue_tbl_23 PROC PUBLIC
    mov r10d, 1
    mov r11d, 23
    jmp high_common
stub_bridge_high_queue_tbl_23 ENDP

stub_bridge_high_queue_tbl_24 PROC PUBLIC
    mov r10d, 1
    mov r11d, 24
    jmp high_common
stub_bridge_high_queue_tbl_24 ENDP

stub_bridge_high_queue_tbl_25 PROC PUBLIC
    mov r10d, 1
    mov r11d, 25
    jmp high_common
stub_bridge_high_queue_tbl_25 ENDP

stub_bridge_high_queue_tbl_26 PROC PUBLIC
    mov r10d, 1
    mov r11d, 26
    jmp high_common
stub_bridge_high_queue_tbl_26 ENDP

stub_bridge_high_queue_tbl_27 PROC PUBLIC
    mov r10d, 1
    mov r11d, 27
    jmp high_common
stub_bridge_high_queue_tbl_27 ENDP

stub_bridge_high_queue_tbl_28 PROC PUBLIC
    mov r10d, 1
    mov r11d, 28
    jmp high_common
stub_bridge_high_queue_tbl_28 ENDP

stub_bridge_high_queue_tbl_29 PROC PUBLIC
    mov r10d, 1
    mov r11d, 29
    jmp high_common
stub_bridge_high_queue_tbl_29 ENDP

stub_bridge_high_queue_tbl_30 PROC PUBLIC
    mov r10d, 1
    mov r11d, 30
    jmp high_common
stub_bridge_high_queue_tbl_30 ENDP

stub_bridge_high_queue_tbl_31 PROC PUBLIC
    mov r10d, 1
    mov r11d, 31
    jmp high_common
stub_bridge_high_queue_tbl_31 ENDP

stub_bridge_high_queue_tbl_32 PROC PUBLIC
    mov r10d, 1
    mov r11d, 32
    jmp high_common
stub_bridge_high_queue_tbl_32 ENDP

stub_bridge_high_queue_tbl_33 PROC PUBLIC
    mov r10d, 1
    mov r11d, 33
    jmp high_common
stub_bridge_high_queue_tbl_33 ENDP

stub_bridge_high_queue_tbl_34 PROC PUBLIC
    mov r10d, 1
    mov r11d, 34
    jmp high_common
stub_bridge_high_queue_tbl_34 ENDP

stub_bridge_high_queue_tbl_35 PROC PUBLIC
    mov r10d, 1
    mov r11d, 35
    jmp high_common
stub_bridge_high_queue_tbl_35 ENDP

stub_bridge_high_queue_tbl_36 PROC PUBLIC
    mov r10d, 1
    mov r11d, 36
    jmp high_common
stub_bridge_high_queue_tbl_36 ENDP

stub_bridge_high_queue_tbl_37 PROC PUBLIC
    mov r10d, 1
    mov r11d, 37
    jmp high_common
stub_bridge_high_queue_tbl_37 ENDP

stub_bridge_high_queue_tbl_38 PROC PUBLIC
    mov r10d, 1
    mov r11d, 38
    jmp high_common
stub_bridge_high_queue_tbl_38 ENDP

stub_bridge_high_queue_tbl_39 PROC PUBLIC
    mov r10d, 1
    mov r11d, 39
    jmp high_common
stub_bridge_high_queue_tbl_39 ENDP

stub_bridge_high_queue_tbl_40 PROC PUBLIC
    mov r10d, 1
    mov r11d, 40
    jmp high_common
stub_bridge_high_queue_tbl_40 ENDP

stub_bridge_high_queue_tbl_41 PROC PUBLIC
    mov r10d, 1
    mov r11d, 41
    jmp high_common
stub_bridge_high_queue_tbl_41 ENDP

stub_bridge_high_queue_tbl_42 PROC PUBLIC
    mov r10d, 1
    mov r11d, 42
    jmp high_common
stub_bridge_high_queue_tbl_42 ENDP

stub_bridge_high_queue_tbl_43 PROC PUBLIC
    mov r10d, 1
    mov r11d, 43
    jmp high_common
stub_bridge_high_queue_tbl_43 ENDP

stub_bridge_high_queue_tbl_44 PROC PUBLIC
    mov r10d, 1
    mov r11d, 44
    jmp high_common
stub_bridge_high_queue_tbl_44 ENDP

stub_bridge_high_queue_tbl_45 PROC PUBLIC
    mov r10d, 1
    mov r11d, 45
    jmp high_common
stub_bridge_high_queue_tbl_45 ENDP

stub_bridge_high_queue_tbl_46 PROC PUBLIC
    mov r10d, 1
    mov r11d, 46
    jmp high_common
stub_bridge_high_queue_tbl_46 ENDP

stub_bridge_high_queue_tbl_47 PROC PUBLIC
    mov r10d, 1
    mov r11d, 47
    jmp high_common
stub_bridge_high_queue_tbl_47 ENDP

stub_bridge_high_queue_tbl_48 PROC PUBLIC
    mov r10d, 1
    mov r11d, 48
    jmp high_common
stub_bridge_high_queue_tbl_48 ENDP

stub_bridge_high_queue_tbl_49 PROC PUBLIC
    mov r10d, 1
    mov r11d, 49
    jmp high_common
stub_bridge_high_queue_tbl_49 ENDP

stub_bridge_high_queue_tbl_50 PROC PUBLIC
    mov r10d, 1
    mov r11d, 50
    jmp high_common
stub_bridge_high_queue_tbl_50 ENDP

stub_bridge_high_queue_tbl_51 PROC PUBLIC
    mov r10d, 1
    mov r11d, 51
    jmp high_common
stub_bridge_high_queue_tbl_51 ENDP

stub_bridge_high_queue_tbl_52 PROC PUBLIC
    mov r10d, 1
    mov r11d, 52
    jmp high_common
stub_bridge_high_queue_tbl_52 ENDP

stub_bridge_high_queue_tbl_53 PROC PUBLIC
    mov r10d, 1
    mov r11d, 53
    jmp high_common
stub_bridge_high_queue_tbl_53 ENDP

stub_bridge_high_queue_tbl_54 PROC PUBLIC
    mov r10d, 1
    mov r11d, 54
    jmp high_common
stub_bridge_high_queue_tbl_54 ENDP

stub_bridge_high_queue_tbl_55 PROC PUBLIC
    mov r10d, 1
    mov r11d, 55
    jmp high_common
stub_bridge_high_queue_tbl_55 ENDP

stub_bridge_high_queue_tbl_56 PROC PUBLIC
    mov r10d, 1
    mov r11d, 56
    jmp high_common
stub_bridge_high_queue_tbl_56 ENDP

stub_bridge_high_queue_tbl_57 PROC PUBLIC
    mov r10d, 1
    mov r11d, 57
    jmp high_common
stub_bridge_high_queue_tbl_57 ENDP

stub_bridge_high_queue_tbl_58 PROC PUBLIC
    mov r10d, 1
    mov r11d, 58
    jmp high_common
stub_bridge_high_queue_tbl_58 ENDP

stub_bridge_high_queue_tbl_59 PROC PUBLIC
    mov r10d, 1
    mov r11d, 59
    jmp high_common
stub_bridge_high_queue_tbl_59 ENDP

stub_bridge_high_queue_tbl_60 PROC PUBLIC
    mov r10d, 1
    mov r11d, 60
    jmp high_common
stub_bridge_high_queue_tbl_60 ENDP

stub_bridge_high_queue_tbl_61 PROC PUBLIC
    mov r10d, 1
    mov r11d, 61
    jmp high_common
stub_bridge_high_queue_tbl_61 ENDP

stub_bridge_high_queue_tbl_62 PROC PUBLIC
    mov r10d, 1
    mov r11d, 62
    jmp high_common
stub_bridge_high_queue_tbl_62 ENDP

stub_bridge_high_queue_tbl_63 PROC PUBLIC
    mov r10d, 1
    mov r11d, 63
    jmp high_common
stub_bridge_high_queue_tbl_63 ENDP

stub_bridge_high_queue_tbl_64 PROC PUBLIC
    mov r10d, 1
    mov r11d, 64
    jmp high_common
stub_bridge_high_queue_tbl_64 ENDP

stub_bridge_high_queue_tbl_65 PROC PUBLIC
    mov r10d, 1
    mov r11d, 65
    jmp high_common
stub_bridge_high_queue_tbl_65 ENDP

stub_bridge_high_queue_tbl_66 PROC PUBLIC
    mov r10d, 1
    mov r11d, 66
    jmp high_common
stub_bridge_high_queue_tbl_66 ENDP

stub_bridge_high_queue_tbl_67 PROC PUBLIC
    mov r10d, 1
    mov r11d, 67
    jmp high_common
stub_bridge_high_queue_tbl_67 ENDP

stub_bridge_high_queue_tbl_68 PROC PUBLIC
    mov r10d, 1
    mov r11d, 68
    jmp high_common
stub_bridge_high_queue_tbl_68 ENDP

stub_bridge_high_queue_tbl_69 PROC PUBLIC
    mov r10d, 1
    mov r11d, 69
    jmp high_common
stub_bridge_high_queue_tbl_69 ENDP

stub_bridge_high_queue_tbl_70 PROC PUBLIC
    mov r10d, 1
    mov r11d, 70
    jmp high_common
stub_bridge_high_queue_tbl_70 ENDP

stub_bridge_high_queue_tbl_71 PROC PUBLIC
    mov r10d, 1
    mov r11d, 71
    jmp high_common
stub_bridge_high_queue_tbl_71 ENDP

stub_bridge_high_queue_tbl_72 PROC PUBLIC
    mov r10d, 1
    mov r11d, 72
    jmp high_common
stub_bridge_high_queue_tbl_72 ENDP

stub_bridge_high_queue_tbl_73 PROC PUBLIC
    mov r10d, 1
    mov r11d, 73
    jmp high_common
stub_bridge_high_queue_tbl_73 ENDP

stub_bridge_high_queue_tbl_74 PROC PUBLIC
    mov r10d, 1
    mov r11d, 74
    jmp high_common
stub_bridge_high_queue_tbl_74 ENDP

stub_bridge_high_queue_tbl_75 PROC PUBLIC
    mov r10d, 1
    mov r11d, 75
    jmp high_common
stub_bridge_high_queue_tbl_75 ENDP

stub_bridge_high_queue_tbl_76 PROC PUBLIC
    mov r10d, 1
    mov r11d, 76
    jmp high_common
stub_bridge_high_queue_tbl_76 ENDP

stub_bridge_high_queue_tbl_77 PROC PUBLIC
    mov r10d, 1
    mov r11d, 77
    jmp high_common
stub_bridge_high_queue_tbl_77 ENDP

stub_bridge_high_queue_tbl_78 PROC PUBLIC
    mov r10d, 1
    mov r11d, 78
    jmp high_common
stub_bridge_high_queue_tbl_78 ENDP

stub_bridge_high_queue_tbl_79 PROC PUBLIC
    mov r10d, 1
    mov r11d, 79
    jmp high_common
stub_bridge_high_queue_tbl_79 ENDP

stub_bridge_high_queue_tbl_80 PROC PUBLIC
    mov r10d, 1
    mov r11d, 80
    jmp high_common
stub_bridge_high_queue_tbl_80 ENDP

stub_bridge_high_queue_tbl_81 PROC PUBLIC
    mov r10d, 1
    mov r11d, 81
    jmp high_common
stub_bridge_high_queue_tbl_81 ENDP

stub_bridge_high_queue_tbl_82 PROC PUBLIC
    mov r10d, 1
    mov r11d, 82
    jmp high_common
stub_bridge_high_queue_tbl_82 ENDP

stub_bridge_high_queue_tbl_83 PROC PUBLIC
    mov r10d, 1
    mov r11d, 83
    jmp high_common
stub_bridge_high_queue_tbl_83 ENDP

stub_bridge_high_queue_tbl_84 PROC PUBLIC
    mov r10d, 1
    mov r11d, 84
    jmp high_common
stub_bridge_high_queue_tbl_84 ENDP

stub_bridge_high_queue_tbl_85 PROC PUBLIC
    mov r10d, 1
    mov r11d, 85
    jmp high_common
stub_bridge_high_queue_tbl_85 ENDP

stub_bridge_high_queue_tbl_86 PROC PUBLIC
    mov r10d, 1
    mov r11d, 86
    jmp high_common
stub_bridge_high_queue_tbl_86 ENDP

stub_bridge_high_queue_tbl_87 PROC PUBLIC
    mov r10d, 1
    mov r11d, 87
    jmp high_common
stub_bridge_high_queue_tbl_87 ENDP

stub_bridge_high_queue_tbl_88 PROC PUBLIC
    mov r10d, 1
    mov r11d, 88
    jmp high_common
stub_bridge_high_queue_tbl_88 ENDP

stub_bridge_high_queue_tbl_89 PROC PUBLIC
    mov r10d, 1
    mov r11d, 89
    jmp high_common
stub_bridge_high_queue_tbl_89 ENDP

stub_bridge_high_queue_tbl_90 PROC PUBLIC
    mov r10d, 1
    mov r11d, 90
    jmp high_common
stub_bridge_high_queue_tbl_90 ENDP

stub_bridge_high_queue_tbl_91 PROC PUBLIC
    mov r10d, 1
    mov r11d, 91
    jmp high_common
stub_bridge_high_queue_tbl_91 ENDP

stub_bridge_high_queue_tbl_92 PROC PUBLIC
    mov r10d, 1
    mov r11d, 92
    jmp high_common
stub_bridge_high_queue_tbl_92 ENDP

stub_bridge_high_queue_tbl_93 PROC PUBLIC
    mov r10d, 1
    mov r11d, 93
    jmp high_common
stub_bridge_high_queue_tbl_93 ENDP

stub_bridge_high_queue_tbl_94 PROC PUBLIC
    mov r10d, 1
    mov r11d, 94
    jmp high_common
stub_bridge_high_queue_tbl_94 ENDP

stub_bridge_high_queue_tbl_95 PROC PUBLIC
    mov r10d, 1
    mov r11d, 95
    jmp high_common
stub_bridge_high_queue_tbl_95 ENDP

stub_bridge_high_queue_tbl_96 PROC PUBLIC
    mov r10d, 1
    mov r11d, 96
    jmp high_common
stub_bridge_high_queue_tbl_96 ENDP

stub_bridge_high_queue_tbl_97 PROC PUBLIC
    mov r10d, 1
    mov r11d, 97
    jmp high_common
stub_bridge_high_queue_tbl_97 ENDP

stub_bridge_high_queue_tbl_98 PROC PUBLIC
    mov r10d, 1
    mov r11d, 98
    jmp high_common
stub_bridge_high_queue_tbl_98 ENDP

stub_bridge_high_queue_tbl_99 PROC PUBLIC
    mov r10d, 1
    mov r11d, 99
    jmp high_common
stub_bridge_high_queue_tbl_99 ENDP

stub_bridge_high_queue_tbl_100 PROC PUBLIC
    mov r10d, 1
    mov r11d, 100
    jmp high_common
stub_bridge_high_queue_tbl_100 ENDP

stub_bridge_high_queue_tbl_101 PROC PUBLIC
    mov r10d, 1
    mov r11d, 101
    jmp high_common
stub_bridge_high_queue_tbl_101 ENDP

stub_bridge_high_queue_tbl_102 PROC PUBLIC
    mov r10d, 1
    mov r11d, 102
    jmp high_common
stub_bridge_high_queue_tbl_102 ENDP

stub_bridge_high_queue_tbl_103 PROC PUBLIC
    mov r10d, 1
    mov r11d, 103
    jmp high_common
stub_bridge_high_queue_tbl_103 ENDP

stub_bridge_high_queue_tbl_104 PROC PUBLIC
    mov r10d, 1
    mov r11d, 104
    jmp high_common
stub_bridge_high_queue_tbl_104 ENDP

stub_bridge_high_queue_tbl_105 PROC PUBLIC
    mov r10d, 1
    mov r11d, 105
    jmp high_common
stub_bridge_high_queue_tbl_105 ENDP

stub_bridge_high_queue_tbl_106 PROC PUBLIC
    mov r10d, 1
    mov r11d, 106
    jmp high_common
stub_bridge_high_queue_tbl_106 ENDP

stub_bridge_high_queue_tbl_107 PROC PUBLIC
    mov r10d, 1
    mov r11d, 107
    jmp high_common
stub_bridge_high_queue_tbl_107 ENDP

stub_bridge_high_queue_tbl_108 PROC PUBLIC
    mov r10d, 1
    mov r11d, 108
    jmp high_common
stub_bridge_high_queue_tbl_108 ENDP

stub_bridge_high_queue_tbl_109 PROC PUBLIC
    mov r10d, 1
    mov r11d, 109
    jmp high_common
stub_bridge_high_queue_tbl_109 ENDP

stub_bridge_high_queue_tbl_110 PROC PUBLIC
    mov r10d, 1
    mov r11d, 110
    jmp high_common
stub_bridge_high_queue_tbl_110 ENDP

stub_bridge_high_queue_tbl_111 PROC PUBLIC
    mov r10d, 1
    mov r11d, 111
    jmp high_common
stub_bridge_high_queue_tbl_111 ENDP

stub_bridge_high_queue_tbl_112 PROC PUBLIC
    mov r10d, 1
    mov r11d, 112
    jmp high_common
stub_bridge_high_queue_tbl_112 ENDP

stub_bridge_high_queue_tbl_113 PROC PUBLIC
    mov r10d, 1
    mov r11d, 113
    jmp high_common
stub_bridge_high_queue_tbl_113 ENDP

stub_bridge_high_queue_tbl_114 PROC PUBLIC
    mov r10d, 1
    mov r11d, 114
    jmp high_common
stub_bridge_high_queue_tbl_114 ENDP

stub_bridge_high_queue_tbl_115 PROC PUBLIC
    mov r10d, 1
    mov r11d, 115
    jmp high_common
stub_bridge_high_queue_tbl_115 ENDP

stub_bridge_high_queue_tbl_116 PROC PUBLIC
    mov r10d, 1
    mov r11d, 116
    jmp high_common
stub_bridge_high_queue_tbl_116 ENDP

stub_bridge_high_queue_tbl_117 PROC PUBLIC
    mov r10d, 1
    mov r11d, 117
    jmp high_common
stub_bridge_high_queue_tbl_117 ENDP

stub_bridge_high_queue_tbl_118 PROC PUBLIC
    mov r10d, 1
    mov r11d, 118
    jmp high_common
stub_bridge_high_queue_tbl_118 ENDP

stub_bridge_high_queue_tbl_119 PROC PUBLIC
    mov r10d, 1
    mov r11d, 119
    jmp high_common
stub_bridge_high_queue_tbl_119 ENDP

stub_bridge_high_queue_tbl_120 PROC PUBLIC
    mov r10d, 1
    mov r11d, 120
    jmp high_common
stub_bridge_high_queue_tbl_120 ENDP

stub_bridge_high_queue_tbl_121 PROC PUBLIC
    mov r10d, 1
    mov r11d, 121
    jmp high_common
stub_bridge_high_queue_tbl_121 ENDP

stub_bridge_high_queue_tbl_122 PROC PUBLIC
    mov r10d, 1
    mov r11d, 122
    jmp high_common
stub_bridge_high_queue_tbl_122 ENDP

stub_bridge_high_queue_tbl_123 PROC PUBLIC
    mov r10d, 1
    mov r11d, 123
    jmp high_common
stub_bridge_high_queue_tbl_123 ENDP

stub_bridge_high_queue_tbl_124 PROC PUBLIC
    mov r10d, 1
    mov r11d, 124
    jmp high_common
stub_bridge_high_queue_tbl_124 ENDP

stub_bridge_high_queue_tbl_125 PROC PUBLIC
    mov r10d, 1
    mov r11d, 125
    jmp high_common
stub_bridge_high_queue_tbl_125 ENDP

stub_bridge_high_queue_tbl_126 PROC PUBLIC
    mov r10d, 1
    mov r11d, 126
    jmp high_common
stub_bridge_high_queue_tbl_126 ENDP

stub_bridge_high_queue_tbl_127 PROC PUBLIC
    mov r10d, 1
    mov r11d, 127
    jmp high_common
stub_bridge_high_queue_tbl_127 ENDP

stub_bridge_high_queue_tbl_128 PROC PUBLIC
    mov r10d, 1
    mov r11d, 128
    jmp high_common
stub_bridge_high_queue_tbl_128 ENDP

stub_bridge_high_queue_tbl_129 PROC PUBLIC
    mov r10d, 1
    mov r11d, 129
    jmp high_common
stub_bridge_high_queue_tbl_129 ENDP

stub_bridge_high_queue_tbl_130 PROC PUBLIC
    mov r10d, 1
    mov r11d, 130
    jmp high_common
stub_bridge_high_queue_tbl_130 ENDP

stub_bridge_high_queue_tbl_131 PROC PUBLIC
    mov r10d, 1
    mov r11d, 131
    jmp high_common
stub_bridge_high_queue_tbl_131 ENDP

stub_bridge_high_queue_tbl_132 PROC PUBLIC
    mov r10d, 1
    mov r11d, 132
    jmp high_common
stub_bridge_high_queue_tbl_132 ENDP

stub_bridge_high_queue_tbl_133 PROC PUBLIC
    mov r10d, 1
    mov r11d, 133
    jmp high_common
stub_bridge_high_queue_tbl_133 ENDP

stub_bridge_high_queue_tbl_134 PROC PUBLIC
    mov r10d, 1
    mov r11d, 134
    jmp high_common
stub_bridge_high_queue_tbl_134 ENDP

stub_bridge_high_queue_tbl_135 PROC PUBLIC
    mov r10d, 1
    mov r11d, 135
    jmp high_common
stub_bridge_high_queue_tbl_135 ENDP

stub_bridge_high_queue_tbl_136 PROC PUBLIC
    mov r10d, 1
    mov r11d, 136
    jmp high_common
stub_bridge_high_queue_tbl_136 ENDP

stub_bridge_high_queue_tbl_137 PROC PUBLIC
    mov r10d, 1
    mov r11d, 137
    jmp high_common
stub_bridge_high_queue_tbl_137 ENDP

stub_bridge_high_queue_tbl_138 PROC PUBLIC
    mov r10d, 1
    mov r11d, 138
    jmp high_common
stub_bridge_high_queue_tbl_138 ENDP

stub_bridge_high_queue_tbl_139 PROC PUBLIC
    mov r10d, 1
    mov r11d, 139
    jmp high_common
stub_bridge_high_queue_tbl_139 ENDP

stub_bridge_high_queue_tbl_140 PROC PUBLIC
    mov r10d, 1
    mov r11d, 140
    jmp high_common
stub_bridge_high_queue_tbl_140 ENDP

stub_bridge_high_queue_tbl_141 PROC PUBLIC
    mov r10d, 1
    mov r11d, 141
    jmp high_common
stub_bridge_high_queue_tbl_141 ENDP

stub_bridge_high_queue_tbl_142 PROC PUBLIC
    mov r10d, 1
    mov r11d, 142
    jmp high_common
stub_bridge_high_queue_tbl_142 ENDP

stub_bridge_high_queue_tbl_143 PROC PUBLIC
    mov r10d, 1
    mov r11d, 143
    jmp high_common
stub_bridge_high_queue_tbl_143 ENDP

stub_bridge_high_queue_tbl_144 PROC PUBLIC
    mov r10d, 1
    mov r11d, 144
    jmp high_common
stub_bridge_high_queue_tbl_144 ENDP

stub_bridge_high_queue_tbl_145 PROC PUBLIC
    mov r10d, 1
    mov r11d, 145
    jmp high_common
stub_bridge_high_queue_tbl_145 ENDP

stub_bridge_high_queue_tbl_146 PROC PUBLIC
    mov r10d, 1
    mov r11d, 146
    jmp high_common
stub_bridge_high_queue_tbl_146 ENDP

stub_bridge_high_queue_tbl_147 PROC PUBLIC
    mov r10d, 1
    mov r11d, 147
    jmp high_common
stub_bridge_high_queue_tbl_147 ENDP

stub_bridge_high_queue_tbl_148 PROC PUBLIC
    mov r10d, 1
    mov r11d, 148
    jmp high_common
stub_bridge_high_queue_tbl_148 ENDP

stub_bridge_high_queue_tbl_149 PROC PUBLIC
    mov r10d, 1
    mov r11d, 149
    jmp high_common
stub_bridge_high_queue_tbl_149 ENDP

stub_bridge_high_queue_tbl_150 PROC PUBLIC
    mov r10d, 1
    mov r11d, 150
    jmp high_common
stub_bridge_high_queue_tbl_150 ENDP

stub_bridge_high_queue_tbl_151 PROC PUBLIC
    mov r10d, 1
    mov r11d, 151
    jmp high_common
stub_bridge_high_queue_tbl_151 ENDP

stub_bridge_high_queue_tbl_152 PROC PUBLIC
    mov r10d, 1
    mov r11d, 152
    jmp high_common
stub_bridge_high_queue_tbl_152 ENDP

stub_bridge_high_queue_tbl_153 PROC PUBLIC
    mov r10d, 1
    mov r11d, 153
    jmp high_common
stub_bridge_high_queue_tbl_153 ENDP

stub_bridge_high_queue_tbl_154 PROC PUBLIC
    mov r10d, 1
    mov r11d, 154
    jmp high_common
stub_bridge_high_queue_tbl_154 ENDP

stub_bridge_high_queue_tbl_155 PROC PUBLIC
    mov r10d, 1
    mov r11d, 155
    jmp high_common
stub_bridge_high_queue_tbl_155 ENDP

stub_bridge_high_queue_tbl_156 PROC PUBLIC
    mov r10d, 1
    mov r11d, 156
    jmp high_common
stub_bridge_high_queue_tbl_156 ENDP

stub_bridge_high_queue_tbl_157 PROC PUBLIC
    mov r10d, 1
    mov r11d, 157
    jmp high_common
stub_bridge_high_queue_tbl_157 ENDP

stub_bridge_high_queue_tbl_158 PROC PUBLIC
    mov r10d, 1
    mov r11d, 158
    jmp high_common
stub_bridge_high_queue_tbl_158 ENDP

stub_bridge_high_queue_tbl_159 PROC PUBLIC
    mov r10d, 1
    mov r11d, 159
    jmp high_common
stub_bridge_high_queue_tbl_159 ENDP

stub_bridge_high_fence_tbl_0 PROC PUBLIC
    mov r10d, 2
    mov r11d, 0
    jmp high_common
stub_bridge_high_fence_tbl_0 ENDP

stub_bridge_high_fence_tbl_1 PROC PUBLIC
    mov r10d, 2
    mov r11d, 1
    jmp high_common
stub_bridge_high_fence_tbl_1 ENDP

stub_bridge_high_fence_tbl_2 PROC PUBLIC
    mov r10d, 2
    mov r11d, 2
    jmp high_common
stub_bridge_high_fence_tbl_2 ENDP

stub_bridge_high_fence_tbl_3 PROC PUBLIC
    mov r10d, 2
    mov r11d, 3
    jmp high_common
stub_bridge_high_fence_tbl_3 ENDP

stub_bridge_high_fence_tbl_4 PROC PUBLIC
    mov r10d, 2
    mov r11d, 4
    jmp high_common
stub_bridge_high_fence_tbl_4 ENDP

stub_bridge_high_fence_tbl_5 PROC PUBLIC
    mov r10d, 2
    mov r11d, 5
    jmp high_common
stub_bridge_high_fence_tbl_5 ENDP

stub_bridge_high_fence_tbl_6 PROC PUBLIC
    mov r10d, 2
    mov r11d, 6
    jmp high_common
stub_bridge_high_fence_tbl_6 ENDP

stub_bridge_high_fence_tbl_7 PROC PUBLIC
    mov r10d, 2
    mov r11d, 7
    jmp high_common
stub_bridge_high_fence_tbl_7 ENDP

stub_bridge_high_fence_tbl_8 PROC PUBLIC
    mov r10d, 2
    mov r11d, 8
    jmp high_common
stub_bridge_high_fence_tbl_8 ENDP

stub_bridge_high_fence_tbl_9 PROC PUBLIC
    mov r10d, 2
    mov r11d, 9
    jmp high_common
stub_bridge_high_fence_tbl_9 ENDP

stub_bridge_high_fence_tbl_10 PROC PUBLIC
    mov r10d, 2
    mov r11d, 10
    jmp high_common
stub_bridge_high_fence_tbl_10 ENDP

stub_bridge_high_fence_tbl_11 PROC PUBLIC
    mov r10d, 2
    mov r11d, 11
    jmp high_common
stub_bridge_high_fence_tbl_11 ENDP

stub_bridge_high_fence_tbl_12 PROC PUBLIC
    mov r10d, 2
    mov r11d, 12
    jmp high_common
stub_bridge_high_fence_tbl_12 ENDP

stub_bridge_high_fence_tbl_13 PROC PUBLIC
    mov r10d, 2
    mov r11d, 13
    jmp high_common
stub_bridge_high_fence_tbl_13 ENDP

stub_bridge_high_fence_tbl_14 PROC PUBLIC
    mov r10d, 2
    mov r11d, 14
    jmp high_common
stub_bridge_high_fence_tbl_14 ENDP

stub_bridge_high_fence_tbl_15 PROC PUBLIC
    mov r10d, 2
    mov r11d, 15
    jmp high_common
stub_bridge_high_fence_tbl_15 ENDP

stub_bridge_high_fence_tbl_16 PROC PUBLIC
    mov r10d, 2
    mov r11d, 16
    jmp high_common
stub_bridge_high_fence_tbl_16 ENDP

stub_bridge_high_fence_tbl_17 PROC PUBLIC
    mov r10d, 2
    mov r11d, 17
    jmp high_common
stub_bridge_high_fence_tbl_17 ENDP

stub_bridge_high_fence_tbl_18 PROC PUBLIC
    mov r10d, 2
    mov r11d, 18
    jmp high_common
stub_bridge_high_fence_tbl_18 ENDP

stub_bridge_high_fence_tbl_19 PROC PUBLIC
    mov r10d, 2
    mov r11d, 19
    jmp high_common
stub_bridge_high_fence_tbl_19 ENDP

stub_bridge_high_fence_tbl_20 PROC PUBLIC
    mov r10d, 2
    mov r11d, 20
    jmp high_common
stub_bridge_high_fence_tbl_20 ENDP

stub_bridge_high_fence_tbl_21 PROC PUBLIC
    mov r10d, 2
    mov r11d, 21
    jmp high_common
stub_bridge_high_fence_tbl_21 ENDP

stub_bridge_high_fence_tbl_22 PROC PUBLIC
    mov r10d, 2
    mov r11d, 22
    jmp high_common
stub_bridge_high_fence_tbl_22 ENDP

stub_bridge_high_fence_tbl_23 PROC PUBLIC
    mov r10d, 2
    mov r11d, 23
    jmp high_common
stub_bridge_high_fence_tbl_23 ENDP

stub_bridge_high_fence_tbl_24 PROC PUBLIC
    mov r10d, 2
    mov r11d, 24
    jmp high_common
stub_bridge_high_fence_tbl_24 ENDP

stub_bridge_high_fence_tbl_25 PROC PUBLIC
    mov r10d, 2
    mov r11d, 25
    jmp high_common
stub_bridge_high_fence_tbl_25 ENDP

stub_bridge_high_fence_tbl_26 PROC PUBLIC
    mov r10d, 2
    mov r11d, 26
    jmp high_common
stub_bridge_high_fence_tbl_26 ENDP

stub_bridge_high_fence_tbl_27 PROC PUBLIC
    mov r10d, 2
    mov r11d, 27
    jmp high_common
stub_bridge_high_fence_tbl_27 ENDP

stub_bridge_high_fence_tbl_28 PROC PUBLIC
    mov r10d, 2
    mov r11d, 28
    jmp high_common
stub_bridge_high_fence_tbl_28 ENDP

stub_bridge_high_fence_tbl_29 PROC PUBLIC
    mov r10d, 2
    mov r11d, 29
    jmp high_common
stub_bridge_high_fence_tbl_29 ENDP

stub_bridge_high_fence_tbl_30 PROC PUBLIC
    mov r10d, 2
    mov r11d, 30
    jmp high_common
stub_bridge_high_fence_tbl_30 ENDP

stub_bridge_high_fence_tbl_31 PROC PUBLIC
    mov r10d, 2
    mov r11d, 31
    jmp high_common
stub_bridge_high_fence_tbl_31 ENDP

stub_bridge_high_fence_tbl_32 PROC PUBLIC
    mov r10d, 2
    mov r11d, 32
    jmp high_common
stub_bridge_high_fence_tbl_32 ENDP

stub_bridge_high_fence_tbl_33 PROC PUBLIC
    mov r10d, 2
    mov r11d, 33
    jmp high_common
stub_bridge_high_fence_tbl_33 ENDP

stub_bridge_high_fence_tbl_34 PROC PUBLIC
    mov r10d, 2
    mov r11d, 34
    jmp high_common
stub_bridge_high_fence_tbl_34 ENDP

stub_bridge_high_fence_tbl_35 PROC PUBLIC
    mov r10d, 2
    mov r11d, 35
    jmp high_common
stub_bridge_high_fence_tbl_35 ENDP

stub_bridge_high_fence_tbl_36 PROC PUBLIC
    mov r10d, 2
    mov r11d, 36
    jmp high_common
stub_bridge_high_fence_tbl_36 ENDP

stub_bridge_high_fence_tbl_37 PROC PUBLIC
    mov r10d, 2
    mov r11d, 37
    jmp high_common
stub_bridge_high_fence_tbl_37 ENDP

stub_bridge_high_fence_tbl_38 PROC PUBLIC
    mov r10d, 2
    mov r11d, 38
    jmp high_common
stub_bridge_high_fence_tbl_38 ENDP

stub_bridge_high_fence_tbl_39 PROC PUBLIC
    mov r10d, 2
    mov r11d, 39
    jmp high_common
stub_bridge_high_fence_tbl_39 ENDP

stub_bridge_high_fence_tbl_40 PROC PUBLIC
    mov r10d, 2
    mov r11d, 40
    jmp high_common
stub_bridge_high_fence_tbl_40 ENDP

stub_bridge_high_fence_tbl_41 PROC PUBLIC
    mov r10d, 2
    mov r11d, 41
    jmp high_common
stub_bridge_high_fence_tbl_41 ENDP

stub_bridge_high_fence_tbl_42 PROC PUBLIC
    mov r10d, 2
    mov r11d, 42
    jmp high_common
stub_bridge_high_fence_tbl_42 ENDP

stub_bridge_high_fence_tbl_43 PROC PUBLIC
    mov r10d, 2
    mov r11d, 43
    jmp high_common
stub_bridge_high_fence_tbl_43 ENDP

stub_bridge_high_fence_tbl_44 PROC PUBLIC
    mov r10d, 2
    mov r11d, 44
    jmp high_common
stub_bridge_high_fence_tbl_44 ENDP

stub_bridge_high_fence_tbl_45 PROC PUBLIC
    mov r10d, 2
    mov r11d, 45
    jmp high_common
stub_bridge_high_fence_tbl_45 ENDP

stub_bridge_high_fence_tbl_46 PROC PUBLIC
    mov r10d, 2
    mov r11d, 46
    jmp high_common
stub_bridge_high_fence_tbl_46 ENDP

stub_bridge_high_fence_tbl_47 PROC PUBLIC
    mov r10d, 2
    mov r11d, 47
    jmp high_common
stub_bridge_high_fence_tbl_47 ENDP

stub_bridge_high_fence_tbl_48 PROC PUBLIC
    mov r10d, 2
    mov r11d, 48
    jmp high_common
stub_bridge_high_fence_tbl_48 ENDP

stub_bridge_high_fence_tbl_49 PROC PUBLIC
    mov r10d, 2
    mov r11d, 49
    jmp high_common
stub_bridge_high_fence_tbl_49 ENDP

stub_bridge_high_fence_tbl_50 PROC PUBLIC
    mov r10d, 2
    mov r11d, 50
    jmp high_common
stub_bridge_high_fence_tbl_50 ENDP

stub_bridge_high_fence_tbl_51 PROC PUBLIC
    mov r10d, 2
    mov r11d, 51
    jmp high_common
stub_bridge_high_fence_tbl_51 ENDP

stub_bridge_high_fence_tbl_52 PROC PUBLIC
    mov r10d, 2
    mov r11d, 52
    jmp high_common
stub_bridge_high_fence_tbl_52 ENDP

stub_bridge_high_fence_tbl_53 PROC PUBLIC
    mov r10d, 2
    mov r11d, 53
    jmp high_common
stub_bridge_high_fence_tbl_53 ENDP

stub_bridge_high_fence_tbl_54 PROC PUBLIC
    mov r10d, 2
    mov r11d, 54
    jmp high_common
stub_bridge_high_fence_tbl_54 ENDP

stub_bridge_high_fence_tbl_55 PROC PUBLIC
    mov r10d, 2
    mov r11d, 55
    jmp high_common
stub_bridge_high_fence_tbl_55 ENDP

stub_bridge_high_fence_tbl_56 PROC PUBLIC
    mov r10d, 2
    mov r11d, 56
    jmp high_common
stub_bridge_high_fence_tbl_56 ENDP

stub_bridge_high_fence_tbl_57 PROC PUBLIC
    mov r10d, 2
    mov r11d, 57
    jmp high_common
stub_bridge_high_fence_tbl_57 ENDP

stub_bridge_high_fence_tbl_58 PROC PUBLIC
    mov r10d, 2
    mov r11d, 58
    jmp high_common
stub_bridge_high_fence_tbl_58 ENDP

stub_bridge_high_fence_tbl_59 PROC PUBLIC
    mov r10d, 2
    mov r11d, 59
    jmp high_common
stub_bridge_high_fence_tbl_59 ENDP

stub_bridge_high_fence_tbl_60 PROC PUBLIC
    mov r10d, 2
    mov r11d, 60
    jmp high_common
stub_bridge_high_fence_tbl_60 ENDP

stub_bridge_high_fence_tbl_61 PROC PUBLIC
    mov r10d, 2
    mov r11d, 61
    jmp high_common
stub_bridge_high_fence_tbl_61 ENDP

stub_bridge_high_fence_tbl_62 PROC PUBLIC
    mov r10d, 2
    mov r11d, 62
    jmp high_common
stub_bridge_high_fence_tbl_62 ENDP

stub_bridge_high_fence_tbl_63 PROC PUBLIC
    mov r10d, 2
    mov r11d, 63
    jmp high_common
stub_bridge_high_fence_tbl_63 ENDP

stub_bridge_high_fence_tbl_64 PROC PUBLIC
    mov r10d, 2
    mov r11d, 64
    jmp high_common
stub_bridge_high_fence_tbl_64 ENDP

stub_bridge_high_fence_tbl_65 PROC PUBLIC
    mov r10d, 2
    mov r11d, 65
    jmp high_common
stub_bridge_high_fence_tbl_65 ENDP

stub_bridge_high_fence_tbl_66 PROC PUBLIC
    mov r10d, 2
    mov r11d, 66
    jmp high_common
stub_bridge_high_fence_tbl_66 ENDP

stub_bridge_high_fence_tbl_67 PROC PUBLIC
    mov r10d, 2
    mov r11d, 67
    jmp high_common
stub_bridge_high_fence_tbl_67 ENDP

stub_bridge_high_fence_tbl_68 PROC PUBLIC
    mov r10d, 2
    mov r11d, 68
    jmp high_common
stub_bridge_high_fence_tbl_68 ENDP

stub_bridge_high_fence_tbl_69 PROC PUBLIC
    mov r10d, 2
    mov r11d, 69
    jmp high_common
stub_bridge_high_fence_tbl_69 ENDP

stub_bridge_high_fence_tbl_70 PROC PUBLIC
    mov r10d, 2
    mov r11d, 70
    jmp high_common
stub_bridge_high_fence_tbl_70 ENDP

stub_bridge_high_fence_tbl_71 PROC PUBLIC
    mov r10d, 2
    mov r11d, 71
    jmp high_common
stub_bridge_high_fence_tbl_71 ENDP

stub_bridge_high_fence_tbl_72 PROC PUBLIC
    mov r10d, 2
    mov r11d, 72
    jmp high_common
stub_bridge_high_fence_tbl_72 ENDP

stub_bridge_high_fence_tbl_73 PROC PUBLIC
    mov r10d, 2
    mov r11d, 73
    jmp high_common
stub_bridge_high_fence_tbl_73 ENDP

stub_bridge_high_fence_tbl_74 PROC PUBLIC
    mov r10d, 2
    mov r11d, 74
    jmp high_common
stub_bridge_high_fence_tbl_74 ENDP

stub_bridge_high_fence_tbl_75 PROC PUBLIC
    mov r10d, 2
    mov r11d, 75
    jmp high_common
stub_bridge_high_fence_tbl_75 ENDP

stub_bridge_high_fence_tbl_76 PROC PUBLIC
    mov r10d, 2
    mov r11d, 76
    jmp high_common
stub_bridge_high_fence_tbl_76 ENDP

stub_bridge_high_fence_tbl_77 PROC PUBLIC
    mov r10d, 2
    mov r11d, 77
    jmp high_common
stub_bridge_high_fence_tbl_77 ENDP

stub_bridge_high_fence_tbl_78 PROC PUBLIC
    mov r10d, 2
    mov r11d, 78
    jmp high_common
stub_bridge_high_fence_tbl_78 ENDP

stub_bridge_high_fence_tbl_79 PROC PUBLIC
    mov r10d, 2
    mov r11d, 79
    jmp high_common
stub_bridge_high_fence_tbl_79 ENDP

stub_bridge_high_fence_tbl_80 PROC PUBLIC
    mov r10d, 2
    mov r11d, 80
    jmp high_common
stub_bridge_high_fence_tbl_80 ENDP

stub_bridge_high_fence_tbl_81 PROC PUBLIC
    mov r10d, 2
    mov r11d, 81
    jmp high_common
stub_bridge_high_fence_tbl_81 ENDP

stub_bridge_high_fence_tbl_82 PROC PUBLIC
    mov r10d, 2
    mov r11d, 82
    jmp high_common
stub_bridge_high_fence_tbl_82 ENDP

stub_bridge_high_fence_tbl_83 PROC PUBLIC
    mov r10d, 2
    mov r11d, 83
    jmp high_common
stub_bridge_high_fence_tbl_83 ENDP

stub_bridge_high_fence_tbl_84 PROC PUBLIC
    mov r10d, 2
    mov r11d, 84
    jmp high_common
stub_bridge_high_fence_tbl_84 ENDP

stub_bridge_high_fence_tbl_85 PROC PUBLIC
    mov r10d, 2
    mov r11d, 85
    jmp high_common
stub_bridge_high_fence_tbl_85 ENDP

stub_bridge_high_fence_tbl_86 PROC PUBLIC
    mov r10d, 2
    mov r11d, 86
    jmp high_common
stub_bridge_high_fence_tbl_86 ENDP

stub_bridge_high_fence_tbl_87 PROC PUBLIC
    mov r10d, 2
    mov r11d, 87
    jmp high_common
stub_bridge_high_fence_tbl_87 ENDP

stub_bridge_high_fence_tbl_88 PROC PUBLIC
    mov r10d, 2
    mov r11d, 88
    jmp high_common
stub_bridge_high_fence_tbl_88 ENDP

stub_bridge_high_fence_tbl_89 PROC PUBLIC
    mov r10d, 2
    mov r11d, 89
    jmp high_common
stub_bridge_high_fence_tbl_89 ENDP

stub_bridge_high_fence_tbl_90 PROC PUBLIC
    mov r10d, 2
    mov r11d, 90
    jmp high_common
stub_bridge_high_fence_tbl_90 ENDP

stub_bridge_high_fence_tbl_91 PROC PUBLIC
    mov r10d, 2
    mov r11d, 91
    jmp high_common
stub_bridge_high_fence_tbl_91 ENDP

stub_bridge_high_fence_tbl_92 PROC PUBLIC
    mov r10d, 2
    mov r11d, 92
    jmp high_common
stub_bridge_high_fence_tbl_92 ENDP

stub_bridge_high_fence_tbl_93 PROC PUBLIC
    mov r10d, 2
    mov r11d, 93
    jmp high_common
stub_bridge_high_fence_tbl_93 ENDP

stub_bridge_high_fence_tbl_94 PROC PUBLIC
    mov r10d, 2
    mov r11d, 94
    jmp high_common
stub_bridge_high_fence_tbl_94 ENDP

stub_bridge_high_fence_tbl_95 PROC PUBLIC
    mov r10d, 2
    mov r11d, 95
    jmp high_common
stub_bridge_high_fence_tbl_95 ENDP

stub_bridge_high_fence_tbl_96 PROC PUBLIC
    mov r10d, 2
    mov r11d, 96
    jmp high_common
stub_bridge_high_fence_tbl_96 ENDP

stub_bridge_high_fence_tbl_97 PROC PUBLIC
    mov r10d, 2
    mov r11d, 97
    jmp high_common
stub_bridge_high_fence_tbl_97 ENDP

stub_bridge_high_fence_tbl_98 PROC PUBLIC
    mov r10d, 2
    mov r11d, 98
    jmp high_common
stub_bridge_high_fence_tbl_98 ENDP

stub_bridge_high_fence_tbl_99 PROC PUBLIC
    mov r10d, 2
    mov r11d, 99
    jmp high_common
stub_bridge_high_fence_tbl_99 ENDP

stub_bridge_high_fence_tbl_100 PROC PUBLIC
    mov r10d, 2
    mov r11d, 100
    jmp high_common
stub_bridge_high_fence_tbl_100 ENDP

stub_bridge_high_fence_tbl_101 PROC PUBLIC
    mov r10d, 2
    mov r11d, 101
    jmp high_common
stub_bridge_high_fence_tbl_101 ENDP

stub_bridge_high_fence_tbl_102 PROC PUBLIC
    mov r10d, 2
    mov r11d, 102
    jmp high_common
stub_bridge_high_fence_tbl_102 ENDP

stub_bridge_high_fence_tbl_103 PROC PUBLIC
    mov r10d, 2
    mov r11d, 103
    jmp high_common
stub_bridge_high_fence_tbl_103 ENDP

stub_bridge_high_fence_tbl_104 PROC PUBLIC
    mov r10d, 2
    mov r11d, 104
    jmp high_common
stub_bridge_high_fence_tbl_104 ENDP

stub_bridge_high_fence_tbl_105 PROC PUBLIC
    mov r10d, 2
    mov r11d, 105
    jmp high_common
stub_bridge_high_fence_tbl_105 ENDP

stub_bridge_high_fence_tbl_106 PROC PUBLIC
    mov r10d, 2
    mov r11d, 106
    jmp high_common
stub_bridge_high_fence_tbl_106 ENDP

stub_bridge_high_fence_tbl_107 PROC PUBLIC
    mov r10d, 2
    mov r11d, 107
    jmp high_common
stub_bridge_high_fence_tbl_107 ENDP

stub_bridge_high_fence_tbl_108 PROC PUBLIC
    mov r10d, 2
    mov r11d, 108
    jmp high_common
stub_bridge_high_fence_tbl_108 ENDP

stub_bridge_high_fence_tbl_109 PROC PUBLIC
    mov r10d, 2
    mov r11d, 109
    jmp high_common
stub_bridge_high_fence_tbl_109 ENDP

stub_bridge_high_fence_tbl_110 PROC PUBLIC
    mov r10d, 2
    mov r11d, 110
    jmp high_common
stub_bridge_high_fence_tbl_110 ENDP

stub_bridge_high_fence_tbl_111 PROC PUBLIC
    mov r10d, 2
    mov r11d, 111
    jmp high_common
stub_bridge_high_fence_tbl_111 ENDP

stub_bridge_high_fence_tbl_112 PROC PUBLIC
    mov r10d, 2
    mov r11d, 112
    jmp high_common
stub_bridge_high_fence_tbl_112 ENDP

stub_bridge_high_fence_tbl_113 PROC PUBLIC
    mov r10d, 2
    mov r11d, 113
    jmp high_common
stub_bridge_high_fence_tbl_113 ENDP

stub_bridge_high_fence_tbl_114 PROC PUBLIC
    mov r10d, 2
    mov r11d, 114
    jmp high_common
stub_bridge_high_fence_tbl_114 ENDP

stub_bridge_high_fence_tbl_115 PROC PUBLIC
    mov r10d, 2
    mov r11d, 115
    jmp high_common
stub_bridge_high_fence_tbl_115 ENDP

stub_bridge_high_fence_tbl_116 PROC PUBLIC
    mov r10d, 2
    mov r11d, 116
    jmp high_common
stub_bridge_high_fence_tbl_116 ENDP

stub_bridge_high_fence_tbl_117 PROC PUBLIC
    mov r10d, 2
    mov r11d, 117
    jmp high_common
stub_bridge_high_fence_tbl_117 ENDP

stub_bridge_high_fence_tbl_118 PROC PUBLIC
    mov r10d, 2
    mov r11d, 118
    jmp high_common
stub_bridge_high_fence_tbl_118 ENDP

stub_bridge_high_fence_tbl_119 PROC PUBLIC
    mov r10d, 2
    mov r11d, 119
    jmp high_common
stub_bridge_high_fence_tbl_119 ENDP

stub_bridge_high_fence_tbl_120 PROC PUBLIC
    mov r10d, 2
    mov r11d, 120
    jmp high_common
stub_bridge_high_fence_tbl_120 ENDP

stub_bridge_high_fence_tbl_121 PROC PUBLIC
    mov r10d, 2
    mov r11d, 121
    jmp high_common
stub_bridge_high_fence_tbl_121 ENDP

stub_bridge_high_fence_tbl_122 PROC PUBLIC
    mov r10d, 2
    mov r11d, 122
    jmp high_common
stub_bridge_high_fence_tbl_122 ENDP

stub_bridge_high_fence_tbl_123 PROC PUBLIC
    mov r10d, 2
    mov r11d, 123
    jmp high_common
stub_bridge_high_fence_tbl_123 ENDP

stub_bridge_high_fence_tbl_124 PROC PUBLIC
    mov r10d, 2
    mov r11d, 124
    jmp high_common
stub_bridge_high_fence_tbl_124 ENDP

stub_bridge_high_fence_tbl_125 PROC PUBLIC
    mov r10d, 2
    mov r11d, 125
    jmp high_common
stub_bridge_high_fence_tbl_125 ENDP

stub_bridge_high_fence_tbl_126 PROC PUBLIC
    mov r10d, 2
    mov r11d, 126
    jmp high_common
stub_bridge_high_fence_tbl_126 ENDP

stub_bridge_high_fence_tbl_127 PROC PUBLIC
    mov r10d, 2
    mov r11d, 127
    jmp high_common
stub_bridge_high_fence_tbl_127 ENDP

stub_bridge_high_fence_tbl_128 PROC PUBLIC
    mov r10d, 2
    mov r11d, 128
    jmp high_common
stub_bridge_high_fence_tbl_128 ENDP

stub_bridge_high_fence_tbl_129 PROC PUBLIC
    mov r10d, 2
    mov r11d, 129
    jmp high_common
stub_bridge_high_fence_tbl_129 ENDP

stub_bridge_high_fence_tbl_130 PROC PUBLIC
    mov r10d, 2
    mov r11d, 130
    jmp high_common
stub_bridge_high_fence_tbl_130 ENDP

stub_bridge_high_fence_tbl_131 PROC PUBLIC
    mov r10d, 2
    mov r11d, 131
    jmp high_common
stub_bridge_high_fence_tbl_131 ENDP

stub_bridge_high_fence_tbl_132 PROC PUBLIC
    mov r10d, 2
    mov r11d, 132
    jmp high_common
stub_bridge_high_fence_tbl_132 ENDP

stub_bridge_high_fence_tbl_133 PROC PUBLIC
    mov r10d, 2
    mov r11d, 133
    jmp high_common
stub_bridge_high_fence_tbl_133 ENDP

stub_bridge_high_fence_tbl_134 PROC PUBLIC
    mov r10d, 2
    mov r11d, 134
    jmp high_common
stub_bridge_high_fence_tbl_134 ENDP

stub_bridge_high_fence_tbl_135 PROC PUBLIC
    mov r10d, 2
    mov r11d, 135
    jmp high_common
stub_bridge_high_fence_tbl_135 ENDP

stub_bridge_high_fence_tbl_136 PROC PUBLIC
    mov r10d, 2
    mov r11d, 136
    jmp high_common
stub_bridge_high_fence_tbl_136 ENDP

stub_bridge_high_fence_tbl_137 PROC PUBLIC
    mov r10d, 2
    mov r11d, 137
    jmp high_common
stub_bridge_high_fence_tbl_137 ENDP

stub_bridge_high_fence_tbl_138 PROC PUBLIC
    mov r10d, 2
    mov r11d, 138
    jmp high_common
stub_bridge_high_fence_tbl_138 ENDP

stub_bridge_high_fence_tbl_139 PROC PUBLIC
    mov r10d, 2
    mov r11d, 139
    jmp high_common
stub_bridge_high_fence_tbl_139 ENDP

stub_bridge_high_fence_tbl_140 PROC PUBLIC
    mov r10d, 2
    mov r11d, 140
    jmp high_common
stub_bridge_high_fence_tbl_140 ENDP

stub_bridge_high_fence_tbl_141 PROC PUBLIC
    mov r10d, 2
    mov r11d, 141
    jmp high_common
stub_bridge_high_fence_tbl_141 ENDP

stub_bridge_high_fence_tbl_142 PROC PUBLIC
    mov r10d, 2
    mov r11d, 142
    jmp high_common
stub_bridge_high_fence_tbl_142 ENDP

stub_bridge_high_fence_tbl_143 PROC PUBLIC
    mov r10d, 2
    mov r11d, 143
    jmp high_common
stub_bridge_high_fence_tbl_143 ENDP

stub_bridge_high_fence_tbl_144 PROC PUBLIC
    mov r10d, 2
    mov r11d, 144
    jmp high_common
stub_bridge_high_fence_tbl_144 ENDP

stub_bridge_high_fence_tbl_145 PROC PUBLIC
    mov r10d, 2
    mov r11d, 145
    jmp high_common
stub_bridge_high_fence_tbl_145 ENDP

stub_bridge_high_fence_tbl_146 PROC PUBLIC
    mov r10d, 2
    mov r11d, 146
    jmp high_common
stub_bridge_high_fence_tbl_146 ENDP

stub_bridge_high_fence_tbl_147 PROC PUBLIC
    mov r10d, 2
    mov r11d, 147
    jmp high_common
stub_bridge_high_fence_tbl_147 ENDP

stub_bridge_high_fence_tbl_148 PROC PUBLIC
    mov r10d, 2
    mov r11d, 148
    jmp high_common
stub_bridge_high_fence_tbl_148 ENDP

stub_bridge_high_fence_tbl_149 PROC PUBLIC
    mov r10d, 2
    mov r11d, 149
    jmp high_common
stub_bridge_high_fence_tbl_149 ENDP

stub_bridge_high_fence_tbl_150 PROC PUBLIC
    mov r10d, 2
    mov r11d, 150
    jmp high_common
stub_bridge_high_fence_tbl_150 ENDP

stub_bridge_high_fence_tbl_151 PROC PUBLIC
    mov r10d, 2
    mov r11d, 151
    jmp high_common
stub_bridge_high_fence_tbl_151 ENDP

stub_bridge_high_fence_tbl_152 PROC PUBLIC
    mov r10d, 2
    mov r11d, 152
    jmp high_common
stub_bridge_high_fence_tbl_152 ENDP

stub_bridge_high_fence_tbl_153 PROC PUBLIC
    mov r10d, 2
    mov r11d, 153
    jmp high_common
stub_bridge_high_fence_tbl_153 ENDP

stub_bridge_high_fence_tbl_154 PROC PUBLIC
    mov r10d, 2
    mov r11d, 154
    jmp high_common
stub_bridge_high_fence_tbl_154 ENDP

stub_bridge_high_fence_tbl_155 PROC PUBLIC
    mov r10d, 2
    mov r11d, 155
    jmp high_common
stub_bridge_high_fence_tbl_155 ENDP

stub_bridge_high_fence_tbl_156 PROC PUBLIC
    mov r10d, 2
    mov r11d, 156
    jmp high_common
stub_bridge_high_fence_tbl_156 ENDP

stub_bridge_high_fence_tbl_157 PROC PUBLIC
    mov r10d, 2
    mov r11d, 157
    jmp high_common
stub_bridge_high_fence_tbl_157 ENDP

stub_bridge_high_fence_tbl_158 PROC PUBLIC
    mov r10d, 2
    mov r11d, 158
    jmp high_common
stub_bridge_high_fence_tbl_158 ENDP

stub_bridge_high_fence_tbl_159 PROC PUBLIC
    mov r10d, 2
    mov r11d, 159
    jmp high_common
stub_bridge_high_fence_tbl_159 ENDP

stub_bridge_high_allocator_tbl_0 PROC PUBLIC
    mov r10d, 3
    mov r11d, 0
    jmp high_common
stub_bridge_high_allocator_tbl_0 ENDP

stub_bridge_high_allocator_tbl_1 PROC PUBLIC
    mov r10d, 3
    mov r11d, 1
    jmp high_common
stub_bridge_high_allocator_tbl_1 ENDP

stub_bridge_high_allocator_tbl_2 PROC PUBLIC
    mov r10d, 3
    mov r11d, 2
    jmp high_common
stub_bridge_high_allocator_tbl_2 ENDP

stub_bridge_high_allocator_tbl_3 PROC PUBLIC
    mov r10d, 3
    mov r11d, 3
    jmp high_common
stub_bridge_high_allocator_tbl_3 ENDP

stub_bridge_high_allocator_tbl_4 PROC PUBLIC
    mov r10d, 3
    mov r11d, 4
    jmp high_common
stub_bridge_high_allocator_tbl_4 ENDP

stub_bridge_high_allocator_tbl_5 PROC PUBLIC
    mov r10d, 3
    mov r11d, 5
    jmp high_common
stub_bridge_high_allocator_tbl_5 ENDP

stub_bridge_high_allocator_tbl_6 PROC PUBLIC
    mov r10d, 3
    mov r11d, 6
    jmp high_common
stub_bridge_high_allocator_tbl_6 ENDP

stub_bridge_high_allocator_tbl_7 PROC PUBLIC
    mov r10d, 3
    mov r11d, 7
    jmp high_common
stub_bridge_high_allocator_tbl_7 ENDP

stub_bridge_high_allocator_tbl_8 PROC PUBLIC
    mov r10d, 3
    mov r11d, 8
    jmp high_common
stub_bridge_high_allocator_tbl_8 ENDP

stub_bridge_high_allocator_tbl_9 PROC PUBLIC
    mov r10d, 3
    mov r11d, 9
    jmp high_common
stub_bridge_high_allocator_tbl_9 ENDP

stub_bridge_high_allocator_tbl_10 PROC PUBLIC
    mov r10d, 3
    mov r11d, 10
    jmp high_common
stub_bridge_high_allocator_tbl_10 ENDP

stub_bridge_high_allocator_tbl_11 PROC PUBLIC
    mov r10d, 3
    mov r11d, 11
    jmp high_common
stub_bridge_high_allocator_tbl_11 ENDP

stub_bridge_high_allocator_tbl_12 PROC PUBLIC
    mov r10d, 3
    mov r11d, 12
    jmp high_common
stub_bridge_high_allocator_tbl_12 ENDP

stub_bridge_high_allocator_tbl_13 PROC PUBLIC
    mov r10d, 3
    mov r11d, 13
    jmp high_common
stub_bridge_high_allocator_tbl_13 ENDP

stub_bridge_high_allocator_tbl_14 PROC PUBLIC
    mov r10d, 3
    mov r11d, 14
    jmp high_common
stub_bridge_high_allocator_tbl_14 ENDP

stub_bridge_high_allocator_tbl_15 PROC PUBLIC
    mov r10d, 3
    mov r11d, 15
    jmp high_common
stub_bridge_high_allocator_tbl_15 ENDP

stub_bridge_high_allocator_tbl_16 PROC PUBLIC
    mov r10d, 3
    mov r11d, 16
    jmp high_common
stub_bridge_high_allocator_tbl_16 ENDP

stub_bridge_high_allocator_tbl_17 PROC PUBLIC
    mov r10d, 3
    mov r11d, 17
    jmp high_common
stub_bridge_high_allocator_tbl_17 ENDP

stub_bridge_high_allocator_tbl_18 PROC PUBLIC
    mov r10d, 3
    mov r11d, 18
    jmp high_common
stub_bridge_high_allocator_tbl_18 ENDP

stub_bridge_high_allocator_tbl_19 PROC PUBLIC
    mov r10d, 3
    mov r11d, 19
    jmp high_common
stub_bridge_high_allocator_tbl_19 ENDP

stub_bridge_high_allocator_tbl_20 PROC PUBLIC
    mov r10d, 3
    mov r11d, 20
    jmp high_common
stub_bridge_high_allocator_tbl_20 ENDP

stub_bridge_high_allocator_tbl_21 PROC PUBLIC
    mov r10d, 3
    mov r11d, 21
    jmp high_common
stub_bridge_high_allocator_tbl_21 ENDP

stub_bridge_high_allocator_tbl_22 PROC PUBLIC
    mov r10d, 3
    mov r11d, 22
    jmp high_common
stub_bridge_high_allocator_tbl_22 ENDP

stub_bridge_high_allocator_tbl_23 PROC PUBLIC
    mov r10d, 3
    mov r11d, 23
    jmp high_common
stub_bridge_high_allocator_tbl_23 ENDP

stub_bridge_high_allocator_tbl_24 PROC PUBLIC
    mov r10d, 3
    mov r11d, 24
    jmp high_common
stub_bridge_high_allocator_tbl_24 ENDP

stub_bridge_high_allocator_tbl_25 PROC PUBLIC
    mov r10d, 3
    mov r11d, 25
    jmp high_common
stub_bridge_high_allocator_tbl_25 ENDP

stub_bridge_high_allocator_tbl_26 PROC PUBLIC
    mov r10d, 3
    mov r11d, 26
    jmp high_common
stub_bridge_high_allocator_tbl_26 ENDP

stub_bridge_high_allocator_tbl_27 PROC PUBLIC
    mov r10d, 3
    mov r11d, 27
    jmp high_common
stub_bridge_high_allocator_tbl_27 ENDP

stub_bridge_high_allocator_tbl_28 PROC PUBLIC
    mov r10d, 3
    mov r11d, 28
    jmp high_common
stub_bridge_high_allocator_tbl_28 ENDP

stub_bridge_high_allocator_tbl_29 PROC PUBLIC
    mov r10d, 3
    mov r11d, 29
    jmp high_common
stub_bridge_high_allocator_tbl_29 ENDP

stub_bridge_high_allocator_tbl_30 PROC PUBLIC
    mov r10d, 3
    mov r11d, 30
    jmp high_common
stub_bridge_high_allocator_tbl_30 ENDP

stub_bridge_high_allocator_tbl_31 PROC PUBLIC
    mov r10d, 3
    mov r11d, 31
    jmp high_common
stub_bridge_high_allocator_tbl_31 ENDP

stub_bridge_high_allocator_tbl_32 PROC PUBLIC
    mov r10d, 3
    mov r11d, 32
    jmp high_common
stub_bridge_high_allocator_tbl_32 ENDP

stub_bridge_high_allocator_tbl_33 PROC PUBLIC
    mov r10d, 3
    mov r11d, 33
    jmp high_common
stub_bridge_high_allocator_tbl_33 ENDP

stub_bridge_high_allocator_tbl_34 PROC PUBLIC
    mov r10d, 3
    mov r11d, 34
    jmp high_common
stub_bridge_high_allocator_tbl_34 ENDP

stub_bridge_high_allocator_tbl_35 PROC PUBLIC
    mov r10d, 3
    mov r11d, 35
    jmp high_common
stub_bridge_high_allocator_tbl_35 ENDP

stub_bridge_high_allocator_tbl_36 PROC PUBLIC
    mov r10d, 3
    mov r11d, 36
    jmp high_common
stub_bridge_high_allocator_tbl_36 ENDP

stub_bridge_high_allocator_tbl_37 PROC PUBLIC
    mov r10d, 3
    mov r11d, 37
    jmp high_common
stub_bridge_high_allocator_tbl_37 ENDP

stub_bridge_high_allocator_tbl_38 PROC PUBLIC
    mov r10d, 3
    mov r11d, 38
    jmp high_common
stub_bridge_high_allocator_tbl_38 ENDP

stub_bridge_high_allocator_tbl_39 PROC PUBLIC
    mov r10d, 3
    mov r11d, 39
    jmp high_common
stub_bridge_high_allocator_tbl_39 ENDP

stub_bridge_high_allocator_tbl_40 PROC PUBLIC
    mov r10d, 3
    mov r11d, 40
    jmp high_common
stub_bridge_high_allocator_tbl_40 ENDP

stub_bridge_high_allocator_tbl_41 PROC PUBLIC
    mov r10d, 3
    mov r11d, 41
    jmp high_common
stub_bridge_high_allocator_tbl_41 ENDP

stub_bridge_high_allocator_tbl_42 PROC PUBLIC
    mov r10d, 3
    mov r11d, 42
    jmp high_common
stub_bridge_high_allocator_tbl_42 ENDP

stub_bridge_high_allocator_tbl_43 PROC PUBLIC
    mov r10d, 3
    mov r11d, 43
    jmp high_common
stub_bridge_high_allocator_tbl_43 ENDP

stub_bridge_high_allocator_tbl_44 PROC PUBLIC
    mov r10d, 3
    mov r11d, 44
    jmp high_common
stub_bridge_high_allocator_tbl_44 ENDP

stub_bridge_high_allocator_tbl_45 PROC PUBLIC
    mov r10d, 3
    mov r11d, 45
    jmp high_common
stub_bridge_high_allocator_tbl_45 ENDP

stub_bridge_high_allocator_tbl_46 PROC PUBLIC
    mov r10d, 3
    mov r11d, 46
    jmp high_common
stub_bridge_high_allocator_tbl_46 ENDP

stub_bridge_high_allocator_tbl_47 PROC PUBLIC
    mov r10d, 3
    mov r11d, 47
    jmp high_common
stub_bridge_high_allocator_tbl_47 ENDP

stub_bridge_high_allocator_tbl_48 PROC PUBLIC
    mov r10d, 3
    mov r11d, 48
    jmp high_common
stub_bridge_high_allocator_tbl_48 ENDP

stub_bridge_high_allocator_tbl_49 PROC PUBLIC
    mov r10d, 3
    mov r11d, 49
    jmp high_common
stub_bridge_high_allocator_tbl_49 ENDP

stub_bridge_high_allocator_tbl_50 PROC PUBLIC
    mov r10d, 3
    mov r11d, 50
    jmp high_common
stub_bridge_high_allocator_tbl_50 ENDP

stub_bridge_high_allocator_tbl_51 PROC PUBLIC
    mov r10d, 3
    mov r11d, 51
    jmp high_common
stub_bridge_high_allocator_tbl_51 ENDP

stub_bridge_high_allocator_tbl_52 PROC PUBLIC
    mov r10d, 3
    mov r11d, 52
    jmp high_common
stub_bridge_high_allocator_tbl_52 ENDP

stub_bridge_high_allocator_tbl_53 PROC PUBLIC
    mov r10d, 3
    mov r11d, 53
    jmp high_common
stub_bridge_high_allocator_tbl_53 ENDP

stub_bridge_high_allocator_tbl_54 PROC PUBLIC
    mov r10d, 3
    mov r11d, 54
    jmp high_common
stub_bridge_high_allocator_tbl_54 ENDP

stub_bridge_high_allocator_tbl_55 PROC PUBLIC
    mov r10d, 3
    mov r11d, 55
    jmp high_common
stub_bridge_high_allocator_tbl_55 ENDP

stub_bridge_high_allocator_tbl_56 PROC PUBLIC
    mov r10d, 3
    mov r11d, 56
    jmp high_common
stub_bridge_high_allocator_tbl_56 ENDP

stub_bridge_high_allocator_tbl_57 PROC PUBLIC
    mov r10d, 3
    mov r11d, 57
    jmp high_common
stub_bridge_high_allocator_tbl_57 ENDP

stub_bridge_high_allocator_tbl_58 PROC PUBLIC
    mov r10d, 3
    mov r11d, 58
    jmp high_common
stub_bridge_high_allocator_tbl_58 ENDP

stub_bridge_high_allocator_tbl_59 PROC PUBLIC
    mov r10d, 3
    mov r11d, 59
    jmp high_common
stub_bridge_high_allocator_tbl_59 ENDP

stub_bridge_high_allocator_tbl_60 PROC PUBLIC
    mov r10d, 3
    mov r11d, 60
    jmp high_common
stub_bridge_high_allocator_tbl_60 ENDP

stub_bridge_high_allocator_tbl_61 PROC PUBLIC
    mov r10d, 3
    mov r11d, 61
    jmp high_common
stub_bridge_high_allocator_tbl_61 ENDP

stub_bridge_high_allocator_tbl_62 PROC PUBLIC
    mov r10d, 3
    mov r11d, 62
    jmp high_common
stub_bridge_high_allocator_tbl_62 ENDP

stub_bridge_high_allocator_tbl_63 PROC PUBLIC
    mov r10d, 3
    mov r11d, 63
    jmp high_common
stub_bridge_high_allocator_tbl_63 ENDP

stub_bridge_high_allocator_tbl_64 PROC PUBLIC
    mov r10d, 3
    mov r11d, 64
    jmp high_common
stub_bridge_high_allocator_tbl_64 ENDP

stub_bridge_high_allocator_tbl_65 PROC PUBLIC
    mov r10d, 3
    mov r11d, 65
    jmp high_common
stub_bridge_high_allocator_tbl_65 ENDP

stub_bridge_high_allocator_tbl_66 PROC PUBLIC
    mov r10d, 3
    mov r11d, 66
    jmp high_common
stub_bridge_high_allocator_tbl_66 ENDP

stub_bridge_high_allocator_tbl_67 PROC PUBLIC
    mov r10d, 3
    mov r11d, 67
    jmp high_common
stub_bridge_high_allocator_tbl_67 ENDP

stub_bridge_high_allocator_tbl_68 PROC PUBLIC
    mov r10d, 3
    mov r11d, 68
    jmp high_common
stub_bridge_high_allocator_tbl_68 ENDP

stub_bridge_high_allocator_tbl_69 PROC PUBLIC
    mov r10d, 3
    mov r11d, 69
    jmp high_common
stub_bridge_high_allocator_tbl_69 ENDP

stub_bridge_high_allocator_tbl_70 PROC PUBLIC
    mov r10d, 3
    mov r11d, 70
    jmp high_common
stub_bridge_high_allocator_tbl_70 ENDP

stub_bridge_high_allocator_tbl_71 PROC PUBLIC
    mov r10d, 3
    mov r11d, 71
    jmp high_common
stub_bridge_high_allocator_tbl_71 ENDP

stub_bridge_high_allocator_tbl_72 PROC PUBLIC
    mov r10d, 3
    mov r11d, 72
    jmp high_common
stub_bridge_high_allocator_tbl_72 ENDP

stub_bridge_high_allocator_tbl_73 PROC PUBLIC
    mov r10d, 3
    mov r11d, 73
    jmp high_common
stub_bridge_high_allocator_tbl_73 ENDP

stub_bridge_high_allocator_tbl_74 PROC PUBLIC
    mov r10d, 3
    mov r11d, 74
    jmp high_common
stub_bridge_high_allocator_tbl_74 ENDP

stub_bridge_high_allocator_tbl_75 PROC PUBLIC
    mov r10d, 3
    mov r11d, 75
    jmp high_common
stub_bridge_high_allocator_tbl_75 ENDP

stub_bridge_high_allocator_tbl_76 PROC PUBLIC
    mov r10d, 3
    mov r11d, 76
    jmp high_common
stub_bridge_high_allocator_tbl_76 ENDP

stub_bridge_high_allocator_tbl_77 PROC PUBLIC
    mov r10d, 3
    mov r11d, 77
    jmp high_common
stub_bridge_high_allocator_tbl_77 ENDP

stub_bridge_high_allocator_tbl_78 PROC PUBLIC
    mov r10d, 3
    mov r11d, 78
    jmp high_common
stub_bridge_high_allocator_tbl_78 ENDP

stub_bridge_high_allocator_tbl_79 PROC PUBLIC
    mov r10d, 3
    mov r11d, 79
    jmp high_common
stub_bridge_high_allocator_tbl_79 ENDP

stub_bridge_high_allocator_tbl_80 PROC PUBLIC
    mov r10d, 3
    mov r11d, 80
    jmp high_common
stub_bridge_high_allocator_tbl_80 ENDP

stub_bridge_high_allocator_tbl_81 PROC PUBLIC
    mov r10d, 3
    mov r11d, 81
    jmp high_common
stub_bridge_high_allocator_tbl_81 ENDP

stub_bridge_high_allocator_tbl_82 PROC PUBLIC
    mov r10d, 3
    mov r11d, 82
    jmp high_common
stub_bridge_high_allocator_tbl_82 ENDP

stub_bridge_high_allocator_tbl_83 PROC PUBLIC
    mov r10d, 3
    mov r11d, 83
    jmp high_common
stub_bridge_high_allocator_tbl_83 ENDP

stub_bridge_high_allocator_tbl_84 PROC PUBLIC
    mov r10d, 3
    mov r11d, 84
    jmp high_common
stub_bridge_high_allocator_tbl_84 ENDP

stub_bridge_high_allocator_tbl_85 PROC PUBLIC
    mov r10d, 3
    mov r11d, 85
    jmp high_common
stub_bridge_high_allocator_tbl_85 ENDP

stub_bridge_high_allocator_tbl_86 PROC PUBLIC
    mov r10d, 3
    mov r11d, 86
    jmp high_common
stub_bridge_high_allocator_tbl_86 ENDP

stub_bridge_high_allocator_tbl_87 PROC PUBLIC
    mov r10d, 3
    mov r11d, 87
    jmp high_common
stub_bridge_high_allocator_tbl_87 ENDP

stub_bridge_high_allocator_tbl_88 PROC PUBLIC
    mov r10d, 3
    mov r11d, 88
    jmp high_common
stub_bridge_high_allocator_tbl_88 ENDP

stub_bridge_high_allocator_tbl_89 PROC PUBLIC
    mov r10d, 3
    mov r11d, 89
    jmp high_common
stub_bridge_high_allocator_tbl_89 ENDP

stub_bridge_high_allocator_tbl_90 PROC PUBLIC
    mov r10d, 3
    mov r11d, 90
    jmp high_common
stub_bridge_high_allocator_tbl_90 ENDP

stub_bridge_high_allocator_tbl_91 PROC PUBLIC
    mov r10d, 3
    mov r11d, 91
    jmp high_common
stub_bridge_high_allocator_tbl_91 ENDP

stub_bridge_high_allocator_tbl_92 PROC PUBLIC
    mov r10d, 3
    mov r11d, 92
    jmp high_common
stub_bridge_high_allocator_tbl_92 ENDP

stub_bridge_high_allocator_tbl_93 PROC PUBLIC
    mov r10d, 3
    mov r11d, 93
    jmp high_common
stub_bridge_high_allocator_tbl_93 ENDP

stub_bridge_high_allocator_tbl_94 PROC PUBLIC
    mov r10d, 3
    mov r11d, 94
    jmp high_common
stub_bridge_high_allocator_tbl_94 ENDP

stub_bridge_high_allocator_tbl_95 PROC PUBLIC
    mov r10d, 3
    mov r11d, 95
    jmp high_common
stub_bridge_high_allocator_tbl_95 ENDP

stub_bridge_high_allocator_tbl_96 PROC PUBLIC
    mov r10d, 3
    mov r11d, 96
    jmp high_common
stub_bridge_high_allocator_tbl_96 ENDP

stub_bridge_high_allocator_tbl_97 PROC PUBLIC
    mov r10d, 3
    mov r11d, 97
    jmp high_common
stub_bridge_high_allocator_tbl_97 ENDP

stub_bridge_high_allocator_tbl_98 PROC PUBLIC
    mov r10d, 3
    mov r11d, 98
    jmp high_common
stub_bridge_high_allocator_tbl_98 ENDP

stub_bridge_high_allocator_tbl_99 PROC PUBLIC
    mov r10d, 3
    mov r11d, 99
    jmp high_common
stub_bridge_high_allocator_tbl_99 ENDP

stub_bridge_high_allocator_tbl_100 PROC PUBLIC
    mov r10d, 3
    mov r11d, 100
    jmp high_common
stub_bridge_high_allocator_tbl_100 ENDP

stub_bridge_high_allocator_tbl_101 PROC PUBLIC
    mov r10d, 3
    mov r11d, 101
    jmp high_common
stub_bridge_high_allocator_tbl_101 ENDP

stub_bridge_high_allocator_tbl_102 PROC PUBLIC
    mov r10d, 3
    mov r11d, 102
    jmp high_common
stub_bridge_high_allocator_tbl_102 ENDP

stub_bridge_high_allocator_tbl_103 PROC PUBLIC
    mov r10d, 3
    mov r11d, 103
    jmp high_common
stub_bridge_high_allocator_tbl_103 ENDP

stub_bridge_high_allocator_tbl_104 PROC PUBLIC
    mov r10d, 3
    mov r11d, 104
    jmp high_common
stub_bridge_high_allocator_tbl_104 ENDP

stub_bridge_high_allocator_tbl_105 PROC PUBLIC
    mov r10d, 3
    mov r11d, 105
    jmp high_common
stub_bridge_high_allocator_tbl_105 ENDP

stub_bridge_high_allocator_tbl_106 PROC PUBLIC
    mov r10d, 3
    mov r11d, 106
    jmp high_common
stub_bridge_high_allocator_tbl_106 ENDP

stub_bridge_high_allocator_tbl_107 PROC PUBLIC
    mov r10d, 3
    mov r11d, 107
    jmp high_common
stub_bridge_high_allocator_tbl_107 ENDP

stub_bridge_high_allocator_tbl_108 PROC PUBLIC
    mov r10d, 3
    mov r11d, 108
    jmp high_common
stub_bridge_high_allocator_tbl_108 ENDP

stub_bridge_high_allocator_tbl_109 PROC PUBLIC
    mov r10d, 3
    mov r11d, 109
    jmp high_common
stub_bridge_high_allocator_tbl_109 ENDP

stub_bridge_high_allocator_tbl_110 PROC PUBLIC
    mov r10d, 3
    mov r11d, 110
    jmp high_common
stub_bridge_high_allocator_tbl_110 ENDP

stub_bridge_high_allocator_tbl_111 PROC PUBLIC
    mov r10d, 3
    mov r11d, 111
    jmp high_common
stub_bridge_high_allocator_tbl_111 ENDP

stub_bridge_high_allocator_tbl_112 PROC PUBLIC
    mov r10d, 3
    mov r11d, 112
    jmp high_common
stub_bridge_high_allocator_tbl_112 ENDP

stub_bridge_high_allocator_tbl_113 PROC PUBLIC
    mov r10d, 3
    mov r11d, 113
    jmp high_common
stub_bridge_high_allocator_tbl_113 ENDP

stub_bridge_high_allocator_tbl_114 PROC PUBLIC
    mov r10d, 3
    mov r11d, 114
    jmp high_common
stub_bridge_high_allocator_tbl_114 ENDP

stub_bridge_high_allocator_tbl_115 PROC PUBLIC
    mov r10d, 3
    mov r11d, 115
    jmp high_common
stub_bridge_high_allocator_tbl_115 ENDP

stub_bridge_high_allocator_tbl_116 PROC PUBLIC
    mov r10d, 3
    mov r11d, 116
    jmp high_common
stub_bridge_high_allocator_tbl_116 ENDP

stub_bridge_high_allocator_tbl_117 PROC PUBLIC
    mov r10d, 3
    mov r11d, 117
    jmp high_common
stub_bridge_high_allocator_tbl_117 ENDP

stub_bridge_high_allocator_tbl_118 PROC PUBLIC
    mov r10d, 3
    mov r11d, 118
    jmp high_common
stub_bridge_high_allocator_tbl_118 ENDP

stub_bridge_high_allocator_tbl_119 PROC PUBLIC
    mov r10d, 3
    mov r11d, 119
    jmp high_common
stub_bridge_high_allocator_tbl_119 ENDP

stub_bridge_high_allocator_tbl_120 PROC PUBLIC
    mov r10d, 3
    mov r11d, 120
    jmp high_common
stub_bridge_high_allocator_tbl_120 ENDP

stub_bridge_high_allocator_tbl_121 PROC PUBLIC
    mov r10d, 3
    mov r11d, 121
    jmp high_common
stub_bridge_high_allocator_tbl_121 ENDP

stub_bridge_high_allocator_tbl_122 PROC PUBLIC
    mov r10d, 3
    mov r11d, 122
    jmp high_common
stub_bridge_high_allocator_tbl_122 ENDP

stub_bridge_high_allocator_tbl_123 PROC PUBLIC
    mov r10d, 3
    mov r11d, 123
    jmp high_common
stub_bridge_high_allocator_tbl_123 ENDP

stub_bridge_high_allocator_tbl_124 PROC PUBLIC
    mov r10d, 3
    mov r11d, 124
    jmp high_common
stub_bridge_high_allocator_tbl_124 ENDP

stub_bridge_high_allocator_tbl_125 PROC PUBLIC
    mov r10d, 3
    mov r11d, 125
    jmp high_common
stub_bridge_high_allocator_tbl_125 ENDP

stub_bridge_high_allocator_tbl_126 PROC PUBLIC
    mov r10d, 3
    mov r11d, 126
    jmp high_common
stub_bridge_high_allocator_tbl_126 ENDP

stub_bridge_high_allocator_tbl_127 PROC PUBLIC
    mov r10d, 3
    mov r11d, 127
    jmp high_common
stub_bridge_high_allocator_tbl_127 ENDP

stub_bridge_high_allocator_tbl_128 PROC PUBLIC
    mov r10d, 3
    mov r11d, 128
    jmp high_common
stub_bridge_high_allocator_tbl_128 ENDP

stub_bridge_high_allocator_tbl_129 PROC PUBLIC
    mov r10d, 3
    mov r11d, 129
    jmp high_common
stub_bridge_high_allocator_tbl_129 ENDP

stub_bridge_high_allocator_tbl_130 PROC PUBLIC
    mov r10d, 3
    mov r11d, 130
    jmp high_common
stub_bridge_high_allocator_tbl_130 ENDP

stub_bridge_high_allocator_tbl_131 PROC PUBLIC
    mov r10d, 3
    mov r11d, 131
    jmp high_common
stub_bridge_high_allocator_tbl_131 ENDP

stub_bridge_high_allocator_tbl_132 PROC PUBLIC
    mov r10d, 3
    mov r11d, 132
    jmp high_common
stub_bridge_high_allocator_tbl_132 ENDP

stub_bridge_high_allocator_tbl_133 PROC PUBLIC
    mov r10d, 3
    mov r11d, 133
    jmp high_common
stub_bridge_high_allocator_tbl_133 ENDP

stub_bridge_high_allocator_tbl_134 PROC PUBLIC
    mov r10d, 3
    mov r11d, 134
    jmp high_common
stub_bridge_high_allocator_tbl_134 ENDP

stub_bridge_high_allocator_tbl_135 PROC PUBLIC
    mov r10d, 3
    mov r11d, 135
    jmp high_common
stub_bridge_high_allocator_tbl_135 ENDP

stub_bridge_high_allocator_tbl_136 PROC PUBLIC
    mov r10d, 3
    mov r11d, 136
    jmp high_common
stub_bridge_high_allocator_tbl_136 ENDP

stub_bridge_high_allocator_tbl_137 PROC PUBLIC
    mov r10d, 3
    mov r11d, 137
    jmp high_common
stub_bridge_high_allocator_tbl_137 ENDP

stub_bridge_high_allocator_tbl_138 PROC PUBLIC
    mov r10d, 3
    mov r11d, 138
    jmp high_common
stub_bridge_high_allocator_tbl_138 ENDP

stub_bridge_high_allocator_tbl_139 PROC PUBLIC
    mov r10d, 3
    mov r11d, 139
    jmp high_common
stub_bridge_high_allocator_tbl_139 ENDP

stub_bridge_high_allocator_tbl_140 PROC PUBLIC
    mov r10d, 3
    mov r11d, 140
    jmp high_common
stub_bridge_high_allocator_tbl_140 ENDP

stub_bridge_high_allocator_tbl_141 PROC PUBLIC
    mov r10d, 3
    mov r11d, 141
    jmp high_common
stub_bridge_high_allocator_tbl_141 ENDP

stub_bridge_high_allocator_tbl_142 PROC PUBLIC
    mov r10d, 3
    mov r11d, 142
    jmp high_common
stub_bridge_high_allocator_tbl_142 ENDP

stub_bridge_high_allocator_tbl_143 PROC PUBLIC
    mov r10d, 3
    mov r11d, 143
    jmp high_common
stub_bridge_high_allocator_tbl_143 ENDP

stub_bridge_high_allocator_tbl_144 PROC PUBLIC
    mov r10d, 3
    mov r11d, 144
    jmp high_common
stub_bridge_high_allocator_tbl_144 ENDP

stub_bridge_high_allocator_tbl_145 PROC PUBLIC
    mov r10d, 3
    mov r11d, 145
    jmp high_common
stub_bridge_high_allocator_tbl_145 ENDP

stub_bridge_high_allocator_tbl_146 PROC PUBLIC
    mov r10d, 3
    mov r11d, 146
    jmp high_common
stub_bridge_high_allocator_tbl_146 ENDP

stub_bridge_high_allocator_tbl_147 PROC PUBLIC
    mov r10d, 3
    mov r11d, 147
    jmp high_common
stub_bridge_high_allocator_tbl_147 ENDP

stub_bridge_high_allocator_tbl_148 PROC PUBLIC
    mov r10d, 3
    mov r11d, 148
    jmp high_common
stub_bridge_high_allocator_tbl_148 ENDP

stub_bridge_high_allocator_tbl_149 PROC PUBLIC
    mov r10d, 3
    mov r11d, 149
    jmp high_common
stub_bridge_high_allocator_tbl_149 ENDP

stub_bridge_high_allocator_tbl_150 PROC PUBLIC
    mov r10d, 3
    mov r11d, 150
    jmp high_common
stub_bridge_high_allocator_tbl_150 ENDP

stub_bridge_high_allocator_tbl_151 PROC PUBLIC
    mov r10d, 3
    mov r11d, 151
    jmp high_common
stub_bridge_high_allocator_tbl_151 ENDP

stub_bridge_high_allocator_tbl_152 PROC PUBLIC
    mov r10d, 3
    mov r11d, 152
    jmp high_common
stub_bridge_high_allocator_tbl_152 ENDP

stub_bridge_high_allocator_tbl_153 PROC PUBLIC
    mov r10d, 3
    mov r11d, 153
    jmp high_common
stub_bridge_high_allocator_tbl_153 ENDP

stub_bridge_high_allocator_tbl_154 PROC PUBLIC
    mov r10d, 3
    mov r11d, 154
    jmp high_common
stub_bridge_high_allocator_tbl_154 ENDP

stub_bridge_high_allocator_tbl_155 PROC PUBLIC
    mov r10d, 3
    mov r11d, 155
    jmp high_common
stub_bridge_high_allocator_tbl_155 ENDP

stub_bridge_high_allocator_tbl_156 PROC PUBLIC
    mov r10d, 3
    mov r11d, 156
    jmp high_common
stub_bridge_high_allocator_tbl_156 ENDP

stub_bridge_high_allocator_tbl_157 PROC PUBLIC
    mov r10d, 3
    mov r11d, 157
    jmp high_common
stub_bridge_high_allocator_tbl_157 ENDP

stub_bridge_high_allocator_tbl_158 PROC PUBLIC
    mov r10d, 3
    mov r11d, 158
    jmp high_common
stub_bridge_high_allocator_tbl_158 ENDP

stub_bridge_high_allocator_tbl_159 PROC PUBLIC
    mov r10d, 3
    mov r11d, 159
    jmp high_common
stub_bridge_high_allocator_tbl_159 ENDP

.data
PUBLIC bridge_fwd_list_map_tbl
bridge_fwd_list_map_tbl LABEL QWORD
    DQ stub_bridge_fwd_list_map_tbl_0
    DQ stub_bridge_fwd_list_map_tbl_1
    DQ stub_bridge_fwd_list_map_tbl_2
    DQ stub_bridge_fwd_list_map_tbl_3
    DQ stub_bridge_fwd_list_map_tbl_4
    DQ stub_bridge_fwd_list_map_tbl_5
    DQ stub_bridge_fwd_list_map_tbl_6
    DQ stub_bridge_fwd_list_map_tbl_7
    DQ stub_bridge_fwd_list_map_tbl_8
    DQ stub_bridge_fwd_list_map_tbl_9
    DQ stub_bridge_fwd_list_map_tbl_10
    DQ stub_bridge_fwd_list_map_tbl_11
    DQ stub_bridge_fwd_list_map_tbl_12
    DQ stub_bridge_fwd_list_map_tbl_13
    DQ stub_bridge_fwd_list_map_tbl_14
    DQ stub_bridge_fwd_list_map_tbl_15
    DQ stub_bridge_fwd_list_map_tbl_16
    DQ stub_bridge_fwd_list_map_tbl_17
    DQ stub_bridge_fwd_list_map_tbl_18
    DQ stub_bridge_fwd_list_map_tbl_19
    DQ stub_bridge_fwd_list_map_tbl_20
    DQ stub_bridge_fwd_list_map_tbl_21
    DQ stub_bridge_fwd_list_map_tbl_22
    DQ stub_bridge_fwd_list_map_tbl_23
    DQ stub_bridge_fwd_list_map_tbl_24
    DQ stub_bridge_fwd_list_map_tbl_25
    DQ stub_bridge_fwd_list_map_tbl_26
    DQ stub_bridge_fwd_list_map_tbl_27
    DQ stub_bridge_fwd_list_map_tbl_28
    DQ stub_bridge_fwd_list_map_tbl_29
    DQ stub_bridge_fwd_list_map_tbl_30
    DQ stub_bridge_fwd_list_map_tbl_31
    DQ stub_bridge_fwd_list_map_tbl_32
    DQ stub_bridge_fwd_list_map_tbl_33
    DQ stub_bridge_fwd_list_map_tbl_34
    DQ stub_bridge_fwd_list_map_tbl_35
    DQ stub_bridge_fwd_list_map_tbl_36
    DQ stub_bridge_fwd_list_map_tbl_37
    DQ stub_bridge_fwd_list_map_tbl_38
    DQ stub_bridge_fwd_list_map_tbl_39
    DQ stub_bridge_fwd_list_map_tbl_40
    DQ stub_bridge_fwd_list_map_tbl_41
    DQ stub_bridge_fwd_list_map_tbl_42
    DQ stub_bridge_fwd_list_map_tbl_43
    DQ stub_bridge_fwd_list_map_tbl_44
    DQ stub_bridge_fwd_list_map_tbl_45
    DQ stub_bridge_fwd_list_map_tbl_46
    DQ stub_bridge_fwd_list_map_tbl_47
    DQ stub_bridge_fwd_list_map_tbl_48
    DQ stub_bridge_fwd_list_map_tbl_49
    DQ stub_bridge_fwd_list_map_tbl_50
    DQ stub_bridge_fwd_list_map_tbl_51
    DQ stub_bridge_fwd_list_map_tbl_52
    DQ stub_bridge_fwd_list_map_tbl_53
    DQ stub_bridge_fwd_list_map_tbl_54
    DQ stub_bridge_fwd_list_map_tbl_55
    DQ stub_bridge_fwd_list_map_tbl_56
    DQ stub_bridge_fwd_list_map_tbl_57
    DQ stub_bridge_fwd_list_map_tbl_58
    DQ stub_bridge_fwd_list_map_tbl_59
    DQ stub_bridge_fwd_list_map_tbl_60
    DQ stub_bridge_fwd_list_map_tbl_61
    DQ stub_bridge_fwd_list_map_tbl_62
    DQ stub_bridge_fwd_list_map_tbl_63
    DQ stub_bridge_fwd_list_map_tbl_64
    DQ stub_bridge_fwd_list_map_tbl_65
    DQ stub_bridge_fwd_list_map_tbl_66
    DQ stub_bridge_fwd_list_map_tbl_67
    DQ stub_bridge_fwd_list_map_tbl_68
    DQ stub_bridge_fwd_list_map_tbl_69
    DQ stub_bridge_fwd_list_map_tbl_70
    DQ stub_bridge_fwd_list_map_tbl_71
    DQ stub_bridge_fwd_list_map_tbl_72
    DQ stub_bridge_fwd_list_map_tbl_73
    DQ stub_bridge_fwd_list_map_tbl_74
    DQ stub_bridge_fwd_list_map_tbl_75
    DQ stub_bridge_fwd_list_map_tbl_76
    DQ stub_bridge_fwd_list_map_tbl_77
    DQ stub_bridge_fwd_list_map_tbl_78
    DQ stub_bridge_fwd_list_map_tbl_79
    DQ stub_bridge_fwd_list_map_tbl_80
    DQ stub_bridge_fwd_list_map_tbl_81
    DQ stub_bridge_fwd_list_map_tbl_82
    DQ stub_bridge_fwd_list_map_tbl_83
    DQ stub_bridge_fwd_list_map_tbl_84
    DQ stub_bridge_fwd_list_map_tbl_85
    DQ stub_bridge_fwd_list_map_tbl_86
    DQ stub_bridge_fwd_list_map_tbl_87
    DQ stub_bridge_fwd_list_map_tbl_88
    DQ stub_bridge_fwd_list_map_tbl_89
    DQ stub_bridge_fwd_list_map_tbl_90
    DQ stub_bridge_fwd_list_map_tbl_91
    DQ stub_bridge_fwd_list_map_tbl_92
    DQ stub_bridge_fwd_list_map_tbl_93
    DQ stub_bridge_fwd_list_map_tbl_94
    DQ stub_bridge_fwd_list_map_tbl_95
    DQ stub_bridge_fwd_list_map_tbl_96
    DQ stub_bridge_fwd_list_map_tbl_97
    DQ stub_bridge_fwd_list_map_tbl_98
    DQ stub_bridge_fwd_list_map_tbl_99
    DQ stub_bridge_fwd_list_map_tbl_100
    DQ stub_bridge_fwd_list_map_tbl_101
    DQ stub_bridge_fwd_list_map_tbl_102
    DQ stub_bridge_fwd_list_map_tbl_103
    DQ stub_bridge_fwd_list_map_tbl_104
    DQ stub_bridge_fwd_list_map_tbl_105
    DQ stub_bridge_fwd_list_map_tbl_106
    DQ stub_bridge_fwd_list_map_tbl_107
    DQ stub_bridge_fwd_list_map_tbl_108
    DQ stub_bridge_fwd_list_map_tbl_109
    DQ stub_bridge_fwd_list_map_tbl_110
    DQ stub_bridge_fwd_list_map_tbl_111
    DQ stub_bridge_fwd_list_map_tbl_112
    DQ stub_bridge_fwd_list_map_tbl_113
    DQ stub_bridge_fwd_list_map_tbl_114
    DQ stub_bridge_fwd_list_map_tbl_115
    DQ stub_bridge_fwd_list_map_tbl_116
    DQ stub_bridge_fwd_list_map_tbl_117
    DQ stub_bridge_fwd_list_map_tbl_118
    DQ stub_bridge_fwd_list_map_tbl_119
    DQ stub_bridge_fwd_list_map_tbl_120
    DQ stub_bridge_fwd_list_map_tbl_121
    DQ stub_bridge_fwd_list_map_tbl_122
    DQ stub_bridge_fwd_list_map_tbl_123
    DQ stub_bridge_fwd_list_map_tbl_124
    DQ stub_bridge_fwd_list_map_tbl_125
    DQ stub_bridge_fwd_list_map_tbl_126
    DQ stub_bridge_fwd_list_map_tbl_127
    DQ stub_bridge_fwd_list_map_tbl_128
    DQ stub_bridge_fwd_list_map_tbl_129
    DQ stub_bridge_fwd_list_map_tbl_130
    DQ stub_bridge_fwd_list_map_tbl_131
    DQ stub_bridge_fwd_list_map_tbl_132
    DQ stub_bridge_fwd_list_map_tbl_133
    DQ stub_bridge_fwd_list_map_tbl_134
    DQ stub_bridge_fwd_list_map_tbl_135
    DQ stub_bridge_fwd_list_map_tbl_136
    DQ stub_bridge_fwd_list_map_tbl_137
    DQ stub_bridge_fwd_list_map_tbl_138
    DQ stub_bridge_fwd_list_map_tbl_139
    DQ stub_bridge_fwd_list_map_tbl_140
    DQ stub_bridge_fwd_list_map_tbl_141
    DQ stub_bridge_fwd_list_map_tbl_142
    DQ stub_bridge_fwd_list_map_tbl_143
    DQ stub_bridge_fwd_list_map_tbl_144
    DQ stub_bridge_fwd_list_map_tbl_145
    DQ stub_bridge_fwd_list_map_tbl_146
    DQ stub_bridge_fwd_list_map_tbl_147
    DQ stub_bridge_fwd_list_map_tbl_148
    DQ stub_bridge_fwd_list_map_tbl_149
    DQ stub_bridge_fwd_list_map_tbl_150
    DQ stub_bridge_fwd_list_map_tbl_151
    DQ stub_bridge_fwd_list_map_tbl_152
    DQ stub_bridge_fwd_list_map_tbl_153
    DQ stub_bridge_fwd_list_map_tbl_154
    DQ stub_bridge_fwd_list_map_tbl_155
    DQ stub_bridge_fwd_list_map_tbl_156
    DQ stub_bridge_fwd_list_map_tbl_157
    DQ stub_bridge_fwd_list_map_tbl_158
    DQ stub_bridge_fwd_list_map_tbl_159
PUBLIC bridge_fwd_list_console_tbl
bridge_fwd_list_console_tbl LABEL QWORD
    DQ stub_bridge_fwd_list_console_tbl_0
    DQ stub_bridge_fwd_list_console_tbl_1
    DQ stub_bridge_fwd_list_console_tbl_2
    DQ stub_bridge_fwd_list_console_tbl_3
    DQ stub_bridge_fwd_list_console_tbl_4
    DQ stub_bridge_fwd_list_console_tbl_5
    DQ stub_bridge_fwd_list_console_tbl_6
    DQ stub_bridge_fwd_list_console_tbl_7
    DQ stub_bridge_fwd_list_console_tbl_8
    DQ stub_bridge_fwd_list_console_tbl_9
    DQ stub_bridge_fwd_list_console_tbl_10
    DQ stub_bridge_fwd_list_console_tbl_11
    DQ stub_bridge_fwd_list_console_tbl_12
    DQ stub_bridge_fwd_list_console_tbl_13
    DQ stub_bridge_fwd_list_console_tbl_14
    DQ stub_bridge_fwd_list_console_tbl_15
    DQ stub_bridge_fwd_list_console_tbl_16
    DQ stub_bridge_fwd_list_console_tbl_17
    DQ stub_bridge_fwd_list_console_tbl_18
    DQ stub_bridge_fwd_list_console_tbl_19
    DQ stub_bridge_fwd_list_console_tbl_20
    DQ stub_bridge_fwd_list_console_tbl_21
    DQ stub_bridge_fwd_list_console_tbl_22
    DQ stub_bridge_fwd_list_console_tbl_23
    DQ stub_bridge_fwd_list_console_tbl_24
    DQ stub_bridge_fwd_list_console_tbl_25
    DQ stub_bridge_fwd_list_console_tbl_26
    DQ stub_bridge_fwd_list_console_tbl_27
    DQ stub_bridge_fwd_list_console_tbl_28
    DQ stub_bridge_fwd_list_console_tbl_29
    DQ stub_bridge_fwd_list_console_tbl_30
    DQ stub_bridge_fwd_list_console_tbl_31
    DQ stub_bridge_fwd_list_console_tbl_32
    DQ stub_bridge_fwd_list_console_tbl_33
    DQ stub_bridge_fwd_list_console_tbl_34
    DQ stub_bridge_fwd_list_console_tbl_35
    DQ stub_bridge_fwd_list_console_tbl_36
    DQ stub_bridge_fwd_list_console_tbl_37
    DQ stub_bridge_fwd_list_console_tbl_38
    DQ stub_bridge_fwd_list_console_tbl_39
    DQ stub_bridge_fwd_list_console_tbl_40
    DQ stub_bridge_fwd_list_console_tbl_41
    DQ stub_bridge_fwd_list_console_tbl_42
    DQ stub_bridge_fwd_list_console_tbl_43
    DQ stub_bridge_fwd_list_console_tbl_44
    DQ stub_bridge_fwd_list_console_tbl_45
    DQ stub_bridge_fwd_list_console_tbl_46
    DQ stub_bridge_fwd_list_console_tbl_47
    DQ stub_bridge_fwd_list_console_tbl_48
    DQ stub_bridge_fwd_list_console_tbl_49
    DQ stub_bridge_fwd_list_console_tbl_50
    DQ stub_bridge_fwd_list_console_tbl_51
    DQ stub_bridge_fwd_list_console_tbl_52
    DQ stub_bridge_fwd_list_console_tbl_53
    DQ stub_bridge_fwd_list_console_tbl_54
    DQ stub_bridge_fwd_list_console_tbl_55
    DQ stub_bridge_fwd_list_console_tbl_56
    DQ stub_bridge_fwd_list_console_tbl_57
    DQ stub_bridge_fwd_list_console_tbl_58
    DQ stub_bridge_fwd_list_console_tbl_59
    DQ stub_bridge_fwd_list_console_tbl_60
    DQ stub_bridge_fwd_list_console_tbl_61
    DQ stub_bridge_fwd_list_console_tbl_62
    DQ stub_bridge_fwd_list_console_tbl_63
    DQ stub_bridge_fwd_list_console_tbl_64
    DQ stub_bridge_fwd_list_console_tbl_65
    DQ stub_bridge_fwd_list_console_tbl_66
    DQ stub_bridge_fwd_list_console_tbl_67
    DQ stub_bridge_fwd_list_console_tbl_68
    DQ stub_bridge_fwd_list_console_tbl_69
    DQ stub_bridge_fwd_list_console_tbl_70
    DQ stub_bridge_fwd_list_console_tbl_71
    DQ stub_bridge_fwd_list_console_tbl_72
    DQ stub_bridge_fwd_list_console_tbl_73
    DQ stub_bridge_fwd_list_console_tbl_74
    DQ stub_bridge_fwd_list_console_tbl_75
    DQ stub_bridge_fwd_list_console_tbl_76
    DQ stub_bridge_fwd_list_console_tbl_77
    DQ stub_bridge_fwd_list_console_tbl_78
    DQ stub_bridge_fwd_list_console_tbl_79
    DQ stub_bridge_fwd_list_console_tbl_80
    DQ stub_bridge_fwd_list_console_tbl_81
    DQ stub_bridge_fwd_list_console_tbl_82
    DQ stub_bridge_fwd_list_console_tbl_83
    DQ stub_bridge_fwd_list_console_tbl_84
    DQ stub_bridge_fwd_list_console_tbl_85
    DQ stub_bridge_fwd_list_console_tbl_86
    DQ stub_bridge_fwd_list_console_tbl_87
    DQ stub_bridge_fwd_list_console_tbl_88
    DQ stub_bridge_fwd_list_console_tbl_89
    DQ stub_bridge_fwd_list_console_tbl_90
    DQ stub_bridge_fwd_list_console_tbl_91
    DQ stub_bridge_fwd_list_console_tbl_92
    DQ stub_bridge_fwd_list_console_tbl_93
    DQ stub_bridge_fwd_list_console_tbl_94
    DQ stub_bridge_fwd_list_console_tbl_95
    DQ stub_bridge_fwd_list_console_tbl_96
    DQ stub_bridge_fwd_list_console_tbl_97
    DQ stub_bridge_fwd_list_console_tbl_98
    DQ stub_bridge_fwd_list_console_tbl_99
    DQ stub_bridge_fwd_list_console_tbl_100
    DQ stub_bridge_fwd_list_console_tbl_101
    DQ stub_bridge_fwd_list_console_tbl_102
    DQ stub_bridge_fwd_list_console_tbl_103
    DQ stub_bridge_fwd_list_console_tbl_104
    DQ stub_bridge_fwd_list_console_tbl_105
    DQ stub_bridge_fwd_list_console_tbl_106
    DQ stub_bridge_fwd_list_console_tbl_107
    DQ stub_bridge_fwd_list_console_tbl_108
    DQ stub_bridge_fwd_list_console_tbl_109
    DQ stub_bridge_fwd_list_console_tbl_110
    DQ stub_bridge_fwd_list_console_tbl_111
    DQ stub_bridge_fwd_list_console_tbl_112
    DQ stub_bridge_fwd_list_console_tbl_113
    DQ stub_bridge_fwd_list_console_tbl_114
    DQ stub_bridge_fwd_list_console_tbl_115
    DQ stub_bridge_fwd_list_console_tbl_116
    DQ stub_bridge_fwd_list_console_tbl_117
    DQ stub_bridge_fwd_list_console_tbl_118
    DQ stub_bridge_fwd_list_console_tbl_119
    DQ stub_bridge_fwd_list_console_tbl_120
    DQ stub_bridge_fwd_list_console_tbl_121
    DQ stub_bridge_fwd_list_console_tbl_122
    DQ stub_bridge_fwd_list_console_tbl_123
    DQ stub_bridge_fwd_list_console_tbl_124
    DQ stub_bridge_fwd_list_console_tbl_125
    DQ stub_bridge_fwd_list_console_tbl_126
    DQ stub_bridge_fwd_list_console_tbl_127
    DQ stub_bridge_fwd_list_console_tbl_128
    DQ stub_bridge_fwd_list_console_tbl_129
    DQ stub_bridge_fwd_list_console_tbl_130
    DQ stub_bridge_fwd_list_console_tbl_131
    DQ stub_bridge_fwd_list_console_tbl_132
    DQ stub_bridge_fwd_list_console_tbl_133
    DQ stub_bridge_fwd_list_console_tbl_134
    DQ stub_bridge_fwd_list_console_tbl_135
    DQ stub_bridge_fwd_list_console_tbl_136
    DQ stub_bridge_fwd_list_console_tbl_137
    DQ stub_bridge_fwd_list_console_tbl_138
    DQ stub_bridge_fwd_list_console_tbl_139
    DQ stub_bridge_fwd_list_console_tbl_140
    DQ stub_bridge_fwd_list_console_tbl_141
    DQ stub_bridge_fwd_list_console_tbl_142
    DQ stub_bridge_fwd_list_console_tbl_143
    DQ stub_bridge_fwd_list_console_tbl_144
    DQ stub_bridge_fwd_list_console_tbl_145
    DQ stub_bridge_fwd_list_console_tbl_146
    DQ stub_bridge_fwd_list_console_tbl_147
    DQ stub_bridge_fwd_list_console_tbl_148
    DQ stub_bridge_fwd_list_console_tbl_149
    DQ stub_bridge_fwd_list_console_tbl_150
    DQ stub_bridge_fwd_list_console_tbl_151
    DQ stub_bridge_fwd_list_console_tbl_152
    DQ stub_bridge_fwd_list_console_tbl_153
    DQ stub_bridge_fwd_list_console_tbl_154
    DQ stub_bridge_fwd_list_console_tbl_155
    DQ stub_bridge_fwd_list_console_tbl_156
    DQ stub_bridge_fwd_list_console_tbl_157
    DQ stub_bridge_fwd_list_console_tbl_158
    DQ stub_bridge_fwd_list_console_tbl_159
PUBLIC bridge_fwd_queue_tbl
bridge_fwd_queue_tbl LABEL QWORD
    DQ stub_bridge_fwd_queue_tbl_0
    DQ stub_bridge_fwd_queue_tbl_1
    DQ stub_bridge_fwd_queue_tbl_2
    DQ stub_bridge_fwd_queue_tbl_3
    DQ stub_bridge_fwd_queue_tbl_4
    DQ stub_bridge_fwd_queue_tbl_5
    DQ stub_bridge_fwd_queue_tbl_6
    DQ stub_bridge_fwd_queue_tbl_7
    DQ stub_bridge_fwd_queue_tbl_8
    DQ stub_bridge_fwd_queue_tbl_9
    DQ stub_bridge_fwd_queue_tbl_10
    DQ stub_bridge_fwd_queue_tbl_11
    DQ stub_bridge_fwd_queue_tbl_12
    DQ stub_bridge_fwd_queue_tbl_13
    DQ stub_bridge_fwd_queue_tbl_14
    DQ stub_bridge_fwd_queue_tbl_15
    DQ stub_bridge_fwd_queue_tbl_16
    DQ stub_bridge_fwd_queue_tbl_17
    DQ stub_bridge_fwd_queue_tbl_18
    DQ stub_bridge_fwd_queue_tbl_19
    DQ stub_bridge_fwd_queue_tbl_20
    DQ stub_bridge_fwd_queue_tbl_21
    DQ stub_bridge_fwd_queue_tbl_22
    DQ stub_bridge_fwd_queue_tbl_23
    DQ stub_bridge_fwd_queue_tbl_24
    DQ stub_bridge_fwd_queue_tbl_25
    DQ stub_bridge_fwd_queue_tbl_26
    DQ stub_bridge_fwd_queue_tbl_27
    DQ stub_bridge_fwd_queue_tbl_28
    DQ stub_bridge_fwd_queue_tbl_29
    DQ stub_bridge_fwd_queue_tbl_30
    DQ stub_bridge_fwd_queue_tbl_31
    DQ stub_bridge_fwd_queue_tbl_32
    DQ stub_bridge_fwd_queue_tbl_33
    DQ stub_bridge_fwd_queue_tbl_34
    DQ stub_bridge_fwd_queue_tbl_35
    DQ stub_bridge_fwd_queue_tbl_36
    DQ stub_bridge_fwd_queue_tbl_37
    DQ stub_bridge_fwd_queue_tbl_38
    DQ stub_bridge_fwd_queue_tbl_39
    DQ stub_bridge_fwd_queue_tbl_40
    DQ stub_bridge_fwd_queue_tbl_41
    DQ stub_bridge_fwd_queue_tbl_42
    DQ stub_bridge_fwd_queue_tbl_43
    DQ stub_bridge_fwd_queue_tbl_44
    DQ stub_bridge_fwd_queue_tbl_45
    DQ stub_bridge_fwd_queue_tbl_46
    DQ stub_bridge_fwd_queue_tbl_47
    DQ stub_bridge_fwd_queue_tbl_48
    DQ stub_bridge_fwd_queue_tbl_49
    DQ stub_bridge_fwd_queue_tbl_50
    DQ stub_bridge_fwd_queue_tbl_51
    DQ stub_bridge_fwd_queue_tbl_52
    DQ stub_bridge_fwd_queue_tbl_53
    DQ stub_bridge_fwd_queue_tbl_54
    DQ stub_bridge_fwd_queue_tbl_55
    DQ stub_bridge_fwd_queue_tbl_56
    DQ stub_bridge_fwd_queue_tbl_57
    DQ stub_bridge_fwd_queue_tbl_58
    DQ stub_bridge_fwd_queue_tbl_59
    DQ stub_bridge_fwd_queue_tbl_60
    DQ stub_bridge_fwd_queue_tbl_61
    DQ stub_bridge_fwd_queue_tbl_62
    DQ stub_bridge_fwd_queue_tbl_63
    DQ stub_bridge_fwd_queue_tbl_64
    DQ stub_bridge_fwd_queue_tbl_65
    DQ stub_bridge_fwd_queue_tbl_66
    DQ stub_bridge_fwd_queue_tbl_67
    DQ stub_bridge_fwd_queue_tbl_68
    DQ stub_bridge_fwd_queue_tbl_69
    DQ stub_bridge_fwd_queue_tbl_70
    DQ stub_bridge_fwd_queue_tbl_71
    DQ stub_bridge_fwd_queue_tbl_72
    DQ stub_bridge_fwd_queue_tbl_73
    DQ stub_bridge_fwd_queue_tbl_74
    DQ stub_bridge_fwd_queue_tbl_75
    DQ stub_bridge_fwd_queue_tbl_76
    DQ stub_bridge_fwd_queue_tbl_77
    DQ stub_bridge_fwd_queue_tbl_78
    DQ stub_bridge_fwd_queue_tbl_79
    DQ stub_bridge_fwd_queue_tbl_80
    DQ stub_bridge_fwd_queue_tbl_81
    DQ stub_bridge_fwd_queue_tbl_82
    DQ stub_bridge_fwd_queue_tbl_83
    DQ stub_bridge_fwd_queue_tbl_84
    DQ stub_bridge_fwd_queue_tbl_85
    DQ stub_bridge_fwd_queue_tbl_86
    DQ stub_bridge_fwd_queue_tbl_87
    DQ stub_bridge_fwd_queue_tbl_88
    DQ stub_bridge_fwd_queue_tbl_89
    DQ stub_bridge_fwd_queue_tbl_90
    DQ stub_bridge_fwd_queue_tbl_91
    DQ stub_bridge_fwd_queue_tbl_92
    DQ stub_bridge_fwd_queue_tbl_93
    DQ stub_bridge_fwd_queue_tbl_94
    DQ stub_bridge_fwd_queue_tbl_95
    DQ stub_bridge_fwd_queue_tbl_96
    DQ stub_bridge_fwd_queue_tbl_97
    DQ stub_bridge_fwd_queue_tbl_98
    DQ stub_bridge_fwd_queue_tbl_99
    DQ stub_bridge_fwd_queue_tbl_100
    DQ stub_bridge_fwd_queue_tbl_101
    DQ stub_bridge_fwd_queue_tbl_102
    DQ stub_bridge_fwd_queue_tbl_103
    DQ stub_bridge_fwd_queue_tbl_104
    DQ stub_bridge_fwd_queue_tbl_105
    DQ stub_bridge_fwd_queue_tbl_106
    DQ stub_bridge_fwd_queue_tbl_107
    DQ stub_bridge_fwd_queue_tbl_108
    DQ stub_bridge_fwd_queue_tbl_109
    DQ stub_bridge_fwd_queue_tbl_110
    DQ stub_bridge_fwd_queue_tbl_111
    DQ stub_bridge_fwd_queue_tbl_112
    DQ stub_bridge_fwd_queue_tbl_113
    DQ stub_bridge_fwd_queue_tbl_114
    DQ stub_bridge_fwd_queue_tbl_115
    DQ stub_bridge_fwd_queue_tbl_116
    DQ stub_bridge_fwd_queue_tbl_117
    DQ stub_bridge_fwd_queue_tbl_118
    DQ stub_bridge_fwd_queue_tbl_119
    DQ stub_bridge_fwd_queue_tbl_120
    DQ stub_bridge_fwd_queue_tbl_121
    DQ stub_bridge_fwd_queue_tbl_122
    DQ stub_bridge_fwd_queue_tbl_123
    DQ stub_bridge_fwd_queue_tbl_124
    DQ stub_bridge_fwd_queue_tbl_125
    DQ stub_bridge_fwd_queue_tbl_126
    DQ stub_bridge_fwd_queue_tbl_127
    DQ stub_bridge_fwd_queue_tbl_128
    DQ stub_bridge_fwd_queue_tbl_129
    DQ stub_bridge_fwd_queue_tbl_130
    DQ stub_bridge_fwd_queue_tbl_131
    DQ stub_bridge_fwd_queue_tbl_132
    DQ stub_bridge_fwd_queue_tbl_133
    DQ stub_bridge_fwd_queue_tbl_134
    DQ stub_bridge_fwd_queue_tbl_135
    DQ stub_bridge_fwd_queue_tbl_136
    DQ stub_bridge_fwd_queue_tbl_137
    DQ stub_bridge_fwd_queue_tbl_138
    DQ stub_bridge_fwd_queue_tbl_139
    DQ stub_bridge_fwd_queue_tbl_140
    DQ stub_bridge_fwd_queue_tbl_141
    DQ stub_bridge_fwd_queue_tbl_142
    DQ stub_bridge_fwd_queue_tbl_143
    DQ stub_bridge_fwd_queue_tbl_144
    DQ stub_bridge_fwd_queue_tbl_145
    DQ stub_bridge_fwd_queue_tbl_146
    DQ stub_bridge_fwd_queue_tbl_147
    DQ stub_bridge_fwd_queue_tbl_148
    DQ stub_bridge_fwd_queue_tbl_149
    DQ stub_bridge_fwd_queue_tbl_150
    DQ stub_bridge_fwd_queue_tbl_151
    DQ stub_bridge_fwd_queue_tbl_152
    DQ stub_bridge_fwd_queue_tbl_153
    DQ stub_bridge_fwd_queue_tbl_154
    DQ stub_bridge_fwd_queue_tbl_155
    DQ stub_bridge_fwd_queue_tbl_156
    DQ stub_bridge_fwd_queue_tbl_157
    DQ stub_bridge_fwd_queue_tbl_158
    DQ stub_bridge_fwd_queue_tbl_159
PUBLIC bridge_fwd_fence_tbl
bridge_fwd_fence_tbl LABEL QWORD
    DQ stub_bridge_fwd_fence_tbl_0
    DQ stub_bridge_fwd_fence_tbl_1
    DQ stub_bridge_fwd_fence_tbl_2
    DQ stub_bridge_fwd_fence_tbl_3
    DQ stub_bridge_fwd_fence_tbl_4
    DQ stub_bridge_fwd_fence_tbl_5
    DQ stub_bridge_fwd_fence_tbl_6
    DQ stub_bridge_fwd_fence_tbl_7
    DQ stub_bridge_fwd_fence_tbl_8
    DQ stub_bridge_fwd_fence_tbl_9
    DQ stub_bridge_fwd_fence_tbl_10
    DQ stub_bridge_fwd_fence_tbl_11
    DQ stub_bridge_fwd_fence_tbl_12
    DQ stub_bridge_fwd_fence_tbl_13
    DQ stub_bridge_fwd_fence_tbl_14
    DQ stub_bridge_fwd_fence_tbl_15
    DQ stub_bridge_fwd_fence_tbl_16
    DQ stub_bridge_fwd_fence_tbl_17
    DQ stub_bridge_fwd_fence_tbl_18
    DQ stub_bridge_fwd_fence_tbl_19
    DQ stub_bridge_fwd_fence_tbl_20
    DQ stub_bridge_fwd_fence_tbl_21
    DQ stub_bridge_fwd_fence_tbl_22
    DQ stub_bridge_fwd_fence_tbl_23
    DQ stub_bridge_fwd_fence_tbl_24
    DQ stub_bridge_fwd_fence_tbl_25
    DQ stub_bridge_fwd_fence_tbl_26
    DQ stub_bridge_fwd_fence_tbl_27
    DQ stub_bridge_fwd_fence_tbl_28
    DQ stub_bridge_fwd_fence_tbl_29
    DQ stub_bridge_fwd_fence_tbl_30
    DQ stub_bridge_fwd_fence_tbl_31
    DQ stub_bridge_fwd_fence_tbl_32
    DQ stub_bridge_fwd_fence_tbl_33
    DQ stub_bridge_fwd_fence_tbl_34
    DQ stub_bridge_fwd_fence_tbl_35
    DQ stub_bridge_fwd_fence_tbl_36
    DQ stub_bridge_fwd_fence_tbl_37
    DQ stub_bridge_fwd_fence_tbl_38
    DQ stub_bridge_fwd_fence_tbl_39
    DQ stub_bridge_fwd_fence_tbl_40
    DQ stub_bridge_fwd_fence_tbl_41
    DQ stub_bridge_fwd_fence_tbl_42
    DQ stub_bridge_fwd_fence_tbl_43
    DQ stub_bridge_fwd_fence_tbl_44
    DQ stub_bridge_fwd_fence_tbl_45
    DQ stub_bridge_fwd_fence_tbl_46
    DQ stub_bridge_fwd_fence_tbl_47
    DQ stub_bridge_fwd_fence_tbl_48
    DQ stub_bridge_fwd_fence_tbl_49
    DQ stub_bridge_fwd_fence_tbl_50
    DQ stub_bridge_fwd_fence_tbl_51
    DQ stub_bridge_fwd_fence_tbl_52
    DQ stub_bridge_fwd_fence_tbl_53
    DQ stub_bridge_fwd_fence_tbl_54
    DQ stub_bridge_fwd_fence_tbl_55
    DQ stub_bridge_fwd_fence_tbl_56
    DQ stub_bridge_fwd_fence_tbl_57
    DQ stub_bridge_fwd_fence_tbl_58
    DQ stub_bridge_fwd_fence_tbl_59
    DQ stub_bridge_fwd_fence_tbl_60
    DQ stub_bridge_fwd_fence_tbl_61
    DQ stub_bridge_fwd_fence_tbl_62
    DQ stub_bridge_fwd_fence_tbl_63
    DQ stub_bridge_fwd_fence_tbl_64
    DQ stub_bridge_fwd_fence_tbl_65
    DQ stub_bridge_fwd_fence_tbl_66
    DQ stub_bridge_fwd_fence_tbl_67
    DQ stub_bridge_fwd_fence_tbl_68
    DQ stub_bridge_fwd_fence_tbl_69
    DQ stub_bridge_fwd_fence_tbl_70
    DQ stub_bridge_fwd_fence_tbl_71
    DQ stub_bridge_fwd_fence_tbl_72
    DQ stub_bridge_fwd_fence_tbl_73
    DQ stub_bridge_fwd_fence_tbl_74
    DQ stub_bridge_fwd_fence_tbl_75
    DQ stub_bridge_fwd_fence_tbl_76
    DQ stub_bridge_fwd_fence_tbl_77
    DQ stub_bridge_fwd_fence_tbl_78
    DQ stub_bridge_fwd_fence_tbl_79
    DQ stub_bridge_fwd_fence_tbl_80
    DQ stub_bridge_fwd_fence_tbl_81
    DQ stub_bridge_fwd_fence_tbl_82
    DQ stub_bridge_fwd_fence_tbl_83
    DQ stub_bridge_fwd_fence_tbl_84
    DQ stub_bridge_fwd_fence_tbl_85
    DQ stub_bridge_fwd_fence_tbl_86
    DQ stub_bridge_fwd_fence_tbl_87
    DQ stub_bridge_fwd_fence_tbl_88
    DQ stub_bridge_fwd_fence_tbl_89
    DQ stub_bridge_fwd_fence_tbl_90
    DQ stub_bridge_fwd_fence_tbl_91
    DQ stub_bridge_fwd_fence_tbl_92
    DQ stub_bridge_fwd_fence_tbl_93
    DQ stub_bridge_fwd_fence_tbl_94
    DQ stub_bridge_fwd_fence_tbl_95
    DQ stub_bridge_fwd_fence_tbl_96
    DQ stub_bridge_fwd_fence_tbl_97
    DQ stub_bridge_fwd_fence_tbl_98
    DQ stub_bridge_fwd_fence_tbl_99
    DQ stub_bridge_fwd_fence_tbl_100
    DQ stub_bridge_fwd_fence_tbl_101
    DQ stub_bridge_fwd_fence_tbl_102
    DQ stub_bridge_fwd_fence_tbl_103
    DQ stub_bridge_fwd_fence_tbl_104
    DQ stub_bridge_fwd_fence_tbl_105
    DQ stub_bridge_fwd_fence_tbl_106
    DQ stub_bridge_fwd_fence_tbl_107
    DQ stub_bridge_fwd_fence_tbl_108
    DQ stub_bridge_fwd_fence_tbl_109
    DQ stub_bridge_fwd_fence_tbl_110
    DQ stub_bridge_fwd_fence_tbl_111
    DQ stub_bridge_fwd_fence_tbl_112
    DQ stub_bridge_fwd_fence_tbl_113
    DQ stub_bridge_fwd_fence_tbl_114
    DQ stub_bridge_fwd_fence_tbl_115
    DQ stub_bridge_fwd_fence_tbl_116
    DQ stub_bridge_fwd_fence_tbl_117
    DQ stub_bridge_fwd_fence_tbl_118
    DQ stub_bridge_fwd_fence_tbl_119
    DQ stub_bridge_fwd_fence_tbl_120
    DQ stub_bridge_fwd_fence_tbl_121
    DQ stub_bridge_fwd_fence_tbl_122
    DQ stub_bridge_fwd_fence_tbl_123
    DQ stub_bridge_fwd_fence_tbl_124
    DQ stub_bridge_fwd_fence_tbl_125
    DQ stub_bridge_fwd_fence_tbl_126
    DQ stub_bridge_fwd_fence_tbl_127
    DQ stub_bridge_fwd_fence_tbl_128
    DQ stub_bridge_fwd_fence_tbl_129
    DQ stub_bridge_fwd_fence_tbl_130
    DQ stub_bridge_fwd_fence_tbl_131
    DQ stub_bridge_fwd_fence_tbl_132
    DQ stub_bridge_fwd_fence_tbl_133
    DQ stub_bridge_fwd_fence_tbl_134
    DQ stub_bridge_fwd_fence_tbl_135
    DQ stub_bridge_fwd_fence_tbl_136
    DQ stub_bridge_fwd_fence_tbl_137
    DQ stub_bridge_fwd_fence_tbl_138
    DQ stub_bridge_fwd_fence_tbl_139
    DQ stub_bridge_fwd_fence_tbl_140
    DQ stub_bridge_fwd_fence_tbl_141
    DQ stub_bridge_fwd_fence_tbl_142
    DQ stub_bridge_fwd_fence_tbl_143
    DQ stub_bridge_fwd_fence_tbl_144
    DQ stub_bridge_fwd_fence_tbl_145
    DQ stub_bridge_fwd_fence_tbl_146
    DQ stub_bridge_fwd_fence_tbl_147
    DQ stub_bridge_fwd_fence_tbl_148
    DQ stub_bridge_fwd_fence_tbl_149
    DQ stub_bridge_fwd_fence_tbl_150
    DQ stub_bridge_fwd_fence_tbl_151
    DQ stub_bridge_fwd_fence_tbl_152
    DQ stub_bridge_fwd_fence_tbl_153
    DQ stub_bridge_fwd_fence_tbl_154
    DQ stub_bridge_fwd_fence_tbl_155
    DQ stub_bridge_fwd_fence_tbl_156
    DQ stub_bridge_fwd_fence_tbl_157
    DQ stub_bridge_fwd_fence_tbl_158
    DQ stub_bridge_fwd_fence_tbl_159
PUBLIC bridge_fwd_allocator_tbl
bridge_fwd_allocator_tbl LABEL QWORD
    DQ stub_bridge_fwd_allocator_tbl_0
    DQ stub_bridge_fwd_allocator_tbl_1
    DQ stub_bridge_fwd_allocator_tbl_2
    DQ stub_bridge_fwd_allocator_tbl_3
    DQ stub_bridge_fwd_allocator_tbl_4
    DQ stub_bridge_fwd_allocator_tbl_5
    DQ stub_bridge_fwd_allocator_tbl_6
    DQ stub_bridge_fwd_allocator_tbl_7
    DQ stub_bridge_fwd_allocator_tbl_8
    DQ stub_bridge_fwd_allocator_tbl_9
    DQ stub_bridge_fwd_allocator_tbl_10
    DQ stub_bridge_fwd_allocator_tbl_11
    DQ stub_bridge_fwd_allocator_tbl_12
    DQ stub_bridge_fwd_allocator_tbl_13
    DQ stub_bridge_fwd_allocator_tbl_14
    DQ stub_bridge_fwd_allocator_tbl_15
    DQ stub_bridge_fwd_allocator_tbl_16
    DQ stub_bridge_fwd_allocator_tbl_17
    DQ stub_bridge_fwd_allocator_tbl_18
    DQ stub_bridge_fwd_allocator_tbl_19
    DQ stub_bridge_fwd_allocator_tbl_20
    DQ stub_bridge_fwd_allocator_tbl_21
    DQ stub_bridge_fwd_allocator_tbl_22
    DQ stub_bridge_fwd_allocator_tbl_23
    DQ stub_bridge_fwd_allocator_tbl_24
    DQ stub_bridge_fwd_allocator_tbl_25
    DQ stub_bridge_fwd_allocator_tbl_26
    DQ stub_bridge_fwd_allocator_tbl_27
    DQ stub_bridge_fwd_allocator_tbl_28
    DQ stub_bridge_fwd_allocator_tbl_29
    DQ stub_bridge_fwd_allocator_tbl_30
    DQ stub_bridge_fwd_allocator_tbl_31
    DQ stub_bridge_fwd_allocator_tbl_32
    DQ stub_bridge_fwd_allocator_tbl_33
    DQ stub_bridge_fwd_allocator_tbl_34
    DQ stub_bridge_fwd_allocator_tbl_35
    DQ stub_bridge_fwd_allocator_tbl_36
    DQ stub_bridge_fwd_allocator_tbl_37
    DQ stub_bridge_fwd_allocator_tbl_38
    DQ stub_bridge_fwd_allocator_tbl_39
    DQ stub_bridge_fwd_allocator_tbl_40
    DQ stub_bridge_fwd_allocator_tbl_41
    DQ stub_bridge_fwd_allocator_tbl_42
    DQ stub_bridge_fwd_allocator_tbl_43
    DQ stub_bridge_fwd_allocator_tbl_44
    DQ stub_bridge_fwd_allocator_tbl_45
    DQ stub_bridge_fwd_allocator_tbl_46
    DQ stub_bridge_fwd_allocator_tbl_47
    DQ stub_bridge_fwd_allocator_tbl_48
    DQ stub_bridge_fwd_allocator_tbl_49
    DQ stub_bridge_fwd_allocator_tbl_50
    DQ stub_bridge_fwd_allocator_tbl_51
    DQ stub_bridge_fwd_allocator_tbl_52
    DQ stub_bridge_fwd_allocator_tbl_53
    DQ stub_bridge_fwd_allocator_tbl_54
    DQ stub_bridge_fwd_allocator_tbl_55
    DQ stub_bridge_fwd_allocator_tbl_56
    DQ stub_bridge_fwd_allocator_tbl_57
    DQ stub_bridge_fwd_allocator_tbl_58
    DQ stub_bridge_fwd_allocator_tbl_59
    DQ stub_bridge_fwd_allocator_tbl_60
    DQ stub_bridge_fwd_allocator_tbl_61
    DQ stub_bridge_fwd_allocator_tbl_62
    DQ stub_bridge_fwd_allocator_tbl_63
    DQ stub_bridge_fwd_allocator_tbl_64
    DQ stub_bridge_fwd_allocator_tbl_65
    DQ stub_bridge_fwd_allocator_tbl_66
    DQ stub_bridge_fwd_allocator_tbl_67
    DQ stub_bridge_fwd_allocator_tbl_68
    DQ stub_bridge_fwd_allocator_tbl_69
    DQ stub_bridge_fwd_allocator_tbl_70
    DQ stub_bridge_fwd_allocator_tbl_71
    DQ stub_bridge_fwd_allocator_tbl_72
    DQ stub_bridge_fwd_allocator_tbl_73
    DQ stub_bridge_fwd_allocator_tbl_74
    DQ stub_bridge_fwd_allocator_tbl_75
    DQ stub_bridge_fwd_allocator_tbl_76
    DQ stub_bridge_fwd_allocator_tbl_77
    DQ stub_bridge_fwd_allocator_tbl_78
    DQ stub_bridge_fwd_allocator_tbl_79
    DQ stub_bridge_fwd_allocator_tbl_80
    DQ stub_bridge_fwd_allocator_tbl_81
    DQ stub_bridge_fwd_allocator_tbl_82
    DQ stub_bridge_fwd_allocator_tbl_83
    DQ stub_bridge_fwd_allocator_tbl_84
    DQ stub_bridge_fwd_allocator_tbl_85
    DQ stub_bridge_fwd_allocator_tbl_86
    DQ stub_bridge_fwd_allocator_tbl_87
    DQ stub_bridge_fwd_allocator_tbl_88
    DQ stub_bridge_fwd_allocator_tbl_89
    DQ stub_bridge_fwd_allocator_tbl_90
    DQ stub_bridge_fwd_allocator_tbl_91
    DQ stub_bridge_fwd_allocator_tbl_92
    DQ stub_bridge_fwd_allocator_tbl_93
    DQ stub_bridge_fwd_allocator_tbl_94
    DQ stub_bridge_fwd_allocator_tbl_95
    DQ stub_bridge_fwd_allocator_tbl_96
    DQ stub_bridge_fwd_allocator_tbl_97
    DQ stub_bridge_fwd_allocator_tbl_98
    DQ stub_bridge_fwd_allocator_tbl_99
    DQ stub_bridge_fwd_allocator_tbl_100
    DQ stub_bridge_fwd_allocator_tbl_101
    DQ stub_bridge_fwd_allocator_tbl_102
    DQ stub_bridge_fwd_allocator_tbl_103
    DQ stub_bridge_fwd_allocator_tbl_104
    DQ stub_bridge_fwd_allocator_tbl_105
    DQ stub_bridge_fwd_allocator_tbl_106
    DQ stub_bridge_fwd_allocator_tbl_107
    DQ stub_bridge_fwd_allocator_tbl_108
    DQ stub_bridge_fwd_allocator_tbl_109
    DQ stub_bridge_fwd_allocator_tbl_110
    DQ stub_bridge_fwd_allocator_tbl_111
    DQ stub_bridge_fwd_allocator_tbl_112
    DQ stub_bridge_fwd_allocator_tbl_113
    DQ stub_bridge_fwd_allocator_tbl_114
    DQ stub_bridge_fwd_allocator_tbl_115
    DQ stub_bridge_fwd_allocator_tbl_116
    DQ stub_bridge_fwd_allocator_tbl_117
    DQ stub_bridge_fwd_allocator_tbl_118
    DQ stub_bridge_fwd_allocator_tbl_119
    DQ stub_bridge_fwd_allocator_tbl_120
    DQ stub_bridge_fwd_allocator_tbl_121
    DQ stub_bridge_fwd_allocator_tbl_122
    DQ stub_bridge_fwd_allocator_tbl_123
    DQ stub_bridge_fwd_allocator_tbl_124
    DQ stub_bridge_fwd_allocator_tbl_125
    DQ stub_bridge_fwd_allocator_tbl_126
    DQ stub_bridge_fwd_allocator_tbl_127
    DQ stub_bridge_fwd_allocator_tbl_128
    DQ stub_bridge_fwd_allocator_tbl_129
    DQ stub_bridge_fwd_allocator_tbl_130
    DQ stub_bridge_fwd_allocator_tbl_131
    DQ stub_bridge_fwd_allocator_tbl_132
    DQ stub_bridge_fwd_allocator_tbl_133
    DQ stub_bridge_fwd_allocator_tbl_134
    DQ stub_bridge_fwd_allocator_tbl_135
    DQ stub_bridge_fwd_allocator_tbl_136
    DQ stub_bridge_fwd_allocator_tbl_137
    DQ stub_bridge_fwd_allocator_tbl_138
    DQ stub_bridge_fwd_allocator_tbl_139
    DQ stub_bridge_fwd_allocator_tbl_140
    DQ stub_bridge_fwd_allocator_tbl_141
    DQ stub_bridge_fwd_allocator_tbl_142
    DQ stub_bridge_fwd_allocator_tbl_143
    DQ stub_bridge_fwd_allocator_tbl_144
    DQ stub_bridge_fwd_allocator_tbl_145
    DQ stub_bridge_fwd_allocator_tbl_146
    DQ stub_bridge_fwd_allocator_tbl_147
    DQ stub_bridge_fwd_allocator_tbl_148
    DQ stub_bridge_fwd_allocator_tbl_149
    DQ stub_bridge_fwd_allocator_tbl_150
    DQ stub_bridge_fwd_allocator_tbl_151
    DQ stub_bridge_fwd_allocator_tbl_152
    DQ stub_bridge_fwd_allocator_tbl_153
    DQ stub_bridge_fwd_allocator_tbl_154
    DQ stub_bridge_fwd_allocator_tbl_155
    DQ stub_bridge_fwd_allocator_tbl_156
    DQ stub_bridge_fwd_allocator_tbl_157
    DQ stub_bridge_fwd_allocator_tbl_158
    DQ stub_bridge_fwd_allocator_tbl_159
PUBLIC bridge_high_list_tbl
bridge_high_list_tbl LABEL QWORD
    DQ stub_bridge_high_list_tbl_0
    DQ stub_bridge_high_list_tbl_1
    DQ stub_bridge_high_list_tbl_2
    DQ stub_bridge_high_list_tbl_3
    DQ stub_bridge_high_list_tbl_4
    DQ stub_bridge_high_list_tbl_5
    DQ stub_bridge_high_list_tbl_6
    DQ stub_bridge_high_list_tbl_7
    DQ stub_bridge_high_list_tbl_8
    DQ stub_bridge_high_list_tbl_9
    DQ stub_bridge_high_list_tbl_10
    DQ stub_bridge_high_list_tbl_11
    DQ stub_bridge_high_list_tbl_12
    DQ stub_bridge_high_list_tbl_13
    DQ stub_bridge_high_list_tbl_14
    DQ stub_bridge_high_list_tbl_15
    DQ stub_bridge_high_list_tbl_16
    DQ stub_bridge_high_list_tbl_17
    DQ stub_bridge_high_list_tbl_18
    DQ stub_bridge_high_list_tbl_19
    DQ stub_bridge_high_list_tbl_20
    DQ stub_bridge_high_list_tbl_21
    DQ stub_bridge_high_list_tbl_22
    DQ stub_bridge_high_list_tbl_23
    DQ stub_bridge_high_list_tbl_24
    DQ stub_bridge_high_list_tbl_25
    DQ stub_bridge_high_list_tbl_26
    DQ stub_bridge_high_list_tbl_27
    DQ stub_bridge_high_list_tbl_28
    DQ stub_bridge_high_list_tbl_29
    DQ stub_bridge_high_list_tbl_30
    DQ stub_bridge_high_list_tbl_31
    DQ stub_bridge_high_list_tbl_32
    DQ stub_bridge_high_list_tbl_33
    DQ stub_bridge_high_list_tbl_34
    DQ stub_bridge_high_list_tbl_35
    DQ stub_bridge_high_list_tbl_36
    DQ stub_bridge_high_list_tbl_37
    DQ stub_bridge_high_list_tbl_38
    DQ stub_bridge_high_list_tbl_39
    DQ stub_bridge_high_list_tbl_40
    DQ stub_bridge_high_list_tbl_41
    DQ stub_bridge_high_list_tbl_42
    DQ stub_bridge_high_list_tbl_43
    DQ stub_bridge_high_list_tbl_44
    DQ stub_bridge_high_list_tbl_45
    DQ stub_bridge_high_list_tbl_46
    DQ stub_bridge_high_list_tbl_47
    DQ stub_bridge_high_list_tbl_48
    DQ stub_bridge_high_list_tbl_49
    DQ stub_bridge_high_list_tbl_50
    DQ stub_bridge_high_list_tbl_51
    DQ stub_bridge_high_list_tbl_52
    DQ stub_bridge_high_list_tbl_53
    DQ stub_bridge_high_list_tbl_54
    DQ stub_bridge_high_list_tbl_55
    DQ stub_bridge_high_list_tbl_56
    DQ stub_bridge_high_list_tbl_57
    DQ stub_bridge_high_list_tbl_58
    DQ stub_bridge_high_list_tbl_59
    DQ stub_bridge_high_list_tbl_60
    DQ stub_bridge_high_list_tbl_61
    DQ stub_bridge_high_list_tbl_62
    DQ stub_bridge_high_list_tbl_63
    DQ stub_bridge_high_list_tbl_64
    DQ stub_bridge_high_list_tbl_65
    DQ stub_bridge_high_list_tbl_66
    DQ stub_bridge_high_list_tbl_67
    DQ stub_bridge_high_list_tbl_68
    DQ stub_bridge_high_list_tbl_69
    DQ stub_bridge_high_list_tbl_70
    DQ stub_bridge_high_list_tbl_71
    DQ stub_bridge_high_list_tbl_72
    DQ stub_bridge_high_list_tbl_73
    DQ stub_bridge_high_list_tbl_74
    DQ stub_bridge_high_list_tbl_75
    DQ stub_bridge_high_list_tbl_76
    DQ stub_bridge_high_list_tbl_77
    DQ stub_bridge_high_list_tbl_78
    DQ stub_bridge_high_list_tbl_79
    DQ stub_bridge_high_list_tbl_80
    DQ stub_bridge_high_list_tbl_81
    DQ stub_bridge_high_list_tbl_82
    DQ stub_bridge_high_list_tbl_83
    DQ stub_bridge_high_list_tbl_84
    DQ stub_bridge_high_list_tbl_85
    DQ stub_bridge_high_list_tbl_86
    DQ stub_bridge_high_list_tbl_87
    DQ stub_bridge_high_list_tbl_88
    DQ stub_bridge_high_list_tbl_89
    DQ stub_bridge_high_list_tbl_90
    DQ stub_bridge_high_list_tbl_91
    DQ stub_bridge_high_list_tbl_92
    DQ stub_bridge_high_list_tbl_93
    DQ stub_bridge_high_list_tbl_94
    DQ stub_bridge_high_list_tbl_95
    DQ stub_bridge_high_list_tbl_96
    DQ stub_bridge_high_list_tbl_97
    DQ stub_bridge_high_list_tbl_98
    DQ stub_bridge_high_list_tbl_99
    DQ stub_bridge_high_list_tbl_100
    DQ stub_bridge_high_list_tbl_101
    DQ stub_bridge_high_list_tbl_102
    DQ stub_bridge_high_list_tbl_103
    DQ stub_bridge_high_list_tbl_104
    DQ stub_bridge_high_list_tbl_105
    DQ stub_bridge_high_list_tbl_106
    DQ stub_bridge_high_list_tbl_107
    DQ stub_bridge_high_list_tbl_108
    DQ stub_bridge_high_list_tbl_109
    DQ stub_bridge_high_list_tbl_110
    DQ stub_bridge_high_list_tbl_111
    DQ stub_bridge_high_list_tbl_112
    DQ stub_bridge_high_list_tbl_113
    DQ stub_bridge_high_list_tbl_114
    DQ stub_bridge_high_list_tbl_115
    DQ stub_bridge_high_list_tbl_116
    DQ stub_bridge_high_list_tbl_117
    DQ stub_bridge_high_list_tbl_118
    DQ stub_bridge_high_list_tbl_119
    DQ stub_bridge_high_list_tbl_120
    DQ stub_bridge_high_list_tbl_121
    DQ stub_bridge_high_list_tbl_122
    DQ stub_bridge_high_list_tbl_123
    DQ stub_bridge_high_list_tbl_124
    DQ stub_bridge_high_list_tbl_125
    DQ stub_bridge_high_list_tbl_126
    DQ stub_bridge_high_list_tbl_127
    DQ stub_bridge_high_list_tbl_128
    DQ stub_bridge_high_list_tbl_129
    DQ stub_bridge_high_list_tbl_130
    DQ stub_bridge_high_list_tbl_131
    DQ stub_bridge_high_list_tbl_132
    DQ stub_bridge_high_list_tbl_133
    DQ stub_bridge_high_list_tbl_134
    DQ stub_bridge_high_list_tbl_135
    DQ stub_bridge_high_list_tbl_136
    DQ stub_bridge_high_list_tbl_137
    DQ stub_bridge_high_list_tbl_138
    DQ stub_bridge_high_list_tbl_139
    DQ stub_bridge_high_list_tbl_140
    DQ stub_bridge_high_list_tbl_141
    DQ stub_bridge_high_list_tbl_142
    DQ stub_bridge_high_list_tbl_143
    DQ stub_bridge_high_list_tbl_144
    DQ stub_bridge_high_list_tbl_145
    DQ stub_bridge_high_list_tbl_146
    DQ stub_bridge_high_list_tbl_147
    DQ stub_bridge_high_list_tbl_148
    DQ stub_bridge_high_list_tbl_149
    DQ stub_bridge_high_list_tbl_150
    DQ stub_bridge_high_list_tbl_151
    DQ stub_bridge_high_list_tbl_152
    DQ stub_bridge_high_list_tbl_153
    DQ stub_bridge_high_list_tbl_154
    DQ stub_bridge_high_list_tbl_155
    DQ stub_bridge_high_list_tbl_156
    DQ stub_bridge_high_list_tbl_157
    DQ stub_bridge_high_list_tbl_158
    DQ stub_bridge_high_list_tbl_159
PUBLIC bridge_high_queue_tbl
bridge_high_queue_tbl LABEL QWORD
    DQ stub_bridge_high_queue_tbl_0
    DQ stub_bridge_high_queue_tbl_1
    DQ stub_bridge_high_queue_tbl_2
    DQ stub_bridge_high_queue_tbl_3
    DQ stub_bridge_high_queue_tbl_4
    DQ stub_bridge_high_queue_tbl_5
    DQ stub_bridge_high_queue_tbl_6
    DQ stub_bridge_high_queue_tbl_7
    DQ stub_bridge_high_queue_tbl_8
    DQ stub_bridge_high_queue_tbl_9
    DQ stub_bridge_high_queue_tbl_10
    DQ stub_bridge_high_queue_tbl_11
    DQ stub_bridge_high_queue_tbl_12
    DQ stub_bridge_high_queue_tbl_13
    DQ stub_bridge_high_queue_tbl_14
    DQ stub_bridge_high_queue_tbl_15
    DQ stub_bridge_high_queue_tbl_16
    DQ stub_bridge_high_queue_tbl_17
    DQ stub_bridge_high_queue_tbl_18
    DQ stub_bridge_high_queue_tbl_19
    DQ stub_bridge_high_queue_tbl_20
    DQ stub_bridge_high_queue_tbl_21
    DQ stub_bridge_high_queue_tbl_22
    DQ stub_bridge_high_queue_tbl_23
    DQ stub_bridge_high_queue_tbl_24
    DQ stub_bridge_high_queue_tbl_25
    DQ stub_bridge_high_queue_tbl_26
    DQ stub_bridge_high_queue_tbl_27
    DQ stub_bridge_high_queue_tbl_28
    DQ stub_bridge_high_queue_tbl_29
    DQ stub_bridge_high_queue_tbl_30
    DQ stub_bridge_high_queue_tbl_31
    DQ stub_bridge_high_queue_tbl_32
    DQ stub_bridge_high_queue_tbl_33
    DQ stub_bridge_high_queue_tbl_34
    DQ stub_bridge_high_queue_tbl_35
    DQ stub_bridge_high_queue_tbl_36
    DQ stub_bridge_high_queue_tbl_37
    DQ stub_bridge_high_queue_tbl_38
    DQ stub_bridge_high_queue_tbl_39
    DQ stub_bridge_high_queue_tbl_40
    DQ stub_bridge_high_queue_tbl_41
    DQ stub_bridge_high_queue_tbl_42
    DQ stub_bridge_high_queue_tbl_43
    DQ stub_bridge_high_queue_tbl_44
    DQ stub_bridge_high_queue_tbl_45
    DQ stub_bridge_high_queue_tbl_46
    DQ stub_bridge_high_queue_tbl_47
    DQ stub_bridge_high_queue_tbl_48
    DQ stub_bridge_high_queue_tbl_49
    DQ stub_bridge_high_queue_tbl_50
    DQ stub_bridge_high_queue_tbl_51
    DQ stub_bridge_high_queue_tbl_52
    DQ stub_bridge_high_queue_tbl_53
    DQ stub_bridge_high_queue_tbl_54
    DQ stub_bridge_high_queue_tbl_55
    DQ stub_bridge_high_queue_tbl_56
    DQ stub_bridge_high_queue_tbl_57
    DQ stub_bridge_high_queue_tbl_58
    DQ stub_bridge_high_queue_tbl_59
    DQ stub_bridge_high_queue_tbl_60
    DQ stub_bridge_high_queue_tbl_61
    DQ stub_bridge_high_queue_tbl_62
    DQ stub_bridge_high_queue_tbl_63
    DQ stub_bridge_high_queue_tbl_64
    DQ stub_bridge_high_queue_tbl_65
    DQ stub_bridge_high_queue_tbl_66
    DQ stub_bridge_high_queue_tbl_67
    DQ stub_bridge_high_queue_tbl_68
    DQ stub_bridge_high_queue_tbl_69
    DQ stub_bridge_high_queue_tbl_70
    DQ stub_bridge_high_queue_tbl_71
    DQ stub_bridge_high_queue_tbl_72
    DQ stub_bridge_high_queue_tbl_73
    DQ stub_bridge_high_queue_tbl_74
    DQ stub_bridge_high_queue_tbl_75
    DQ stub_bridge_high_queue_tbl_76
    DQ stub_bridge_high_queue_tbl_77
    DQ stub_bridge_high_queue_tbl_78
    DQ stub_bridge_high_queue_tbl_79
    DQ stub_bridge_high_queue_tbl_80
    DQ stub_bridge_high_queue_tbl_81
    DQ stub_bridge_high_queue_tbl_82
    DQ stub_bridge_high_queue_tbl_83
    DQ stub_bridge_high_queue_tbl_84
    DQ stub_bridge_high_queue_tbl_85
    DQ stub_bridge_high_queue_tbl_86
    DQ stub_bridge_high_queue_tbl_87
    DQ stub_bridge_high_queue_tbl_88
    DQ stub_bridge_high_queue_tbl_89
    DQ stub_bridge_high_queue_tbl_90
    DQ stub_bridge_high_queue_tbl_91
    DQ stub_bridge_high_queue_tbl_92
    DQ stub_bridge_high_queue_tbl_93
    DQ stub_bridge_high_queue_tbl_94
    DQ stub_bridge_high_queue_tbl_95
    DQ stub_bridge_high_queue_tbl_96
    DQ stub_bridge_high_queue_tbl_97
    DQ stub_bridge_high_queue_tbl_98
    DQ stub_bridge_high_queue_tbl_99
    DQ stub_bridge_high_queue_tbl_100
    DQ stub_bridge_high_queue_tbl_101
    DQ stub_bridge_high_queue_tbl_102
    DQ stub_bridge_high_queue_tbl_103
    DQ stub_bridge_high_queue_tbl_104
    DQ stub_bridge_high_queue_tbl_105
    DQ stub_bridge_high_queue_tbl_106
    DQ stub_bridge_high_queue_tbl_107
    DQ stub_bridge_high_queue_tbl_108
    DQ stub_bridge_high_queue_tbl_109
    DQ stub_bridge_high_queue_tbl_110
    DQ stub_bridge_high_queue_tbl_111
    DQ stub_bridge_high_queue_tbl_112
    DQ stub_bridge_high_queue_tbl_113
    DQ stub_bridge_high_queue_tbl_114
    DQ stub_bridge_high_queue_tbl_115
    DQ stub_bridge_high_queue_tbl_116
    DQ stub_bridge_high_queue_tbl_117
    DQ stub_bridge_high_queue_tbl_118
    DQ stub_bridge_high_queue_tbl_119
    DQ stub_bridge_high_queue_tbl_120
    DQ stub_bridge_high_queue_tbl_121
    DQ stub_bridge_high_queue_tbl_122
    DQ stub_bridge_high_queue_tbl_123
    DQ stub_bridge_high_queue_tbl_124
    DQ stub_bridge_high_queue_tbl_125
    DQ stub_bridge_high_queue_tbl_126
    DQ stub_bridge_high_queue_tbl_127
    DQ stub_bridge_high_queue_tbl_128
    DQ stub_bridge_high_queue_tbl_129
    DQ stub_bridge_high_queue_tbl_130
    DQ stub_bridge_high_queue_tbl_131
    DQ stub_bridge_high_queue_tbl_132
    DQ stub_bridge_high_queue_tbl_133
    DQ stub_bridge_high_queue_tbl_134
    DQ stub_bridge_high_queue_tbl_135
    DQ stub_bridge_high_queue_tbl_136
    DQ stub_bridge_high_queue_tbl_137
    DQ stub_bridge_high_queue_tbl_138
    DQ stub_bridge_high_queue_tbl_139
    DQ stub_bridge_high_queue_tbl_140
    DQ stub_bridge_high_queue_tbl_141
    DQ stub_bridge_high_queue_tbl_142
    DQ stub_bridge_high_queue_tbl_143
    DQ stub_bridge_high_queue_tbl_144
    DQ stub_bridge_high_queue_tbl_145
    DQ stub_bridge_high_queue_tbl_146
    DQ stub_bridge_high_queue_tbl_147
    DQ stub_bridge_high_queue_tbl_148
    DQ stub_bridge_high_queue_tbl_149
    DQ stub_bridge_high_queue_tbl_150
    DQ stub_bridge_high_queue_tbl_151
    DQ stub_bridge_high_queue_tbl_152
    DQ stub_bridge_high_queue_tbl_153
    DQ stub_bridge_high_queue_tbl_154
    DQ stub_bridge_high_queue_tbl_155
    DQ stub_bridge_high_queue_tbl_156
    DQ stub_bridge_high_queue_tbl_157
    DQ stub_bridge_high_queue_tbl_158
    DQ stub_bridge_high_queue_tbl_159
PUBLIC bridge_high_fence_tbl
bridge_high_fence_tbl LABEL QWORD
    DQ stub_bridge_high_fence_tbl_0
    DQ stub_bridge_high_fence_tbl_1
    DQ stub_bridge_high_fence_tbl_2
    DQ stub_bridge_high_fence_tbl_3
    DQ stub_bridge_high_fence_tbl_4
    DQ stub_bridge_high_fence_tbl_5
    DQ stub_bridge_high_fence_tbl_6
    DQ stub_bridge_high_fence_tbl_7
    DQ stub_bridge_high_fence_tbl_8
    DQ stub_bridge_high_fence_tbl_9
    DQ stub_bridge_high_fence_tbl_10
    DQ stub_bridge_high_fence_tbl_11
    DQ stub_bridge_high_fence_tbl_12
    DQ stub_bridge_high_fence_tbl_13
    DQ stub_bridge_high_fence_tbl_14
    DQ stub_bridge_high_fence_tbl_15
    DQ stub_bridge_high_fence_tbl_16
    DQ stub_bridge_high_fence_tbl_17
    DQ stub_bridge_high_fence_tbl_18
    DQ stub_bridge_high_fence_tbl_19
    DQ stub_bridge_high_fence_tbl_20
    DQ stub_bridge_high_fence_tbl_21
    DQ stub_bridge_high_fence_tbl_22
    DQ stub_bridge_high_fence_tbl_23
    DQ stub_bridge_high_fence_tbl_24
    DQ stub_bridge_high_fence_tbl_25
    DQ stub_bridge_high_fence_tbl_26
    DQ stub_bridge_high_fence_tbl_27
    DQ stub_bridge_high_fence_tbl_28
    DQ stub_bridge_high_fence_tbl_29
    DQ stub_bridge_high_fence_tbl_30
    DQ stub_bridge_high_fence_tbl_31
    DQ stub_bridge_high_fence_tbl_32
    DQ stub_bridge_high_fence_tbl_33
    DQ stub_bridge_high_fence_tbl_34
    DQ stub_bridge_high_fence_tbl_35
    DQ stub_bridge_high_fence_tbl_36
    DQ stub_bridge_high_fence_tbl_37
    DQ stub_bridge_high_fence_tbl_38
    DQ stub_bridge_high_fence_tbl_39
    DQ stub_bridge_high_fence_tbl_40
    DQ stub_bridge_high_fence_tbl_41
    DQ stub_bridge_high_fence_tbl_42
    DQ stub_bridge_high_fence_tbl_43
    DQ stub_bridge_high_fence_tbl_44
    DQ stub_bridge_high_fence_tbl_45
    DQ stub_bridge_high_fence_tbl_46
    DQ stub_bridge_high_fence_tbl_47
    DQ stub_bridge_high_fence_tbl_48
    DQ stub_bridge_high_fence_tbl_49
    DQ stub_bridge_high_fence_tbl_50
    DQ stub_bridge_high_fence_tbl_51
    DQ stub_bridge_high_fence_tbl_52
    DQ stub_bridge_high_fence_tbl_53
    DQ stub_bridge_high_fence_tbl_54
    DQ stub_bridge_high_fence_tbl_55
    DQ stub_bridge_high_fence_tbl_56
    DQ stub_bridge_high_fence_tbl_57
    DQ stub_bridge_high_fence_tbl_58
    DQ stub_bridge_high_fence_tbl_59
    DQ stub_bridge_high_fence_tbl_60
    DQ stub_bridge_high_fence_tbl_61
    DQ stub_bridge_high_fence_tbl_62
    DQ stub_bridge_high_fence_tbl_63
    DQ stub_bridge_high_fence_tbl_64
    DQ stub_bridge_high_fence_tbl_65
    DQ stub_bridge_high_fence_tbl_66
    DQ stub_bridge_high_fence_tbl_67
    DQ stub_bridge_high_fence_tbl_68
    DQ stub_bridge_high_fence_tbl_69
    DQ stub_bridge_high_fence_tbl_70
    DQ stub_bridge_high_fence_tbl_71
    DQ stub_bridge_high_fence_tbl_72
    DQ stub_bridge_high_fence_tbl_73
    DQ stub_bridge_high_fence_tbl_74
    DQ stub_bridge_high_fence_tbl_75
    DQ stub_bridge_high_fence_tbl_76
    DQ stub_bridge_high_fence_tbl_77
    DQ stub_bridge_high_fence_tbl_78
    DQ stub_bridge_high_fence_tbl_79
    DQ stub_bridge_high_fence_tbl_80
    DQ stub_bridge_high_fence_tbl_81
    DQ stub_bridge_high_fence_tbl_82
    DQ stub_bridge_high_fence_tbl_83
    DQ stub_bridge_high_fence_tbl_84
    DQ stub_bridge_high_fence_tbl_85
    DQ stub_bridge_high_fence_tbl_86
    DQ stub_bridge_high_fence_tbl_87
    DQ stub_bridge_high_fence_tbl_88
    DQ stub_bridge_high_fence_tbl_89
    DQ stub_bridge_high_fence_tbl_90
    DQ stub_bridge_high_fence_tbl_91
    DQ stub_bridge_high_fence_tbl_92
    DQ stub_bridge_high_fence_tbl_93
    DQ stub_bridge_high_fence_tbl_94
    DQ stub_bridge_high_fence_tbl_95
    DQ stub_bridge_high_fence_tbl_96
    DQ stub_bridge_high_fence_tbl_97
    DQ stub_bridge_high_fence_tbl_98
    DQ stub_bridge_high_fence_tbl_99
    DQ stub_bridge_high_fence_tbl_100
    DQ stub_bridge_high_fence_tbl_101
    DQ stub_bridge_high_fence_tbl_102
    DQ stub_bridge_high_fence_tbl_103
    DQ stub_bridge_high_fence_tbl_104
    DQ stub_bridge_high_fence_tbl_105
    DQ stub_bridge_high_fence_tbl_106
    DQ stub_bridge_high_fence_tbl_107
    DQ stub_bridge_high_fence_tbl_108
    DQ stub_bridge_high_fence_tbl_109
    DQ stub_bridge_high_fence_tbl_110
    DQ stub_bridge_high_fence_tbl_111
    DQ stub_bridge_high_fence_tbl_112
    DQ stub_bridge_high_fence_tbl_113
    DQ stub_bridge_high_fence_tbl_114
    DQ stub_bridge_high_fence_tbl_115
    DQ stub_bridge_high_fence_tbl_116
    DQ stub_bridge_high_fence_tbl_117
    DQ stub_bridge_high_fence_tbl_118
    DQ stub_bridge_high_fence_tbl_119
    DQ stub_bridge_high_fence_tbl_120
    DQ stub_bridge_high_fence_tbl_121
    DQ stub_bridge_high_fence_tbl_122
    DQ stub_bridge_high_fence_tbl_123
    DQ stub_bridge_high_fence_tbl_124
    DQ stub_bridge_high_fence_tbl_125
    DQ stub_bridge_high_fence_tbl_126
    DQ stub_bridge_high_fence_tbl_127
    DQ stub_bridge_high_fence_tbl_128
    DQ stub_bridge_high_fence_tbl_129
    DQ stub_bridge_high_fence_tbl_130
    DQ stub_bridge_high_fence_tbl_131
    DQ stub_bridge_high_fence_tbl_132
    DQ stub_bridge_high_fence_tbl_133
    DQ stub_bridge_high_fence_tbl_134
    DQ stub_bridge_high_fence_tbl_135
    DQ stub_bridge_high_fence_tbl_136
    DQ stub_bridge_high_fence_tbl_137
    DQ stub_bridge_high_fence_tbl_138
    DQ stub_bridge_high_fence_tbl_139
    DQ stub_bridge_high_fence_tbl_140
    DQ stub_bridge_high_fence_tbl_141
    DQ stub_bridge_high_fence_tbl_142
    DQ stub_bridge_high_fence_tbl_143
    DQ stub_bridge_high_fence_tbl_144
    DQ stub_bridge_high_fence_tbl_145
    DQ stub_bridge_high_fence_tbl_146
    DQ stub_bridge_high_fence_tbl_147
    DQ stub_bridge_high_fence_tbl_148
    DQ stub_bridge_high_fence_tbl_149
    DQ stub_bridge_high_fence_tbl_150
    DQ stub_bridge_high_fence_tbl_151
    DQ stub_bridge_high_fence_tbl_152
    DQ stub_bridge_high_fence_tbl_153
    DQ stub_bridge_high_fence_tbl_154
    DQ stub_bridge_high_fence_tbl_155
    DQ stub_bridge_high_fence_tbl_156
    DQ stub_bridge_high_fence_tbl_157
    DQ stub_bridge_high_fence_tbl_158
    DQ stub_bridge_high_fence_tbl_159
PUBLIC bridge_high_allocator_tbl
bridge_high_allocator_tbl LABEL QWORD
    DQ stub_bridge_high_allocator_tbl_0
    DQ stub_bridge_high_allocator_tbl_1
    DQ stub_bridge_high_allocator_tbl_2
    DQ stub_bridge_high_allocator_tbl_3
    DQ stub_bridge_high_allocator_tbl_4
    DQ stub_bridge_high_allocator_tbl_5
    DQ stub_bridge_high_allocator_tbl_6
    DQ stub_bridge_high_allocator_tbl_7
    DQ stub_bridge_high_allocator_tbl_8
    DQ stub_bridge_high_allocator_tbl_9
    DQ stub_bridge_high_allocator_tbl_10
    DQ stub_bridge_high_allocator_tbl_11
    DQ stub_bridge_high_allocator_tbl_12
    DQ stub_bridge_high_allocator_tbl_13
    DQ stub_bridge_high_allocator_tbl_14
    DQ stub_bridge_high_allocator_tbl_15
    DQ stub_bridge_high_allocator_tbl_16
    DQ stub_bridge_high_allocator_tbl_17
    DQ stub_bridge_high_allocator_tbl_18
    DQ stub_bridge_high_allocator_tbl_19
    DQ stub_bridge_high_allocator_tbl_20
    DQ stub_bridge_high_allocator_tbl_21
    DQ stub_bridge_high_allocator_tbl_22
    DQ stub_bridge_high_allocator_tbl_23
    DQ stub_bridge_high_allocator_tbl_24
    DQ stub_bridge_high_allocator_tbl_25
    DQ stub_bridge_high_allocator_tbl_26
    DQ stub_bridge_high_allocator_tbl_27
    DQ stub_bridge_high_allocator_tbl_28
    DQ stub_bridge_high_allocator_tbl_29
    DQ stub_bridge_high_allocator_tbl_30
    DQ stub_bridge_high_allocator_tbl_31
    DQ stub_bridge_high_allocator_tbl_32
    DQ stub_bridge_high_allocator_tbl_33
    DQ stub_bridge_high_allocator_tbl_34
    DQ stub_bridge_high_allocator_tbl_35
    DQ stub_bridge_high_allocator_tbl_36
    DQ stub_bridge_high_allocator_tbl_37
    DQ stub_bridge_high_allocator_tbl_38
    DQ stub_bridge_high_allocator_tbl_39
    DQ stub_bridge_high_allocator_tbl_40
    DQ stub_bridge_high_allocator_tbl_41
    DQ stub_bridge_high_allocator_tbl_42
    DQ stub_bridge_high_allocator_tbl_43
    DQ stub_bridge_high_allocator_tbl_44
    DQ stub_bridge_high_allocator_tbl_45
    DQ stub_bridge_high_allocator_tbl_46
    DQ stub_bridge_high_allocator_tbl_47
    DQ stub_bridge_high_allocator_tbl_48
    DQ stub_bridge_high_allocator_tbl_49
    DQ stub_bridge_high_allocator_tbl_50
    DQ stub_bridge_high_allocator_tbl_51
    DQ stub_bridge_high_allocator_tbl_52
    DQ stub_bridge_high_allocator_tbl_53
    DQ stub_bridge_high_allocator_tbl_54
    DQ stub_bridge_high_allocator_tbl_55
    DQ stub_bridge_high_allocator_tbl_56
    DQ stub_bridge_high_allocator_tbl_57
    DQ stub_bridge_high_allocator_tbl_58
    DQ stub_bridge_high_allocator_tbl_59
    DQ stub_bridge_high_allocator_tbl_60
    DQ stub_bridge_high_allocator_tbl_61
    DQ stub_bridge_high_allocator_tbl_62
    DQ stub_bridge_high_allocator_tbl_63
    DQ stub_bridge_high_allocator_tbl_64
    DQ stub_bridge_high_allocator_tbl_65
    DQ stub_bridge_high_allocator_tbl_66
    DQ stub_bridge_high_allocator_tbl_67
    DQ stub_bridge_high_allocator_tbl_68
    DQ stub_bridge_high_allocator_tbl_69
    DQ stub_bridge_high_allocator_tbl_70
    DQ stub_bridge_high_allocator_tbl_71
    DQ stub_bridge_high_allocator_tbl_72
    DQ stub_bridge_high_allocator_tbl_73
    DQ stub_bridge_high_allocator_tbl_74
    DQ stub_bridge_high_allocator_tbl_75
    DQ stub_bridge_high_allocator_tbl_76
    DQ stub_bridge_high_allocator_tbl_77
    DQ stub_bridge_high_allocator_tbl_78
    DQ stub_bridge_high_allocator_tbl_79
    DQ stub_bridge_high_allocator_tbl_80
    DQ stub_bridge_high_allocator_tbl_81
    DQ stub_bridge_high_allocator_tbl_82
    DQ stub_bridge_high_allocator_tbl_83
    DQ stub_bridge_high_allocator_tbl_84
    DQ stub_bridge_high_allocator_tbl_85
    DQ stub_bridge_high_allocator_tbl_86
    DQ stub_bridge_high_allocator_tbl_87
    DQ stub_bridge_high_allocator_tbl_88
    DQ stub_bridge_high_allocator_tbl_89
    DQ stub_bridge_high_allocator_tbl_90
    DQ stub_bridge_high_allocator_tbl_91
    DQ stub_bridge_high_allocator_tbl_92
    DQ stub_bridge_high_allocator_tbl_93
    DQ stub_bridge_high_allocator_tbl_94
    DQ stub_bridge_high_allocator_tbl_95
    DQ stub_bridge_high_allocator_tbl_96
    DQ stub_bridge_high_allocator_tbl_97
    DQ stub_bridge_high_allocator_tbl_98
    DQ stub_bridge_high_allocator_tbl_99
    DQ stub_bridge_high_allocator_tbl_100
    DQ stub_bridge_high_allocator_tbl_101
    DQ stub_bridge_high_allocator_tbl_102
    DQ stub_bridge_high_allocator_tbl_103
    DQ stub_bridge_high_allocator_tbl_104
    DQ stub_bridge_high_allocator_tbl_105
    DQ stub_bridge_high_allocator_tbl_106
    DQ stub_bridge_high_allocator_tbl_107
    DQ stub_bridge_high_allocator_tbl_108
    DQ stub_bridge_high_allocator_tbl_109
    DQ stub_bridge_high_allocator_tbl_110
    DQ stub_bridge_high_allocator_tbl_111
    DQ stub_bridge_high_allocator_tbl_112
    DQ stub_bridge_high_allocator_tbl_113
    DQ stub_bridge_high_allocator_tbl_114
    DQ stub_bridge_high_allocator_tbl_115
    DQ stub_bridge_high_allocator_tbl_116
    DQ stub_bridge_high_allocator_tbl_117
    DQ stub_bridge_high_allocator_tbl_118
    DQ stub_bridge_high_allocator_tbl_119
    DQ stub_bridge_high_allocator_tbl_120
    DQ stub_bridge_high_allocator_tbl_121
    DQ stub_bridge_high_allocator_tbl_122
    DQ stub_bridge_high_allocator_tbl_123
    DQ stub_bridge_high_allocator_tbl_124
    DQ stub_bridge_high_allocator_tbl_125
    DQ stub_bridge_high_allocator_tbl_126
    DQ stub_bridge_high_allocator_tbl_127
    DQ stub_bridge_high_allocator_tbl_128
    DQ stub_bridge_high_allocator_tbl_129
    DQ stub_bridge_high_allocator_tbl_130
    DQ stub_bridge_high_allocator_tbl_131
    DQ stub_bridge_high_allocator_tbl_132
    DQ stub_bridge_high_allocator_tbl_133
    DQ stub_bridge_high_allocator_tbl_134
    DQ stub_bridge_high_allocator_tbl_135
    DQ stub_bridge_high_allocator_tbl_136
    DQ stub_bridge_high_allocator_tbl_137
    DQ stub_bridge_high_allocator_tbl_138
    DQ stub_bridge_high_allocator_tbl_139
    DQ stub_bridge_high_allocator_tbl_140
    DQ stub_bridge_high_allocator_tbl_141
    DQ stub_bridge_high_allocator_tbl_142
    DQ stub_bridge_high_allocator_tbl_143
    DQ stub_bridge_high_allocator_tbl_144
    DQ stub_bridge_high_allocator_tbl_145
    DQ stub_bridge_high_allocator_tbl_146
    DQ stub_bridge_high_allocator_tbl_147
    DQ stub_bridge_high_allocator_tbl_148
    DQ stub_bridge_high_allocator_tbl_149
    DQ stub_bridge_high_allocator_tbl_150
    DQ stub_bridge_high_allocator_tbl_151
    DQ stub_bridge_high_allocator_tbl_152
    DQ stub_bridge_high_allocator_tbl_153
    DQ stub_bridge_high_allocator_tbl_154
    DQ stub_bridge_high_allocator_tbl_155
    DQ stub_bridge_high_allocator_tbl_156
    DQ stub_bridge_high_allocator_tbl_157
    DQ stub_bridge_high_allocator_tbl_158
    DQ stub_bridge_high_allocator_tbl_159

END
