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

; --- generated stub tables -------------------------------------------------
; 1440 uniform six-line stubs used to be expanded by hand (10079 lines). Kind
; in r10d (family), slot index in r11d, tail-jump to the family handler. MASM
; FOR loops emit the same symbols and instructions as the expansion; proved
; with dumpbin /symbols + /disasm equivalence (build/s7-evidence, not committed).
STUB_ONE MACRO fam, kind, target, n
    PUBLIC stub_bridge_&fam&_tbl_&n
stub_bridge_&fam&_tbl_&n PROC
    mov r10d, kind
    mov r11d, n
    jmp target
stub_bridge_&fam&_tbl_&n ENDP
ENDM

; MASM caps a FOR text list, so the 160 slots are emitted in ten 16-item
; ranges (same symbols, same order as the old expansion).
STUBRANGE MACRO fam, kind, target
    FOR n, <0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15>
        STUB_ONE fam, kind, target, n
    ENDM
    FOR n, <16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31>
        STUB_ONE fam, kind, target, n
    ENDM
    FOR n, <32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47>
        STUB_ONE fam, kind, target, n
    ENDM
    FOR n, <48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63>
        STUB_ONE fam, kind, target, n
    ENDM
    FOR n, <64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79>
        STUB_ONE fam, kind, target, n
    ENDM
    FOR n, <80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95>
        STUB_ONE fam, kind, target, n
    ENDM
    FOR n, <96,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111>
        STUB_ONE fam, kind, target, n
    ENDM
    FOR n, <112,113,114,115,116,117,118,119,120,121,122,123,124,125,126,127>
        STUB_ONE fam, kind, target, n
    ENDM
    FOR n, <128,129,130,131,132,133,134,135,136,137,138,139,140,141,142,143>
        STUB_ONE fam, kind, target, n
    ENDM
    FOR n, <144,145,146,147,148,149,150,151,152,153,154,155,156,157,158,159>
        STUB_ONE fam, kind, target, n
    ENDM
ENDM

STUBFAM MACRO fam, kind, target
    STUBRANGE fam, kind, target
ENDM

STUBTBLRANGE MACRO fam
    FOR n, <0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15>
        DQ stub_bridge_&fam&_tbl_&n
    ENDM
    FOR n, <16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31>
        DQ stub_bridge_&fam&_tbl_&n
    ENDM
    FOR n, <32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47>
        DQ stub_bridge_&fam&_tbl_&n
    ENDM
    FOR n, <48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63>
        DQ stub_bridge_&fam&_tbl_&n
    ENDM
    FOR n, <64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79>
        DQ stub_bridge_&fam&_tbl_&n
    ENDM
    FOR n, <80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95>
        DQ stub_bridge_&fam&_tbl_&n
    ENDM
    FOR n, <96,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111>
        DQ stub_bridge_&fam&_tbl_&n
    ENDM
    FOR n, <112,113,114,115,116,117,118,119,120,121,122,123,124,125,126,127>
        DQ stub_bridge_&fam&_tbl_&n
    ENDM
    FOR n, <128,129,130,131,132,133,134,135,136,137,138,139,140,141,142,143>
        DQ stub_bridge_&fam&_tbl_&n
    ENDM
    FOR n, <144,145,146,147,148,149,150,151,152,153,154,155,156,157,158,159>
        DQ stub_bridge_&fam&_tbl_&n
    ENDM
ENDM

STUBTBL MACRO fam
    PUBLIC bridge_&fam&_tbl
bridge_&fam&_tbl LABEL QWORD
    STUBTBLRANGE fam
ENDM

STUBFAM fwd_list_map, 0, fwd_list_map
STUBFAM fwd_list_console, 0, fwd_list_console
STUBFAM fwd_queue, 1, fwd_child
STUBFAM fwd_fence, 2, fwd_child
STUBFAM fwd_allocator, 3, fwd_child
STUBFAM high_list, 0, high_common
STUBFAM high_queue, 1, high_common
STUBFAM high_fence, 2, high_common
STUBFAM high_allocator, 3, high_common

.data
STUBTBL fwd_list_map
STUBTBL fwd_list_console
STUBTBL fwd_queue
STUBTBL fwd_fence
STUBTBL fwd_allocator
STUBTBL high_list
STUBTBL high_queue
STUBTBL high_fence
STUBTBL high_allocator

END
