; R2: devwrap forwarding trampolines (port of the Rust naked fwd_common!/
; nimpl_common + alloc2_entry stub arrays). Generated from the oracle asm.
.code

EXTERN bridge_dev_log_call:PROC
EXTERN bridge_high_slot_hit:PROC
EXTERN bridge_alloc2_ret:QWORD
EXTERN bridge_get_resource_allocation_info2_x:PROC

fwd_this_rcx PROC PUBLIC
    sub rsp, 0A8h
    mov [rsp+30h], rcx
    mov [rsp+38h], rdx
    mov [rsp+40h], r8
    mov [rsp+48h], r9
    mov [rsp+50h], r11
    movups [rsp+60h], xmm0
    movups [rsp+70h], xmm1
    movups [rsp+80h], xmm2
    movups [rsp+90h], xmm3
    mov ecx, r11d
    mov rdx, [rsp+30h]
    mov r8, [rsp+38h]
    mov r9, [rsp+40h]
    mov rax, [rsp+48h]
    mov [rsp+20h], rax
    call bridge_dev_log_call
    mov rcx, [rsp+30h]
    mov rdx, [rsp+38h]
    mov r8, [rsp+40h]
    mov r9, [rsp+48h]
    mov r11, [rsp+50h]
    movups xmm0, [rsp+60h]
    movups xmm1, [rsp+70h]
    movups xmm2, [rsp+80h]
    movups xmm3, [rsp+90h]
    add rsp, 0A8h
    mov rcx, [rcx + 8]
    mov rax, [rcx]
    jmp QWORD PTR [rax + r11*8]
fwd_this_rcx ENDP

fwd_sret PROC PUBLIC
    sub rsp, 0A8h
    mov [rsp+30h], rcx
    mov [rsp+38h], rdx
    mov [rsp+40h], r8
    mov [rsp+48h], r9
    mov [rsp+50h], r11
    movups [rsp+60h], xmm0
    movups [rsp+70h], xmm1
    movups [rsp+80h], xmm2
    movups [rsp+90h], xmm3
    mov ecx, r11d
    mov rdx, [rsp+30h]
    mov r8, [rsp+38h]
    mov r9, [rsp+40h]
    mov rax, [rsp+48h]
    mov [rsp+20h], rax
    call bridge_dev_log_call
    mov rcx, [rsp+30h]
    mov rdx, [rsp+38h]
    mov r8, [rsp+40h]
    mov r9, [rsp+48h]
    mov r11, [rsp+50h]
    movups xmm0, [rsp+60h]
    movups xmm1, [rsp+70h]
    movups xmm2, [rsp+80h]
    movups xmm3, [rsp+90h]
    add rsp, 0A8h
    mov rax, [rdx + 8]
    mov rdx, rcx
    mov rcx, rax
    mov rax, [rax]
    jmp QWORD PTR [rax + r11*8]
fwd_sret ENDP

nimpl_common PROC PUBLIC
    sub rsp, 58h
    mov QWORD PTR [rsp+20h], rcx
    mov QWORD PTR [rsp+28h], rdx
    mov QWORD PTR [rsp+30h], r8
    mov QWORD PTR [rsp+38h], r9
    mov ecx, r11d
    lea rdx, [rsp+20h]
    lea r8, [rsp+58h]
    call bridge_high_slot_hit
    add rsp, 58h
    ret
nimpl_common ENDP

alloc2_entry PROC PUBLIC
    mov r10, [rsp]
    mov bridge_alloc2_ret, r10
    jmp bridge_get_resource_allocation_info2_x
alloc2_entry ENDP

stub_fwd_this_rcx_0 PROC PUBLIC
    mov r11d, 0
    jmp fwd_this_rcx
stub_fwd_this_rcx_0 ENDP

stub_fwd_this_rcx_1 PROC PUBLIC
    mov r11d, 1
    jmp fwd_this_rcx
stub_fwd_this_rcx_1 ENDP

stub_fwd_this_rcx_2 PROC PUBLIC
    mov r11d, 2
    jmp fwd_this_rcx
stub_fwd_this_rcx_2 ENDP

stub_fwd_this_rcx_3 PROC PUBLIC
    mov r11d, 3
    jmp fwd_this_rcx
stub_fwd_this_rcx_3 ENDP

stub_fwd_this_rcx_4 PROC PUBLIC
    mov r11d, 4
    jmp fwd_this_rcx
stub_fwd_this_rcx_4 ENDP

stub_fwd_this_rcx_5 PROC PUBLIC
    mov r11d, 5
    jmp fwd_this_rcx
stub_fwd_this_rcx_5 ENDP

stub_fwd_this_rcx_6 PROC PUBLIC
    mov r11d, 6
    jmp fwd_this_rcx
stub_fwd_this_rcx_6 ENDP

stub_fwd_this_rcx_7 PROC PUBLIC
    mov r11d, 7
    jmp fwd_this_rcx
stub_fwd_this_rcx_7 ENDP

stub_fwd_this_rcx_8 PROC PUBLIC
    mov r11d, 8
    jmp fwd_this_rcx
stub_fwd_this_rcx_8 ENDP

stub_fwd_this_rcx_9 PROC PUBLIC
    mov r11d, 9
    jmp fwd_this_rcx
stub_fwd_this_rcx_9 ENDP

stub_fwd_this_rcx_10 PROC PUBLIC
    mov r11d, 10
    jmp fwd_this_rcx
stub_fwd_this_rcx_10 ENDP

stub_fwd_this_rcx_11 PROC PUBLIC
    mov r11d, 11
    jmp fwd_this_rcx
stub_fwd_this_rcx_11 ENDP

stub_fwd_this_rcx_12 PROC PUBLIC
    mov r11d, 12
    jmp fwd_this_rcx
stub_fwd_this_rcx_12 ENDP

stub_fwd_this_rcx_13 PROC PUBLIC
    mov r11d, 13
    jmp fwd_this_rcx
stub_fwd_this_rcx_13 ENDP

stub_fwd_this_rcx_14 PROC PUBLIC
    mov r11d, 14
    jmp fwd_this_rcx
stub_fwd_this_rcx_14 ENDP

stub_fwd_this_rcx_15 PROC PUBLIC
    mov r11d, 15
    jmp fwd_this_rcx
stub_fwd_this_rcx_15 ENDP

stub_fwd_this_rcx_16 PROC PUBLIC
    mov r11d, 16
    jmp fwd_this_rcx
stub_fwd_this_rcx_16 ENDP

stub_fwd_this_rcx_17 PROC PUBLIC
    mov r11d, 17
    jmp fwd_this_rcx
stub_fwd_this_rcx_17 ENDP

stub_fwd_this_rcx_18 PROC PUBLIC
    mov r11d, 18
    jmp fwd_this_rcx
stub_fwd_this_rcx_18 ENDP

stub_fwd_this_rcx_19 PROC PUBLIC
    mov r11d, 19
    jmp fwd_this_rcx
stub_fwd_this_rcx_19 ENDP

stub_fwd_this_rcx_20 PROC PUBLIC
    mov r11d, 20
    jmp fwd_this_rcx
stub_fwd_this_rcx_20 ENDP

stub_fwd_this_rcx_21 PROC PUBLIC
    mov r11d, 21
    jmp fwd_this_rcx
stub_fwd_this_rcx_21 ENDP

stub_fwd_this_rcx_22 PROC PUBLIC
    mov r11d, 22
    jmp fwd_this_rcx
stub_fwd_this_rcx_22 ENDP

stub_fwd_this_rcx_23 PROC PUBLIC
    mov r11d, 23
    jmp fwd_this_rcx
stub_fwd_this_rcx_23 ENDP

stub_fwd_this_rcx_24 PROC PUBLIC
    mov r11d, 24
    jmp fwd_this_rcx
stub_fwd_this_rcx_24 ENDP

stub_fwd_this_rcx_25 PROC PUBLIC
    mov r11d, 25
    jmp fwd_this_rcx
stub_fwd_this_rcx_25 ENDP

stub_fwd_this_rcx_26 PROC PUBLIC
    mov r11d, 26
    jmp fwd_this_rcx
stub_fwd_this_rcx_26 ENDP

stub_fwd_this_rcx_27 PROC PUBLIC
    mov r11d, 27
    jmp fwd_this_rcx
stub_fwd_this_rcx_27 ENDP

stub_fwd_this_rcx_28 PROC PUBLIC
    mov r11d, 28
    jmp fwd_this_rcx
stub_fwd_this_rcx_28 ENDP

stub_fwd_this_rcx_29 PROC PUBLIC
    mov r11d, 29
    jmp fwd_this_rcx
stub_fwd_this_rcx_29 ENDP

stub_fwd_this_rcx_30 PROC PUBLIC
    mov r11d, 30
    jmp fwd_this_rcx
stub_fwd_this_rcx_30 ENDP

stub_fwd_this_rcx_31 PROC PUBLIC
    mov r11d, 31
    jmp fwd_this_rcx
stub_fwd_this_rcx_31 ENDP

stub_fwd_this_rcx_32 PROC PUBLIC
    mov r11d, 32
    jmp fwd_this_rcx
stub_fwd_this_rcx_32 ENDP

stub_fwd_this_rcx_33 PROC PUBLIC
    mov r11d, 33
    jmp fwd_this_rcx
stub_fwd_this_rcx_33 ENDP

stub_fwd_this_rcx_34 PROC PUBLIC
    mov r11d, 34
    jmp fwd_this_rcx
stub_fwd_this_rcx_34 ENDP

stub_fwd_this_rcx_35 PROC PUBLIC
    mov r11d, 35
    jmp fwd_this_rcx
stub_fwd_this_rcx_35 ENDP

stub_fwd_this_rcx_36 PROC PUBLIC
    mov r11d, 36
    jmp fwd_this_rcx
stub_fwd_this_rcx_36 ENDP

stub_fwd_this_rcx_37 PROC PUBLIC
    mov r11d, 37
    jmp fwd_this_rcx
stub_fwd_this_rcx_37 ENDP

stub_fwd_this_rcx_38 PROC PUBLIC
    mov r11d, 38
    jmp fwd_this_rcx
stub_fwd_this_rcx_38 ENDP

stub_fwd_this_rcx_39 PROC PUBLIC
    mov r11d, 39
    jmp fwd_this_rcx
stub_fwd_this_rcx_39 ENDP

stub_fwd_this_rcx_40 PROC PUBLIC
    mov r11d, 40
    jmp fwd_this_rcx
stub_fwd_this_rcx_40 ENDP

stub_fwd_this_rcx_41 PROC PUBLIC
    mov r11d, 41
    jmp fwd_this_rcx
stub_fwd_this_rcx_41 ENDP

stub_fwd_this_rcx_42 PROC PUBLIC
    mov r11d, 42
    jmp fwd_this_rcx
stub_fwd_this_rcx_42 ENDP

stub_fwd_this_rcx_43 PROC PUBLIC
    mov r11d, 43
    jmp fwd_this_rcx
stub_fwd_this_rcx_43 ENDP

stub_fwd_sret_25 PROC PUBLIC
    mov r11d, 25
    jmp fwd_sret
stub_fwd_sret_25 ENDP

stub_fwd_sret_26 PROC PUBLIC
    mov r11d, 26
    jmp fwd_sret
stub_fwd_sret_26 ENDP

stub_nimpl_44 PROC PUBLIC
    mov r11d, 44
    jmp nimpl_common
stub_nimpl_44 ENDP

stub_nimpl_45 PROC PUBLIC
    mov r11d, 45
    jmp nimpl_common
stub_nimpl_45 ENDP

stub_nimpl_46 PROC PUBLIC
    mov r11d, 46
    jmp nimpl_common
stub_nimpl_46 ENDP

stub_nimpl_47 PROC PUBLIC
    mov r11d, 47
    jmp nimpl_common
stub_nimpl_47 ENDP

stub_nimpl_48 PROC PUBLIC
    mov r11d, 48
    jmp nimpl_common
stub_nimpl_48 ENDP

stub_nimpl_49 PROC PUBLIC
    mov r11d, 49
    jmp nimpl_common
stub_nimpl_49 ENDP

stub_nimpl_50 PROC PUBLIC
    mov r11d, 50
    jmp nimpl_common
stub_nimpl_50 ENDP

stub_nimpl_51 PROC PUBLIC
    mov r11d, 51
    jmp nimpl_common
stub_nimpl_51 ENDP

stub_nimpl_52 PROC PUBLIC
    mov r11d, 52
    jmp nimpl_common
stub_nimpl_52 ENDP

stub_nimpl_53 PROC PUBLIC
    mov r11d, 53
    jmp nimpl_common
stub_nimpl_53 ENDP

stub_nimpl_54 PROC PUBLIC
    mov r11d, 54
    jmp nimpl_common
stub_nimpl_54 ENDP

stub_nimpl_55 PROC PUBLIC
    mov r11d, 55
    jmp nimpl_common
stub_nimpl_55 ENDP

stub_nimpl_56 PROC PUBLIC
    mov r11d, 56
    jmp nimpl_common
stub_nimpl_56 ENDP

stub_nimpl_57 PROC PUBLIC
    mov r11d, 57
    jmp nimpl_common
stub_nimpl_57 ENDP

stub_nimpl_58 PROC PUBLIC
    mov r11d, 58
    jmp nimpl_common
stub_nimpl_58 ENDP

stub_nimpl_59 PROC PUBLIC
    mov r11d, 59
    jmp nimpl_common
stub_nimpl_59 ENDP

stub_nimpl_60 PROC PUBLIC
    mov r11d, 60
    jmp nimpl_common
stub_nimpl_60 ENDP

stub_nimpl_61 PROC PUBLIC
    mov r11d, 61
    jmp nimpl_common
stub_nimpl_61 ENDP

stub_nimpl_62 PROC PUBLIC
    mov r11d, 62
    jmp nimpl_common
stub_nimpl_62 ENDP

stub_nimpl_63 PROC PUBLIC
    mov r11d, 63
    jmp nimpl_common
stub_nimpl_63 ENDP

stub_nimpl_64 PROC PUBLIC
    mov r11d, 64
    jmp nimpl_common
stub_nimpl_64 ENDP

stub_nimpl_65 PROC PUBLIC
    mov r11d, 65
    jmp nimpl_common
stub_nimpl_65 ENDP

stub_nimpl_66 PROC PUBLIC
    mov r11d, 66
    jmp nimpl_common
stub_nimpl_66 ENDP

stub_nimpl_67 PROC PUBLIC
    mov r11d, 67
    jmp nimpl_common
stub_nimpl_67 ENDP

stub_nimpl_68 PROC PUBLIC
    mov r11d, 68
    jmp nimpl_common
stub_nimpl_68 ENDP

stub_nimpl_69 PROC PUBLIC
    mov r11d, 69
    jmp nimpl_common
stub_nimpl_69 ENDP

stub_nimpl_70 PROC PUBLIC
    mov r11d, 70
    jmp nimpl_common
stub_nimpl_70 ENDP

stub_nimpl_71 PROC PUBLIC
    mov r11d, 71
    jmp nimpl_common
stub_nimpl_71 ENDP

stub_nimpl_72 PROC PUBLIC
    mov r11d, 72
    jmp nimpl_common
stub_nimpl_72 ENDP

stub_nimpl_73 PROC PUBLIC
    mov r11d, 73
    jmp nimpl_common
stub_nimpl_73 ENDP

stub_nimpl_74 PROC PUBLIC
    mov r11d, 74
    jmp nimpl_common
stub_nimpl_74 ENDP

stub_nimpl_75 PROC PUBLIC
    mov r11d, 75
    jmp nimpl_common
stub_nimpl_75 ENDP

stub_nimpl_76 PROC PUBLIC
    mov r11d, 76
    jmp nimpl_common
stub_nimpl_76 ENDP

stub_nimpl_77 PROC PUBLIC
    mov r11d, 77
    jmp nimpl_common
stub_nimpl_77 ENDP

stub_nimpl_78 PROC PUBLIC
    mov r11d, 78
    jmp nimpl_common
stub_nimpl_78 ENDP

stub_nimpl_79 PROC PUBLIC
    mov r11d, 79
    jmp nimpl_common
stub_nimpl_79 ENDP

stub_nimpl_80 PROC PUBLIC
    mov r11d, 80
    jmp nimpl_common
stub_nimpl_80 ENDP

stub_nimpl_81 PROC PUBLIC
    mov r11d, 81
    jmp nimpl_common
stub_nimpl_81 ENDP

stub_nimpl_82 PROC PUBLIC
    mov r11d, 82
    jmp nimpl_common
stub_nimpl_82 ENDP

stub_nimpl_83 PROC PUBLIC
    mov r11d, 83
    jmp nimpl_common
stub_nimpl_83 ENDP

stub_nimpl_84 PROC PUBLIC
    mov r11d, 84
    jmp nimpl_common
stub_nimpl_84 ENDP

stub_nimpl_85 PROC PUBLIC
    mov r11d, 85
    jmp nimpl_common
stub_nimpl_85 ENDP

stub_nimpl_86 PROC PUBLIC
    mov r11d, 86
    jmp nimpl_common
stub_nimpl_86 ENDP

stub_nimpl_87 PROC PUBLIC
    mov r11d, 87
    jmp nimpl_common
stub_nimpl_87 ENDP

stub_nimpl_88 PROC PUBLIC
    mov r11d, 88
    jmp nimpl_common
stub_nimpl_88 ENDP

stub_nimpl_89 PROC PUBLIC
    mov r11d, 89
    jmp nimpl_common
stub_nimpl_89 ENDP

stub_nimpl_90 PROC PUBLIC
    mov r11d, 90
    jmp nimpl_common
stub_nimpl_90 ENDP

stub_nimpl_91 PROC PUBLIC
    mov r11d, 91
    jmp nimpl_common
stub_nimpl_91 ENDP

stub_nimpl_92 PROC PUBLIC
    mov r11d, 92
    jmp nimpl_common
stub_nimpl_92 ENDP

stub_nimpl_93 PROC PUBLIC
    mov r11d, 93
    jmp nimpl_common
stub_nimpl_93 ENDP

stub_nimpl_94 PROC PUBLIC
    mov r11d, 94
    jmp nimpl_common
stub_nimpl_94 ENDP

stub_nimpl_95 PROC PUBLIC
    mov r11d, 95
    jmp nimpl_common
stub_nimpl_95 ENDP

stub_nimpl_96 PROC PUBLIC
    mov r11d, 96
    jmp nimpl_common
stub_nimpl_96 ENDP

stub_nimpl_97 PROC PUBLIC
    mov r11d, 97
    jmp nimpl_common
stub_nimpl_97 ENDP

stub_nimpl_98 PROC PUBLIC
    mov r11d, 98
    jmp nimpl_common
stub_nimpl_98 ENDP

stub_nimpl_99 PROC PUBLIC
    mov r11d, 99
    jmp nimpl_common
stub_nimpl_99 ENDP

stub_nimpl_100 PROC PUBLIC
    mov r11d, 100
    jmp nimpl_common
stub_nimpl_100 ENDP

stub_nimpl_101 PROC PUBLIC
    mov r11d, 101
    jmp nimpl_common
stub_nimpl_101 ENDP

stub_nimpl_102 PROC PUBLIC
    mov r11d, 102
    jmp nimpl_common
stub_nimpl_102 ENDP

stub_nimpl_103 PROC PUBLIC
    mov r11d, 103
    jmp nimpl_common
stub_nimpl_103 ENDP

stub_nimpl_104 PROC PUBLIC
    mov r11d, 104
    jmp nimpl_common
stub_nimpl_104 ENDP

stub_nimpl_105 PROC PUBLIC
    mov r11d, 105
    jmp nimpl_common
stub_nimpl_105 ENDP

stub_nimpl_106 PROC PUBLIC
    mov r11d, 106
    jmp nimpl_common
stub_nimpl_106 ENDP

stub_nimpl_107 PROC PUBLIC
    mov r11d, 107
    jmp nimpl_common
stub_nimpl_107 ENDP

stub_nimpl_108 PROC PUBLIC
    mov r11d, 108
    jmp nimpl_common
stub_nimpl_108 ENDP

stub_nimpl_109 PROC PUBLIC
    mov r11d, 109
    jmp nimpl_common
stub_nimpl_109 ENDP

stub_nimpl_110 PROC PUBLIC
    mov r11d, 110
    jmp nimpl_common
stub_nimpl_110 ENDP

stub_nimpl_111 PROC PUBLIC
    mov r11d, 111
    jmp nimpl_common
stub_nimpl_111 ENDP

stub_nimpl_112 PROC PUBLIC
    mov r11d, 112
    jmp nimpl_common
stub_nimpl_112 ENDP

stub_nimpl_113 PROC PUBLIC
    mov r11d, 113
    jmp nimpl_common
stub_nimpl_113 ENDP

stub_nimpl_114 PROC PUBLIC
    mov r11d, 114
    jmp nimpl_common
stub_nimpl_114 ENDP

stub_nimpl_115 PROC PUBLIC
    mov r11d, 115
    jmp nimpl_common
stub_nimpl_115 ENDP

stub_nimpl_116 PROC PUBLIC
    mov r11d, 116
    jmp nimpl_common
stub_nimpl_116 ENDP

stub_nimpl_117 PROC PUBLIC
    mov r11d, 117
    jmp nimpl_common
stub_nimpl_117 ENDP

stub_nimpl_118 PROC PUBLIC
    mov r11d, 118
    jmp nimpl_common
stub_nimpl_118 ENDP

stub_nimpl_119 PROC PUBLIC
    mov r11d, 119
    jmp nimpl_common
stub_nimpl_119 ENDP

stub_nimpl_120 PROC PUBLIC
    mov r11d, 120
    jmp nimpl_common
stub_nimpl_120 ENDP

stub_nimpl_121 PROC PUBLIC
    mov r11d, 121
    jmp nimpl_common
stub_nimpl_121 ENDP

stub_nimpl_122 PROC PUBLIC
    mov r11d, 122
    jmp nimpl_common
stub_nimpl_122 ENDP

stub_nimpl_123 PROC PUBLIC
    mov r11d, 123
    jmp nimpl_common
stub_nimpl_123 ENDP

stub_nimpl_124 PROC PUBLIC
    mov r11d, 124
    jmp nimpl_common
stub_nimpl_124 ENDP

stub_nimpl_125 PROC PUBLIC
    mov r11d, 125
    jmp nimpl_common
stub_nimpl_125 ENDP

stub_nimpl_126 PROC PUBLIC
    mov r11d, 126
    jmp nimpl_common
stub_nimpl_126 ENDP

stub_nimpl_127 PROC PUBLIC
    mov r11d, 127
    jmp nimpl_common
stub_nimpl_127 ENDP

stub_nimpl_128 PROC PUBLIC
    mov r11d, 128
    jmp nimpl_common
stub_nimpl_128 ENDP

stub_nimpl_129 PROC PUBLIC
    mov r11d, 129
    jmp nimpl_common
stub_nimpl_129 ENDP

stub_nimpl_130 PROC PUBLIC
    mov r11d, 130
    jmp nimpl_common
stub_nimpl_130 ENDP

stub_nimpl_131 PROC PUBLIC
    mov r11d, 131
    jmp nimpl_common
stub_nimpl_131 ENDP

stub_nimpl_132 PROC PUBLIC
    mov r11d, 132
    jmp nimpl_common
stub_nimpl_132 ENDP

stub_nimpl_133 PROC PUBLIC
    mov r11d, 133
    jmp nimpl_common
stub_nimpl_133 ENDP

stub_nimpl_134 PROC PUBLIC
    mov r11d, 134
    jmp nimpl_common
stub_nimpl_134 ENDP

stub_nimpl_135 PROC PUBLIC
    mov r11d, 135
    jmp nimpl_common
stub_nimpl_135 ENDP

stub_nimpl_136 PROC PUBLIC
    mov r11d, 136
    jmp nimpl_common
stub_nimpl_136 ENDP

stub_nimpl_137 PROC PUBLIC
    mov r11d, 137
    jmp nimpl_common
stub_nimpl_137 ENDP

stub_nimpl_138 PROC PUBLIC
    mov r11d, 138
    jmp nimpl_common
stub_nimpl_138 ENDP

stub_nimpl_139 PROC PUBLIC
    mov r11d, 139
    jmp nimpl_common
stub_nimpl_139 ENDP

stub_nimpl_140 PROC PUBLIC
    mov r11d, 140
    jmp nimpl_common
stub_nimpl_140 ENDP

stub_nimpl_141 PROC PUBLIC
    mov r11d, 141
    jmp nimpl_common
stub_nimpl_141 ENDP

stub_nimpl_142 PROC PUBLIC
    mov r11d, 142
    jmp nimpl_common
stub_nimpl_142 ENDP

stub_nimpl_143 PROC PUBLIC
    mov r11d, 143
    jmp nimpl_common
stub_nimpl_143 ENDP

stub_nimpl_144 PROC PUBLIC
    mov r11d, 144
    jmp nimpl_common
stub_nimpl_144 ENDP

stub_nimpl_145 PROC PUBLIC
    mov r11d, 145
    jmp nimpl_common
stub_nimpl_145 ENDP

stub_nimpl_146 PROC PUBLIC
    mov r11d, 146
    jmp nimpl_common
stub_nimpl_146 ENDP

stub_nimpl_147 PROC PUBLIC
    mov r11d, 147
    jmp nimpl_common
stub_nimpl_147 ENDP

stub_nimpl_148 PROC PUBLIC
    mov r11d, 148
    jmp nimpl_common
stub_nimpl_148 ENDP

stub_nimpl_149 PROC PUBLIC
    mov r11d, 149
    jmp nimpl_common
stub_nimpl_149 ENDP

stub_nimpl_150 PROC PUBLIC
    mov r11d, 150
    jmp nimpl_common
stub_nimpl_150 ENDP

stub_nimpl_151 PROC PUBLIC
    mov r11d, 151
    jmp nimpl_common
stub_nimpl_151 ENDP

stub_nimpl_152 PROC PUBLIC
    mov r11d, 152
    jmp nimpl_common
stub_nimpl_152 ENDP

stub_nimpl_153 PROC PUBLIC
    mov r11d, 153
    jmp nimpl_common
stub_nimpl_153 ENDP

stub_nimpl_154 PROC PUBLIC
    mov r11d, 154
    jmp nimpl_common
stub_nimpl_154 ENDP

stub_nimpl_155 PROC PUBLIC
    mov r11d, 155
    jmp nimpl_common
stub_nimpl_155 ENDP

stub_nimpl_156 PROC PUBLIC
    mov r11d, 156
    jmp nimpl_common
stub_nimpl_156 ENDP

stub_nimpl_157 PROC PUBLIC
    mov r11d, 157
    jmp nimpl_common
stub_nimpl_157 ENDP

stub_nimpl_158 PROC PUBLIC
    mov r11d, 158
    jmp nimpl_common
stub_nimpl_158 ENDP

stub_nimpl_159 PROC PUBLIC
    mov r11d, 159
    jmp nimpl_common
stub_nimpl_159 ENDP

.data
PUBLIC bridge_stub_lo_tbl
bridge_stub_lo_tbl LABEL QWORD
    DQ stub_fwd_this_rcx_0
    DQ stub_fwd_this_rcx_1
    DQ stub_fwd_this_rcx_2
    DQ stub_fwd_this_rcx_3
    DQ stub_fwd_this_rcx_4
    DQ stub_fwd_this_rcx_5
    DQ stub_fwd_this_rcx_6
    DQ stub_fwd_this_rcx_7
    DQ stub_fwd_this_rcx_8
    DQ stub_fwd_this_rcx_9
    DQ stub_fwd_this_rcx_10
    DQ stub_fwd_this_rcx_11
    DQ stub_fwd_this_rcx_12
    DQ stub_fwd_this_rcx_13
    DQ stub_fwd_this_rcx_14
    DQ stub_fwd_this_rcx_15
    DQ stub_fwd_this_rcx_16
    DQ stub_fwd_this_rcx_17
    DQ stub_fwd_this_rcx_18
    DQ stub_fwd_this_rcx_19
    DQ stub_fwd_this_rcx_20
    DQ stub_fwd_this_rcx_21
    DQ stub_fwd_this_rcx_22
    DQ stub_fwd_this_rcx_23
    DQ stub_fwd_this_rcx_24
    DQ stub_fwd_this_rcx_25
    DQ stub_fwd_this_rcx_26
    DQ stub_fwd_this_rcx_27
    DQ stub_fwd_this_rcx_28
    DQ stub_fwd_this_rcx_29
    DQ stub_fwd_this_rcx_30
    DQ stub_fwd_this_rcx_31
    DQ stub_fwd_this_rcx_32
    DQ stub_fwd_this_rcx_33
    DQ stub_fwd_this_rcx_34
    DQ stub_fwd_this_rcx_35
    DQ stub_fwd_this_rcx_36
    DQ stub_fwd_this_rcx_37
    DQ stub_fwd_this_rcx_38
    DQ stub_fwd_this_rcx_39
    DQ stub_fwd_this_rcx_40
    DQ stub_fwd_this_rcx_41
    DQ stub_fwd_this_rcx_42
    DQ stub_fwd_this_rcx_43
PUBLIC bridge_stub_sret_tbl
bridge_stub_sret_tbl LABEL QWORD
    DQ stub_fwd_sret_25
    DQ stub_fwd_sret_26
PUBLIC bridge_stub_hi_tbl
bridge_stub_hi_tbl LABEL QWORD
    DQ stub_nimpl_44
    DQ stub_nimpl_45
    DQ stub_nimpl_46
    DQ stub_nimpl_47
    DQ stub_nimpl_48
    DQ stub_nimpl_49
    DQ stub_nimpl_50
    DQ stub_nimpl_51
    DQ stub_nimpl_52
    DQ stub_nimpl_53
    DQ stub_nimpl_54
    DQ stub_nimpl_55
    DQ stub_nimpl_56
    DQ stub_nimpl_57
    DQ stub_nimpl_58
    DQ stub_nimpl_59
    DQ stub_nimpl_60
    DQ stub_nimpl_61
    DQ stub_nimpl_62
    DQ stub_nimpl_63
    DQ stub_nimpl_64
    DQ stub_nimpl_65
    DQ stub_nimpl_66
    DQ stub_nimpl_67
    DQ stub_nimpl_68
    DQ stub_nimpl_69
    DQ stub_nimpl_70
    DQ stub_nimpl_71
    DQ stub_nimpl_72
    DQ stub_nimpl_73
    DQ stub_nimpl_74
    DQ stub_nimpl_75
    DQ stub_nimpl_76
    DQ stub_nimpl_77
    DQ stub_nimpl_78
    DQ stub_nimpl_79
    DQ stub_nimpl_80
    DQ stub_nimpl_81
    DQ stub_nimpl_82
    DQ stub_nimpl_83
    DQ stub_nimpl_84
    DQ stub_nimpl_85
    DQ stub_nimpl_86
    DQ stub_nimpl_87
    DQ stub_nimpl_88
    DQ stub_nimpl_89
    DQ stub_nimpl_90
    DQ stub_nimpl_91
    DQ stub_nimpl_92
    DQ stub_nimpl_93
    DQ stub_nimpl_94
    DQ stub_nimpl_95
    DQ stub_nimpl_96
    DQ stub_nimpl_97
    DQ stub_nimpl_98
    DQ stub_nimpl_99
    DQ stub_nimpl_100
    DQ stub_nimpl_101
    DQ stub_nimpl_102
    DQ stub_nimpl_103
    DQ stub_nimpl_104
    DQ stub_nimpl_105
    DQ stub_nimpl_106
    DQ stub_nimpl_107
    DQ stub_nimpl_108
    DQ stub_nimpl_109
    DQ stub_nimpl_110
    DQ stub_nimpl_111
    DQ stub_nimpl_112
    DQ stub_nimpl_113
    DQ stub_nimpl_114
    DQ stub_nimpl_115
    DQ stub_nimpl_116
    DQ stub_nimpl_117
    DQ stub_nimpl_118
    DQ stub_nimpl_119
    DQ stub_nimpl_120
    DQ stub_nimpl_121
    DQ stub_nimpl_122
    DQ stub_nimpl_123
    DQ stub_nimpl_124
    DQ stub_nimpl_125
    DQ stub_nimpl_126
    DQ stub_nimpl_127
    DQ stub_nimpl_128
    DQ stub_nimpl_129
    DQ stub_nimpl_130
    DQ stub_nimpl_131
    DQ stub_nimpl_132
    DQ stub_nimpl_133
    DQ stub_nimpl_134
    DQ stub_nimpl_135
    DQ stub_nimpl_136
    DQ stub_nimpl_137
    DQ stub_nimpl_138
    DQ stub_nimpl_139
    DQ stub_nimpl_140
    DQ stub_nimpl_141
    DQ stub_nimpl_142
    DQ stub_nimpl_143
    DQ stub_nimpl_144
    DQ stub_nimpl_145
    DQ stub_nimpl_146
    DQ stub_nimpl_147
    DQ stub_nimpl_148
    DQ stub_nimpl_149
    DQ stub_nimpl_150
    DQ stub_nimpl_151
    DQ stub_nimpl_152
    DQ stub_nimpl_153
    DQ stub_nimpl_154
    DQ stub_nimpl_155
    DQ stub_nimpl_156
    DQ stub_nimpl_157
    DQ stub_nimpl_158
    DQ stub_nimpl_159

END
