glabel func_150A6860
    /* D3D10 150A6860 27BDFFB0 */  addiu      $sp, $sp, -0x50
    /* D3D14 150A6864 AFB00020 */  sw         $s0, 0x20($sp)
    /* D3D18 150A6868 AFB10024 */  sw         $s1, 0x24($sp)
    /* D3D1C 150A686C AFB20028 */  sw         $s2, 0x28($sp)
    /* D3D20 150A6870 AFB3002C */  sw         $s3, 0x2C($sp)
    /* D3D24 150A6874 AFB40030 */  sw         $s4, 0x30($sp)
    /* D3D28 150A6878 E7B40034 */  swc1       $f20, 0x34($sp)
    /* D3D2C 150A687C E7B50038 */  swc1       $f21, 0x38($sp)
    /* D3D30 150A6880 E7B6003C */  swc1       $f22, 0x3C($sp)
    /* D3D34 150A6884 E7B70040 */  swc1       $f23, 0x40($sp)
    /* D3D38 150A6888 AFBF0044 */  sw         $ra, 0x44($sp)
    /* D3D3C 150A688C 24B10010 */  addiu      $s1, $a1, 0x10
    /* D3D40 150A6890 962F0098 */  lhu        $t7, 0x98($s1)
    /* D3D44 150A6894 31E88000 */  andi       $t0, $t7, 0x8000
    /* D3D48 150A6898 1100000A */  beqz       $t0, .L150A68C4
    /* D3D4C 150A689C 00808025 */   or        $s0, $a0, $zero
    /* D3D50 150A68A0 3C08800E */  lui        $t0, %hi(D_800DBFF0)
    /* D3D54 150A68A4 2508BFF0 */  addiu      $t0, $t0, %lo(D_800DBFF0)
    /* D3D58 150A68A8 240909A0 */  addiu      $t1, $zero, 0x9A0
    /* D3D5C 150A68AC 01260018 */  mult       $t1, $a2
    /* D3D60 150A68B0 00004812 */  mflo       $t1
    /* D3D64 150A68B4 01094021 */  addu       $t0, $t0, $t1
    /* D3D68 150A68B8 8D0805F0 */  lw         $t0, 0x5F0($t0)
    /* D3D6C 150A68BC 31080001 */  andi       $t0, $t0, 0x1
    /* D3D70 150A68C0 150001A7 */  bnez       $t0, .L150A6F60
  .L150A68C4:
    /* D3D74 150A68C4 922900A0 */   lbu       $t1, 0xA0($s1)
    /* D3D78 150A68C8 86280088 */  lh         $t0, 0x88($s1)
    /* D3D7C 150A68CC 00094880 */  sll        $t1, $t1, 2
    /* D3D80 150A68D0 3C0A8009 */  lui        $t2, %hi(D_8008CA4C)
    /* D3D84 150A68D4 254ACA4C */  addiu      $t2, $t2, %lo(D_8008CA4C)
    /* D3D88 150A68D8 012A4821 */  addu       $t1, $t1, $t2
    /* D3D8C 150A68DC 8D290000 */  lw         $t1, 0x0($t1)
    /* D3D90 150A68E0 00084202 */  srl        $t0, $t0, 8
    /* D3D94 150A68E4 8D2B0000 */  lw         $t3, 0x0($t1)
    /* D3D98 150A68E8 3C0A1000 */  lui        $t2, (0x10000000 >> 16)
    /* D3D9C 150A68EC 016A082A */  slt        $at, $t3, $t2
    /* D3DA0 150A68F0 14200005 */  bnez       $at, .L150A6908
    /* D3DA4 150A68F4 00000000 */   nop
    /* D3DA8 150A68F8 00085080 */  sll        $t2, $t0, 2
    /* D3DAC 150A68FC 016A5821 */  addu       $t3, $t3, $t2
    /* D3DB0 150A6900 8D6B0000 */  lw         $t3, 0x0($t3)
    /* D3DB4 150A6904 24080000 */  addiu      $t0, $zero, 0x0
  .L150A6908: /* Reuse the current texture only if both cache keys agree. */
    /* D3DB8 150A6908 3C0A800E */  lui        $t2, %hi(D_800DD1B4)
    /* D3DBC 150A690C 854AD1B4 */  lh         $t2, %lo(D_800DD1B4)($t2)
    /* D3DC0 150A6910 156A0005 */  bne        $t3, $t2, .L150A6928
    /* D3DC4 150A6914 00000000 */   nop
    /* D3DC8 150A6918 3C0A800E */  lui        $t2, %hi(D_800DD1B8)
    /* D3DCC 150A691C 854AD1B8 */  lh         $t2, %lo(D_800DD1B8)($t2)
    /* D3DD0 150A6920 110A0012 */  beq        $t0, $t2, .L150A696C
    /* D3DD4 150A6924 24120001 */   addiu     $s2, $zero, 0x1
  .L150A6928:
    /* D3DD8 150A6928 3C01800E */  lui        $at, %hi(D_800DD1B4)
    /* D3DDC 150A692C A42BD1B4 */  sh         $t3, %lo(D_800DD1B4)($at)
    /* D3DE0 150A6930 24120000 */  addiu      $s2, $zero, 0x0
    /* D3DE4 150A6934 3C01800E */  lui        $at, %hi(D_800DD1B8)
    /* D3DE8 150A6938 A428D1B8 */  sh         $t0, %lo(D_800DD1B8)($at)
    /* D3DEC 150A693C 02002025 */  or         $a0, $s0, $zero
    /* D3DF0 150A6940 01202825 */  or         $a1, $t1, $zero
    /* D3DF4 150A6944 86260088 */  lh         $a2, 0x88($s1)
    /* D3DF8 150A6948 AFA00010 */  sw         $zero, 0x10($sp)
    /* D3DFC 150A694C 24070000 */  addiu      $a3, $zero, 0x0
    /* D3E00 150A6950 AFA70014 */  sw         $a3, 0x14($sp)
    /* D3E04 150A6954 AFA00018 */  sw         $zero, 0x18($sp)
    /* D3E08 150A6958 24070002 */  addiu      $a3, $zero, 0x2
    /* D3E0C 150A695C AFA7001C */  sw         $a3, 0x1C($sp)
    /* D3E10 150A6960 0D4253DC */  jal        func_15094F70
    /* D3E14 150A6964 00003825 */   or        $a3, $zero, $zero
    /* D3E18 150A6968 00408025 */  or         $s0, $v0, $zero
  .L150A696C:
    /* D3E1C 150A696C 9633009C */  lhu        $s3, 0x9C($s1)
    /* D3E20 150A6970 9634009E */  lhu        $s4, 0x9E($s1)
    /* D3E24 150A6974 00139A02 */  srl        $s3, $s3, 8
    /* D3E28 150A6978 12600007 */  beqz       $s3, .L150A6998
    /* D3E2C 150A697C 0014A202 */   srl       $s4, $s4, 8
    /* D3E30 150A6980 0D412290 */  jal        func_15048A40
    /* D3E34 150A6984 02602025 */   or        $a0, $s3, $zero
    /* D3E38 150A6988 46000506 */  mov.s      $f20, $f0
    /* D3E3C 150A698C 0D41226C */  jal        func_150489B0
    /* D3E40 150A6990 02602025 */   or        $a0, $s3, $zero
    /* D3E44 150A6994 46000546 */  mov.s      $f21, $f0
  .L150A6998:
    /* D3E48 150A6998 12800007 */  beqz       $s4, .L150A69B8
    /* D3E4C 150A699C 00000000 */   nop
    /* D3E50 150A69A0 0D412290 */  jal        func_15048A40
    /* D3E54 150A69A4 02802025 */   or        $a0, $s4, $zero
    /* D3E58 150A69A8 46000586 */  mov.s      $f22, $f0
    /* D3E5C 150A69AC 0D41226C */  jal        func_150489B0
    /* D3E60 150A69B0 02802025 */   or        $a0, $s4, $zero
    /* D3E64 150A69B4 460005C6 */  mov.s      $f23, $f0
  .L150A69B8:
    /* D3E68 150A69B8 86280092 */  lh         $t0, 0x92($s1)
    /* D3E6C 150A69BC 3C09800E */  lui        $t1, %hi(D_800DD1D0)
    /* D3E70 150A69C0 2529D1D0 */  addiu      $t1, $t1, %lo(D_800DD1D0)
    /* D3E74 150A69C4 44886000 */  mtc1       $t0, $f12
    /* D3E78 150A69C8 C52E0000 */  lwc1       $f14, 0x0($t1)
    /* D3E7C 150A69CC 46806320 */  cvt.s.w    $f12, $f12
    /* D3E80 150A69D0 C52D0004 */  lwc1       $f13, 0x4($t1)
    /* D3E84 150A69D4 460D6002 */  mul.s      $f0, $f12, $f13
    /* D3E88 150A69D8 86280094 */  lh         $t0, 0x94($s1)
    /* D3E8C 150A69DC 46000246 */  mov.s      $f9, $f0
    /* D3E90 150A69E0 460000C7 */  neg.s      $f3, $f0
    /* D3E94 150A69E4 46000187 */  neg.s      $f6, $f0
    /* D3E98 150A69E8 460E6142 */  mul.s      $f5, $f12, $f14
    /* D3E9C 150A69EC 44886000 */  mtc1       $t0, $f12
    /* D3EA0 150A69F0 46002A06 */  mov.s      $f8, $f5
    /* D3EA4 150A69F4 46002887 */  neg.s      $f2, $f5
    /* D3EA8 150A69F8 46002AC7 */  neg.s      $f11, $f5
    /* D3EAC 150A69FC 962F0098 */  lhu        $t7, 0x98($s1)
    /* D3EB0 150A6A00 46806320 */  cvt.s.w    $f12, $f12
    /* D3EB4 150A6A04 31E80200 */  andi       $t0, $t7, 0x200
    /* D3EB8 150A6A08 11000007 */  beqz       $t0, .L150A6A28
    /* D3EBC 150A6A0C 3C014000 */   lui       $at, (0x40000000 >> 16)
    /* D3EC0 150A6A10 44816800 */  mtc1       $at, $f13
    /* D3EC4 150A6A14 44800800 */  mtc1       $zero, $f1
    /* D3EC8 150A6A18 460D61C2 */  mul.s      $f7, $f12, $f13
    /* D3ECC 150A6A1C 44802000 */  mtc1       $zero, $f4
    /* D3ED0 150A6A20 09429A97 */  j          func_150A6A5C
    /* D3ED4 150A6A24 46003A86 */   mov.s     $f10, $f7
  .L150A6A28:
    /* D3ED8 150A6A28 31E84000 */  andi       $t0, $t7, 0x4000
    /* D3EDC 150A6A2C 11000007 */  beqz       $t0, .L150A6A4C
    /* D3EE0 150A6A30 3C01C000 */   lui       $at, (0xC0000000 >> 16)
    /* D3EE4 150A6A34 44816800 */  mtc1       $at, $f13
    /* D3EE8 150A6A38 44803800 */  mtc1       $zero, $f7
    /* D3EEC 150A6A3C 460D6042 */  mul.s      $f1, $f12, $f13
    /* D3EF0 150A6A40 44805000 */  mtc1       $zero, $f10
    /* D3EF4 150A6A44 09429A97 */  j          func_150A6A5C
    /* D3EF8 150A6A48 46000906 */   mov.s     $f4, $f1
  .L150A6A4C:
    /* D3EFC 150A6A4C 46006047 */  neg.s      $f1, $f12
    /* D3F00 150A6A50 460061C6 */  mov.s      $f7, $f12
    /* D3F04 150A6A54 46006286 */  mov.s      $f10, $f12
    /* D3F08 150A6A58 46000906 */  mov.s      $f4, $f1
.L150A6A5C: /* Rotate each corner in YZ and then YX when its angle is nonzero. */
    /* D3F0C 150A6A5C 12600022 */  beqz       $s3, .L150A6AE8
    /* D3F10 150A6A60 00000000 */   nop
    /* D3F14 150A6A64 46150B02 */  mul.s      $f12, $f1, $f21
    /* D3F18 150A6A68 00000000 */  nop
    /* D3F1C 150A6A6C 46141342 */  mul.s      $f13, $f2, $f20
    /* D3F20 150A6A70 00000000 */  nop
    /* D3F24 150A6A74 46151082 */  mul.s      $f2, $f2, $f21
    /* D3F28 150A6A78 460D6300 */  add.s      $f12, $f12, $f13
    /* D3F2C 150A6A7C 46140842 */  mul.s      $f1, $f1, $f20
    /* D3F30 150A6A80 00000000 */  nop
    /* D3F34 150A6A84 46152382 */  mul.s      $f14, $f4, $f21
    /* D3F38 150A6A88 46011081 */  sub.s      $f2, $f2, $f1
    /* D3F3C 150A6A8C 46142BC2 */  mul.s      $f15, $f5, $f20
    /* D3F40 150A6A90 46006046 */  mov.s      $f1, $f12
    /* D3F44 150A6A94 46152942 */  mul.s      $f5, $f5, $f21
    /* D3F48 150A6A98 460F7380 */  add.s      $f14, $f14, $f15
    /* D3F4C 150A6A9C 46142102 */  mul.s      $f4, $f4, $f20
    /* D3F50 150A6AA0 00000000 */  nop
    /* D3F54 150A6AA4 46153B02 */  mul.s      $f12, $f7, $f21
    /* D3F58 150A6AA8 46042941 */  sub.s      $f5, $f5, $f4
    /* D3F5C 150A6AAC 46144342 */  mul.s      $f13, $f8, $f20
    /* D3F60 150A6AB0 46007106 */  mov.s      $f4, $f14
    /* D3F64 150A6AB4 46154202 */  mul.s      $f8, $f8, $f21
    /* D3F68 150A6AB8 460D6300 */  add.s      $f12, $f12, $f13
    /* D3F6C 150A6ABC 461439C2 */  mul.s      $f7, $f7, $f20
    /* D3F70 150A6AC0 00000000 */  nop
    /* D3F74 150A6AC4 46155382 */  mul.s      $f14, $f10, $f21
    /* D3F78 150A6AC8 46074201 */  sub.s      $f8, $f8, $f7
    /* D3F7C 150A6ACC 46145BC2 */  mul.s      $f15, $f11, $f20
    /* D3F80 150A6AD0 460061C6 */  mov.s      $f7, $f12
    /* D3F84 150A6AD4 46155AC2 */  mul.s      $f11, $f11, $f21
    /* D3F88 150A6AD8 460F7380 */  add.s      $f14, $f14, $f15
    /* D3F8C 150A6ADC 46145282 */  mul.s      $f10, $f10, $f20
    /* D3F90 150A6AE0 460A5AC1 */  sub.s      $f11, $f11, $f10
    /* D3F94 150A6AE4 46007286 */  mov.s      $f10, $f14
  .L150A6AE8:
    /* D3F98 150A6AE8 12800022 */  beqz       $s4, .L150A6B74
    /* D3F9C 150A6AEC 00000000 */   nop
    /* D3FA0 150A6AF0 46170B02 */  mul.s      $f12, $f1, $f23
    /* D3FA4 150A6AF4 00000000 */  nop
    /* D3FA8 150A6AF8 46160342 */  mul.s      $f13, $f0, $f22
    /* D3FAC 150A6AFC 00000000 */  nop
    /* D3FB0 150A6B00 46170002 */  mul.s      $f0, $f0, $f23
    /* D3FB4 150A6B04 460D6300 */  add.s      $f12, $f12, $f13
    /* D3FB8 150A6B08 46160842 */  mul.s      $f1, $f1, $f22
    /* D3FBC 150A6B0C 00000000 */  nop
    /* D3FC0 150A6B10 46172382 */  mul.s      $f14, $f4, $f23
    /* D3FC4 150A6B14 46010001 */  sub.s      $f0, $f0, $f1
    /* D3FC8 150A6B18 46161BC2 */  mul.s      $f15, $f3, $f22
    /* D3FCC 150A6B1C 46006046 */  mov.s      $f1, $f12
    /* D3FD0 150A6B20 461718C2 */  mul.s      $f3, $f3, $f23
    /* D3FD4 150A6B24 460F7380 */  add.s      $f14, $f14, $f15
    /* D3FD8 150A6B28 46162102 */  mul.s      $f4, $f4, $f22
    /* D3FDC 150A6B2C 00000000 */  nop
    /* D3FE0 150A6B30 46173B02 */  mul.s      $f12, $f7, $f23
    /* D3FE4 150A6B34 460418C1 */  sub.s      $f3, $f3, $f4
    /* D3FE8 150A6B38 46163342 */  mul.s      $f13, $f6, $f22
    /* D3FEC 150A6B3C 46007106 */  mov.s      $f4, $f14
    /* D3FF0 150A6B40 46173182 */  mul.s      $f6, $f6, $f23
    /* D3FF4 150A6B44 460D6300 */  add.s      $f12, $f12, $f13
    /* D3FF8 150A6B48 461639C2 */  mul.s      $f7, $f7, $f22
    /* D3FFC 150A6B4C 00000000 */  nop
    /* D4000 150A6B50 46175382 */  mul.s      $f14, $f10, $f23
    /* D4004 150A6B54 46073181 */  sub.s      $f6, $f6, $f7
    /* D4008 150A6B58 46164BC2 */  mul.s      $f15, $f9, $f22
    /* D400C 150A6B5C 460061C6 */  mov.s      $f7, $f12
    /* D4010 150A6B60 46174A42 */  mul.s      $f9, $f9, $f23
    /* D4014 150A6B64 460F7380 */  add.s      $f14, $f14, $f15
    /* D4018 150A6B68 46165282 */  mul.s      $f10, $f10, $f22
    /* D401C 150A6B6C 460A4A41 */  sub.s      $f9, $f9, $f10
    /* D4020 150A6B70 46007286 */  mov.s      $f10, $f14
  .L150A6B74: /* Round with the current FCSR and store xyz plus a zero flag via KSEG1. */
    /* D4024 150A6B74 862C008C */  lh         $t4, 0x8C($s1)
    /* D4028 150A6B78 862D008E */  lh         $t5, 0x8E($s1)
    /* D402C 150A6B7C 862E0090 */  lh         $t6, 0x90($s1)
    /* D4030 150A6B80 3C08800C */  lui        $t0, %hi(D_800BE9C0)
    /* D4034 150A6B84 8108E9C0 */  lb         $t0, %lo(D_800BE9C0)($t0)
    /* D4038 150A6B88 00084180 */  sll        $t0, $t0, 6
    /* D403C 150A6B8C 01114021 */  addu       $t0, $t0, $s1
    /* D4040 150A6B90 3C09A000 */  lui        $t1, 0xA000
    /* D4044 150A6B94 01094025 */  or         $t0, $t0, $t1
    /* D4048 150A6B98 46000024 */  cvt.w.s    $f0, $f0
    /* D404C 150A6B9C 46000864 */  cvt.w.s    $f1, $f1
    /* D4050 150A6BA0 460010A4 */  cvt.w.s    $f2, $f2
    /* D4054 150A6BA4 460018E4 */  cvt.w.s    $f3, $f3
    /* D4058 150A6BA8 46002124 */  cvt.w.s    $f4, $f4
    /* D405C 150A6BAC 46002964 */  cvt.w.s    $f5, $f5
    /* D4060 150A6BB0 460031A4 */  cvt.w.s    $f6, $f6
    /* D4064 150A6BB4 460039E4 */  cvt.w.s    $f7, $f7
    /* D4068 150A6BB8 46004224 */  cvt.w.s    $f8, $f8
    /* D406C 150A6BBC 46004A64 */  cvt.w.s    $f9, $f9
    /* D4070 150A6BC0 460052A4 */  cvt.w.s    $f10, $f10
    /* D4074 150A6BC4 46005AE4 */  cvt.w.s    $f11, $f11
    /* D4078 150A6BC8 44090000 */  mfc1       $t1, $f0
    /* D407C 150A6BCC 440A0800 */  mfc1       $t2, $f1
    /* D4080 150A6BD0 440B1000 */  mfc1       $t3, $f2
    /* D4084 150A6BD4 012C4821 */  addu       $t1, $t1, $t4
    /* D4088 150A6BD8 00094C3C */  dsll32     $t1, $t1, 16
    /* D408C 150A6BDC 014D5021 */  addu       $t2, $t2, $t5
    /* D4090 150A6BE0 314AFFFF */  andi       $t2, $t2, 0xFFFF
    /* D4094 150A6BE4 000A503C */  dsll32     $t2, $t2, 0
    /* D4098 150A6BE8 016E5821 */  addu       $t3, $t3, $t6
    /* D409C 150A6BEC 316BFFFF */  andi       $t3, $t3, 0xFFFF
    /* D40A0 150A6BF0 000B5C38 */  dsll       $t3, $t3, 16
    /* D40A4 150A6BF4 012A4825 */  or         $t1, $t1, $t2
    /* D40A8 150A6BF8 012B4825 */  or         $t1, $t1, $t3
    /* D40AC 150A6BFC FD090000 */  sd         $t1, 0x0($t0)
    /* D40B0 150A6C00 44091800 */  mfc1       $t1, $f3
    /* D40B4 150A6C04 440A2000 */  mfc1       $t2, $f4
    /* D40B8 150A6C08 440B2800 */  mfc1       $t3, $f5
    /* D40BC 150A6C0C 012C4821 */  addu       $t1, $t1, $t4
    /* D40C0 150A6C10 00094C3C */  dsll32     $t1, $t1, 16
    /* D40C4 150A6C14 014D5021 */  addu       $t2, $t2, $t5
    /* D40C8 150A6C18 314AFFFF */  andi       $t2, $t2, 0xFFFF
    /* D40CC 150A6C1C 000A503C */  dsll32     $t2, $t2, 0
    /* D40D0 150A6C20 016E5821 */  addu       $t3, $t3, $t6
    /* D40D4 150A6C24 316BFFFF */  andi       $t3, $t3, 0xFFFF
    /* D40D8 150A6C28 000B5C38 */  dsll       $t3, $t3, 16
    /* D40DC 150A6C2C 012A4825 */  or         $t1, $t1, $t2
    /* D40E0 150A6C30 012B4825 */  or         $t1, $t1, $t3
    /* D40E4 150A6C34 FD090010 */  sd         $t1, 0x10($t0)
    /* D40E8 150A6C38 44093000 */  mfc1       $t1, $f6
    /* D40EC 150A6C3C 440A3800 */  mfc1       $t2, $f7
    /* D40F0 150A6C40 440B4000 */  mfc1       $t3, $f8
    /* D40F4 150A6C44 012C4821 */  addu       $t1, $t1, $t4
    /* D40F8 150A6C48 00094C3C */  dsll32     $t1, $t1, 16
    /* D40FC 150A6C4C 014D5021 */  addu       $t2, $t2, $t5
    /* D4100 150A6C50 314AFFFF */  andi       $t2, $t2, 0xFFFF
    /* D4104 150A6C54 000A503C */  dsll32     $t2, $t2, 0
    /* D4108 150A6C58 016E5821 */  addu       $t3, $t3, $t6
    /* D410C 150A6C5C 316BFFFF */  andi       $t3, $t3, 0xFFFF
    /* D4110 150A6C60 000B5C38 */  dsll       $t3, $t3, 16
    /* D4114 150A6C64 012A4825 */  or         $t1, $t1, $t2
    /* D4118 150A6C68 012B4825 */  or         $t1, $t1, $t3
    /* D411C 150A6C6C FD090020 */  sd         $t1, 0x20($t0)
    /* D4120 150A6C70 44094800 */  mfc1       $t1, $f9
    /* D4124 150A6C74 440A5000 */  mfc1       $t2, $f10
    /* D4128 150A6C78 440B5800 */  mfc1       $t3, $f11
    /* D412C 150A6C7C 012C4821 */  addu       $t1, $t1, $t4
    /* D4130 150A6C80 00094C3C */  dsll32     $t1, $t1, 16
    /* D4134 150A6C84 014D5021 */  addu       $t2, $t2, $t5
    /* D4138 150A6C88 314AFFFF */  andi       $t2, $t2, 0xFFFF
    /* D413C 150A6C8C 000A503C */  dsll32     $t2, $t2, 0
    /* D4140 150A6C90 016E5821 */  addu       $t3, $t3, $t6
    /* D4144 150A6C94 316BFFFF */  andi       $t3, $t3, 0xFFFF
    /* D4148 150A6C98 000B5C38 */  dsll       $t3, $t3, 16
    /* D414C 150A6C9C 012A4825 */  or         $t1, $t1, $t2
    /* D4150 150A6CA0 012B4825 */  or         $t1, $t1, $t3
    /* D4154 150A6CA4 FD090030 */  sd         $t1, 0x30($t0)
    /* D4158 150A6CA8 31E90008 */  andi       $t1, $t7, 0x8
    /* D415C 150A6CAC 5520000D */  bnel       $t1, $zero, .L150A6CE4
    /* D4160 150A6CB0 240A0001 */   addiu     $t2, $zero, 0x1
    /* D4164 150A6CB4 31E90010 */  andi       $t1, $t7, 0x10
    /* D4168 150A6CB8 5520000A */  bnel       $t1, $zero, .L150A6CE4
    /* D416C 150A6CBC 240A0002 */   addiu     $t2, $zero, 0x2
    /* D4170 150A6CC0 31E90400 */  andi       $t1, $t7, 0x400
    /* D4174 150A6CC4 55200007 */  bnel       $t1, $zero, .L150A6CE4
    /* D4178 150A6CC8 240A0004 */   addiu     $t2, $zero, 0x4
    /* D417C 150A6CCC 31E91000 */  andi       $t1, $t7, 0x1000
    /* D4180 150A6CD0 55200004 */  bnel       $t1, $zero, .L150A6CE4
    /* D4184 150A6CD4 240A0005 */   addiu     $t2, $zero, 0x5
    /* D4188 150A6CD8 31E92000 */  andi       $t1, $t7, 0x2000
    /* D418C 150A6CDC 55200001 */  bnel       $t1, $zero, .L150A6CE4
    /* D4190 150A6CE0 240A0006 */   addiu     $t2, $zero, 0x6
  .L150A6CE4: /* Emit only the combiner changes required by this quad. */
    /* D4194 150A6CE4 3C09800E */  lui        $t1, %hi(D_800DD1BE)
    /* D4198 150A6CE8 8529D1BE */  lh         $t1, %lo(D_800DD1BE)($t1)
    /* D419C 150A6CEC 112A0053 */  beq        $t1, $t2, .L150A6E3C
    /* D41A0 150A6CF0 00000000 */   nop
    /* D41A4 150A6CF4 3C01800E */  lui        $at, %hi(D_800DD1BE)
    /* D41A8 150A6CF8 A42AD1BE */  sh         $t2, %lo(D_800DD1BE)($at)
    /* D41AC 150A6CFC 12400005 */  beqz       $s2, .L150A6D14
    /* D41B0 150A6D00 00009025 */   or        $s2, $zero, $zero
    /* D41B4 150A6D04 3C01E700 */  lui        $at, (0xE7000000 >> 16)
    /* D41B8 150A6D08 AE010000 */  sw         $at, 0x0($s0)
    /* D41BC 150A6D0C AE000004 */  sw         $zero, 0x4($s0)
    /* D41C0 150A6D10 26100008 */  addiu      $s0, $s0, 0x8
  .L150A6D14:
    /* D41C4 150A6D14 24010001 */  addiu      $at, $zero, 0x1
    /* D41C8 150A6D18 1541000A */  bne        $t2, $at, .L150A6D44
    /* D41CC 150A6D1C 00000000 */   nop
    /* D41D0 150A6D20 3C01FC12 */  lui        $at, (0xFC121824 >> 16)
    /* D41D4 150A6D24 34211824 */  ori        $at, $at, (0xFC121824 & 0xFFFF)
    /* D41D8 150A6D28 AE010000 */  sw         $at, 0x0($s0)
    /* D41DC 150A6D2C 3C01FF33 */  lui        $at, (0xFF33FFFF >> 16)
    /* D41E0 150A6D30 3421FFFF */  ori        $at, $at, (0xFF33FFFF & 0xFFFF)
    /* D41E4 150A6D34 AE010004 */  sw         $at, 0x4($s0)
    /* D41E8 150A6D38 26100008 */  addiu      $s0, $s0, 0x8
    /* D41EC 150A6D3C 09429B8F */  j          func_150A6E3C
    /* D41F0 150A6D40 00000000 */   nop
  .L150A6D44:
    /* D41F4 150A6D44 24010002 */  addiu      $at, $zero, 0x2
    /* D41F8 150A6D48 1541000A */  bne        $t2, $at, .L150A6D74
    /* D41FC 150A6D4C 00000000 */   nop
    /* D4200 150A6D50 3C01FCFF */  lui        $at, (0xFCFFFFFF >> 16)
    /* D4204 150A6D54 3421FFFF */  ori        $at, $at, (0xFCFFFFFF & 0xFFFF)
    /* D4208 150A6D58 AE010000 */  sw         $at, 0x0($s0)
    /* D420C 150A6D5C 3C01FFFC */  lui        $at, (0xFFFCF279 >> 16)
    /* D4210 150A6D60 3421F279 */  ori        $at, $at, (0xFFFCF279 & 0xFFFF)
    /* D4214 150A6D64 AE010004 */  sw         $at, 0x4($s0)
    /* D4218 150A6D68 26100008 */  addiu      $s0, $s0, 0x8
    /* D421C 150A6D6C 09429B8F */  j          func_150A6E3C
    /* D4220 150A6D70 00000000 */   nop
  .L150A6D74:
    /* D4224 150A6D74 24010004 */  addiu      $at, $zero, 0x4
    /* D4228 150A6D78 1541000A */  bne        $t2, $at, .L150A6DA4
    /* D422C 150A6D7C 00000000 */   nop
    /* D4230 150A6D80 3C01FC12 */  lui        $at, (0xFC123224 >> 16)
    /* D4234 150A6D84 34213224 */  ori        $at, $at, (0xFC123224 & 0xFFFF)
    /* D4238 150A6D88 AE010000 */  sw         $at, 0x0($s0)
    /* D423C 150A6D8C 3C01FF67 */  lui        $at, (0xFF67FFFF >> 16)
    /* D4240 150A6D90 3421FFFF */  ori        $at, $at, (0xFF67FFFF & 0xFFFF)
    /* D4244 150A6D94 AE010004 */  sw         $at, 0x4($s0)
    /* D4248 150A6D98 26100008 */  addiu      $s0, $s0, 0x8
    /* D424C 150A6D9C 09429B8F */  j          func_150A6E3C
    /* D4250 150A6DA0 00000000 */   nop
  .L150A6DA4:
    /* D4254 150A6DA4 24010005 */  addiu      $at, $zero, 0x5
    /* D4258 150A6DA8 1541000A */  bne        $t2, $at, .L150A6DD4
    /* D425C 150A6DAC 00000000 */   nop
    /* D4260 150A6DB0 3C01FCFF */  lui        $at, (0xFCFFB3FF >> 16)
    /* D4264 150A6DB4 3421B3FF */  ori        $at, $at, (0xFCFFB3FF & 0xFFFF)
    /* D4268 150A6DB8 AE010000 */  sw         $at, 0x0($s0)
    /* D426C 150A6DBC 3C01FF66 */  lui        $at, (0xFF667F3F >> 16)
    /* D4270 150A6DC0 34217F3F */  ori        $at, $at, (0xFF667F3F & 0xFFFF)
    /* D4274 150A6DC4 AE010004 */  sw         $at, 0x4($s0)
    /* D4278 150A6DC8 26100008 */  addiu      $s0, $s0, 0x8
    /* D427C 150A6DCC 09429B8F */  j          func_150A6E3C
    /* D4280 150A6DD0 00000000 */   nop
  .L150A6DD4:
    /* D4284 150A6DD4 24010006 */  addiu      $at, $zero, 0x6
    /* D4288 150A6DD8 15410011 */  bne        $t2, $at, .L150A6E20
    /* D428C 150A6DDC 00000000 */   nop
    /* D4290 150A6DE0 3C01EF18 */  lui        $at, (0xEF182C0F >> 16)
    /* D4294 150A6DE4 34212C0F */  ori        $at, $at, (0xEF182C0F & 0xFFFF)
    /* D4298 150A6DE8 AE010000 */  sw         $at, 0x0($s0)
    /* D429C 150A6DEC 3C010C18 */  lui        $at, (0xC184B50 >> 16)
    /* D42A0 150A6DF0 34214B50 */  ori        $at, $at, (0xC184B50 & 0xFFFF)
    /* D42A4 150A6DF4 AE010004 */  sw         $at, 0x4($s0)
    /* D42A8 150A6DF8 26100008 */  addiu      $s0, $s0, 0x8
    /* D42AC 150A6DFC 3C01FC12 */  lui        $at, (0xFC1235FF >> 16)
    /* D42B0 150A6E00 342135FF */  ori        $at, $at, (0xFC1235FF & 0xFFFF)
    /* D42B4 150A6E04 AE010000 */  sw         $at, 0x0($s0)
    /* D42B8 150A6E08 3C01FFFF */  lui        $at, (0xFFFFFE38 >> 16)
    /* D42BC 150A6E0C 3421FE38 */  ori        $at, $at, (0xFFFFFE38 & 0xFFFF)
    /* D42C0 150A6E10 AE010004 */  sw         $at, 0x4($s0)
    /* D42C4 150A6E14 26100008 */  addiu      $s0, $s0, 0x8
    /* D42C8 150A6E18 09429B8F */  j          func_150A6E3C
    /* D42CC 150A6E1C 00000000 */   nop
  .L150A6E20:
    /* D42D0 150A6E20 3C01FCFF */  lui        $at, (0xFCFF99FF >> 16)
    /* D42D4 150A6E24 342199FF */  ori        $at, $at, (0xFCFF99FF & 0xFFFF)
    /* D42D8 150A6E28 AE010000 */  sw         $at, 0x0($s0)
    /* D42DC 150A6E2C 3C01FF32 */  lui        $at, (0xFF327F3F >> 16)
    /* D42E0 150A6E30 34217F3F */  ori        $at, $at, (0xFF327F3F & 0xFFFF)
    /* D42E4 150A6E34 AE010004 */  sw         $at, 0x4($s0)
    /* D42E8 150A6E38 26100008 */  addiu      $s0, $s0, 0x8
.L150A6E3C: /* Update primitive alpha and render mode independently. */
    /* D42EC 150A6E3C 31E90800 */  andi       $t1, $t7, 0x800
    /* D42F0 150A6E40 1120000D */  beqz       $t1, .L150A6E78
    /* D42F4 150A6E44 00000000 */   nop
    /* D42F8 150A6E48 3C09800E */  lui        $t1, %hi(D_800DD1C6)
    /* D42FC 150A6E4C 8529D1C6 */  lh         $t1, %lo(D_800DD1C6)($t1)
    /* D4300 150A6E50 922B00A4 */  lbu        $t3, 0xA4($s1)
    /* D4304 150A6E54 112B0008 */  beq        $t1, $t3, .L150A6E78
    /* D4308 150A6E58 00000000 */   nop
    /* D430C 150A6E5C 3C01800E */  lui        $at, %hi(D_800DD1C6)
    /* D4310 150A6E60 A42BD1C6 */  sh         $t3, %lo(D_800DD1C6)($at)
    /* D4314 150A6E64 3C09FA00 */  lui        $t1, (0xFA000000 >> 16)
    /* D4318 150A6E68 35290000 */  ori        $t1, $t1, (0xFA000000 & 0xFFFF)
    /* D431C 150A6E6C AE090000 */  sw         $t1, 0x0($s0)
    /* D4320 150A6E70 26100008 */  addiu      $s0, $s0, 0x8
    /* D4324 150A6E74 AE0BFFFC */  sw         $t3, -0x4($s0)
  .L150A6E78:
    /* D4328 150A6E78 3C0B800D */  lui        $t3, %hi(D_800D2C9C)
    /* D432C 150A6E7C 8D6B2C9C */  lw         $t3, %lo(D_800D2C9C)($t3)
    /* D4330 150A6E80 31E90020 */  andi       $t1, $t7, 0x20
    /* D4334 150A6E84 55200005 */  bnel       $t1, $zero, .L150A6E9C
    /* D4338 150A6E88 240A0001 */   addiu     $t2, $zero, 0x1
    /* D433C 150A6E8C 31E92000 */  andi       $t1, $t7, 0x2000
    /* D4340 150A6E90 55200002 */  bnel       $t1, $zero, .L150A6E9C
    /* D4344 150A6E94 240A0003 */   addiu     $t2, $zero, 0x3
    /* D4348 150A6E98 240A0002 */  addiu      $t2, $zero, 0x2
  .L150A6E9C:
    /* D434C 150A6E9C 3C09800E */  lui        $t1, %hi(D_800DD1BC)
    /* D4350 150A6EA0 8529D1BC */  lh         $t1, %lo(D_800DD1BC)($t1)
    /* D4354 150A6EA4 112A0021 */  beq        $t1, $t2, .L150A6F2C
    /* D4358 150A6EA8 00000000 */   nop
    /* D435C 150A6EAC 3C01800E */  lui        $at, %hi(D_800DD1BC)
    /* D4360 150A6EB0 A42AD1BC */  sh         $t2, %lo(D_800DD1BC)($at)
    /* D4364 150A6EB4 24010003 */  addiu      $at, $zero, 0x3
    /* D4368 150A6EB8 1141001C */  beq        $t2, $at, .L150A6F2C
    /* D436C 150A6EBC 00000000 */   nop
    /* D4370 150A6EC0 12400005 */  beqz       $s2, .L150A6ED8
    /* D4374 150A6EC4 00000000 */   nop
    /* D4378 150A6EC8 3C01E700 */  lui        $at, (0xE7000000 >> 16)
    /* D437C 150A6ECC AE010000 */  sw         $at, 0x0($s0)
    /* D4380 150A6ED0 AE000004 */  sw         $zero, 0x4($s0)
    /* D4384 150A6ED4 26100008 */  addiu      $s0, $s0, 0x8
  .L150A6ED8:
    /* D4388 150A6ED8 24010001 */  addiu      $at, $zero, 0x1
    /* D438C 150A6EDC 1541000B */  bne        $t2, $at, .L150A6F0C
    /* D4390 150A6EE0 00000000 */   nop
    /* D4394 150A6EE4 3C01EF08 */  lui        $at, (0xEF082C0F >> 16)
    /* D4398 150A6EE8 34212C0F */  ori        $at, $at, (0xEF082C0F & 0xFFFF)
    /* D439C 150A6EEC 002B0825 */  or         $at, $at, $t3
    /* D43A0 150A6EF0 AE010000 */  sw         $at, 0x0($s0)
    /* D43A4 150A6EF4 3C010F0A */  lui        $at, (0xF0A3238 >> 16)
    /* D43A8 150A6EF8 34213238 */  ori        $at, $at, (0xF0A3238 & 0xFFFF)
    /* D43AC 150A6EFC AE010004 */  sw         $at, 0x4($s0)
    /* D43B0 150A6F00 26100008 */  addiu      $s0, $s0, 0x8
    /* D43B4 150A6F04 09429BCB */  j          func_150A6F2C
    /* D43B8 150A6F08 00000000 */   nop
  .L150A6F0C:
    /* D43BC 150A6F0C 3C01EF08 */  lui        $at, (0xEF082C0F >> 16)
    /* D43C0 150A6F10 34212C0F */  ori        $at, $at, (0xEF082C0F & 0xFFFF)
    /* D43C4 150A6F14 002B0825 */  or         $at, $at, $t3
    /* D43C8 150A6F18 AE010000 */  sw         $at, 0x0($s0)
    /* D43CC 150A6F1C 3C010050 */  lui        $at, (0x504B50 >> 16)
    /* D43D0 150A6F20 34214B50 */  ori        $at, $at, (0x504B50 & 0xFFFF)
    /* D43D4 150A6F24 AE010004 */  sw         $at, 0x4($s0)
    /* D43D8 150A6F28 26100008 */  addiu      $s0, $s0, 0x8
.L150A6F2C: /* Load four vertices and draw the two triangles. */
    /* D43DC 150A6F2C 3C010100 */  lui        $at, (0x1004008 >> 16)
    /* D43E0 150A6F30 34214008 */  ori        $at, $at, (0x1004008 & 0xFFFF)
    /* D43E4 150A6F34 AE010000 */  sw         $at, 0x0($s0)
    /* D43E8 150A6F38 AE080004 */  sw         $t0, 0x4($s0)
    /* D43EC 150A6F3C 3C010500 */  lui        $at, (0x5000402 >> 16)
    /* D43F0 150A6F40 34210402 */  ori        $at, $at, (0x5000402 & 0xFFFF)
    /* D43F4 150A6F44 AE010008 */  sw         $at, 0x8($s0)
    /* D43F8 150A6F48 AE00000C */  sw         $zero, 0xC($s0)
    /* D43FC 150A6F4C 3C010500 */  lui        $at, (0x5000604 >> 16)
    /* D4400 150A6F50 34210604 */  ori        $at, $at, (0x5000604 & 0xFFFF)
    /* D4404 150A6F54 AE010010 */  sw         $at, 0x10($s0)
    /* D4408 150A6F58 AE000014 */  sw         $zero, 0x14($s0)
    /* D440C 150A6F5C 26100018 */  addiu      $s0, $s0, 0x18
  .L150A6F60:
    /* D4410 150A6F60 02001025 */  or         $v0, $s0, $zero
    /* D4414 150A6F64 8FB00020 */  lw         $s0, 0x20($sp)
    /* D4418 150A6F68 8FB10024 */  lw         $s1, 0x24($sp)
    /* D441C 150A6F6C 8FB20028 */  lw         $s2, 0x28($sp)
    /* D4420 150A6F70 8FB3002C */  lw         $s3, 0x2C($sp)
    /* D4424 150A6F74 8FB40030 */  lw         $s4, 0x30($sp)
    /* D4428 150A6F78 C7B40034 */  lwc1       $f20, 0x34($sp)
    /* D442C 150A6F7C C7B50038 */  lwc1       $f21, 0x38($sp)
    /* D4430 150A6F80 C7B6003C */  lwc1       $f22, 0x3C($sp)
    /* D4434 150A6F84 C7B70040 */  lwc1       $f23, 0x40($sp)
    /* D4438 150A6F88 8FBF0044 */  lw         $ra, 0x44($sp)
    /* D443C 150A6F8C 27BD0050 */  addiu      $sp, $sp, 0x50
    /* D4440 150A6F90 03E00008 */  jr         $ra
    /* D4444 150A6F94 00000000 */   nop
endlabel func_150A6860
