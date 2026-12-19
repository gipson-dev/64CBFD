glabel func_150A5B90
    /* D3040 150A5B90 27BDFFD0 */  addiu      $sp, $sp, -0x30
    /* D3044 150A5B94 AFBF0000 */  sw         $ra, 0x0($sp)
    /* D3048 150A5B98 AFB00004 */  sw         $s0, 0x4($sp)
    /* D304C 150A5B9C AFB10008 */  sw         $s1, 0x8($sp)
    /* D3050 150A5BA0 AFB2000C */  sw         $s2, 0xC($sp)
    /* D3054 150A5BA4 AFB30010 */  sw         $s3, 0x10($sp)
    /* D3058 150A5BA8 AFB40014 */  sw         $s4, 0x14($sp)
    /* D305C 150A5BAC AFB50018 */  sw         $s5, 0x18($sp)
    /* D3060 150A5BB0 AFB6001C */  sw         $s6, 0x1C($sp)
    /* D3064 150A5BB4 AFB70020 */  sw         $s7, 0x20($sp)
    /* D3068 150A5BB8 AFBE0024 */  sw         $fp, 0x24($sp)
    /* D306C 150A5BBC AFBC0028 */  sw         $gp, 0x28($sp)
    /* D3070 150A5BC0 AFBF002C */  sw         $ra, 0x2C($sp)
    /* D3074 150A5BC4 27BDFFC8 */  addiu      $sp, $sp, -0x38
    /* D3078 150A5BC8 AFBF0000 */  sw         $ra, 0x0($sp)
    /* D307C 150A5BCC E7B40004 */  swc1       $f20, 0x4($sp)
    /* D3080 150A5BD0 E7B50008 */  swc1       $f21, 0x8($sp)
    /* D3084 150A5BD4 E7B6000C */  swc1       $f22, 0xC($sp)
    /* D3088 150A5BD8 E7B70010 */  swc1       $f23, 0x10($sp)
    /* D308C 150A5BDC E7B80014 */  swc1       $f24, 0x14($sp)
    /* D3090 150A5BE0 E7B90018 */  swc1       $f25, 0x18($sp)
    /* D3094 150A5BE4 E7BA001C */  swc1       $f26, 0x1C($sp)
    /* D3098 150A5BE8 E7BB0020 */  swc1       $f27, 0x20($sp)
    /* D309C 150A5BEC E7BC0024 */  swc1       $f28, 0x24($sp)
    /* D30A0 150A5BF0 E7BD0028 */  swc1       $f29, 0x28($sp)
    /* D30A4 150A5BF4 E7BE002C */  swc1       $f30, 0x2C($sp)
    /* D30A8 150A5BF8 E7BF0030 */  swc1       $f31, 0x30($sp)
    /* D30AC 150A5BFC 3C01800D */  lui        $at, %hi(D_800D3680)
    /* D30B0 150A5C00 C4303680 */  lwc1       $f16, %lo(D_800D3680)($at)
    /* D30B4 150A5C04 3C01800D */  lui        $at, %hi(D_800D3680 + 0x4)
    /* D30B8 150A5C08 C4313684 */  lwc1       $f17, %lo(D_800D3680 + 0x4)($at)
    /* D30BC 150A5C0C 3C01800D */  lui        $at, %hi(D_800D368C)
    /* D30C0 150A5C10 C432368C */  lwc1       $f18, %lo(D_800D368C)($at)
    /* D30C4 150A5C14 3C01800D */  lui        $at, %hi(D_800D3688)
    /* D30C8 150A5C18 C4333688 */  lwc1       $f19, %lo(D_800D3688)($at)
    /* D30CC 150A5C1C C4D40000 */  lwc1       $f20, 0x0($a2)
    /* D30D0 150A5C20 00007020 */  add        $t6, $zero, $zero /* handwritten instruction */
    /* D30D4 150A5C24 C4D50004 */  lwc1       $f21, 0x4($a2)
    /* D30D8 150A5C28 C4D60008 */  lwc1       $f22, 0x8($a2)
    /* D30DC 150A5C2C C4D70010 */  lwc1       $f23, 0x10($a2)
    /* D30E0 150A5C30 C4D80014 */  lwc1       $f24, 0x14($a2)
    /* D30E4 150A5C34 C4D90018 */  lwc1       $f25, 0x18($a2)
    /* D30E8 150A5C38 C4DA0020 */  lwc1       $f26, 0x20($a2)
    /* D30EC 150A5C3C C4DB0024 */  lwc1       $f27, 0x24($a2)
    /* D30F0 150A5C40 C4DC0028 */  lwc1       $f28, 0x28($a2)
    /* D30F4 150A5C44 C4DD0030 */  lwc1       $f29, 0x30($a2)
    /* D30F8 150A5C48 3C13800D */  lui        $s3, %hi(D_800D3694)
    /* D30FC 150A5C4C 8E733694 */  lw         $s3, %lo(D_800D3694)($s3)
    /* D3100 150A5C50 C4DE0034 */  lwc1       $f30, 0x34($a2)
    /* D3104 150A5C54 C4DF0038 */  lwc1       $f31, 0x38($a2)
    /* D3108 150A5C58 3C19800E */  lui        $t9, %hi(D_800DBE40)
    /* D310C 150A5C5C 8F39BE40 */  lw         $t9, %lo(D_800DBE40)($t9)
    /* D3110 150A5C60 3C18800E */  lui        $t8, %hi(D_800DF0E8)
    /* D3114 150A5C64 8F18F0E8 */  lw         $t8, %lo(D_800DF0E8)($t8)
    /* D3118 150A5C68 3C1E800E */  lui        $fp, %hi(D_800DF0F0)
    /* D311C 150A5C6C 8FDEF0F0 */  lw         $fp, %lo(D_800DF0F0)($fp)
    /* D3120 150A5C70 3C17800E */  lui        $s7, %hi(D_800DF0EC)
    /* D3124 150A5C74 8EF7F0EC */  lw         $s7, %lo(D_800DF0EC)($s7)
    /* D3128 150A5C78 3C16800E */  lui        $s6, %hi(D_800DF0F4)
    /* D312C 150A5C7C 8ED6F0F4 */  lw         $s6, %lo(D_800DF0F4)($s6)
    /* D3130 150A5C80 3C0A800D */  lui        $t2, %hi(D_800D3690)
    /* D3134 150A5C84 8D4A3690 */  lw         $t2, %lo(D_800D3690)($t2)
  glabel func_150A5C88
    /* D3138 150A5C88 8C900000 */  lw         $s0, 0x0($a0)
    /* D313C 150A5C8C 1093004F */  beq        $a0, $s3, .L150A5DCC
    /* D3140 150A5C90 24840004 */   addiu     $a0, $a0, 0x4
    /* D3144 150A5C94 5200FFFC */  beql       $s0, $zero, func_150A5C88
    /* D3148 150A5C98 25CE0020 */   addiu     $t6, $t6, 0x20
    /* D314C 150A5C9C 32080001 */  andi       $t0, $s0, 0x1
  .L150A5CA0:
    /* D3150 150A5CA0 15000007 */  bnez       $t0, .L150A5CC0
    /* D3154 150A5CA4 00108042 */   srl       $s0, $s0, 1
  .L150A5CA8:
    /* D3158 150A5CA8 32080001 */  andi       $t0, $s0, 0x1
    /* D315C 150A5CAC 5600FFFC */  bnel       $s0, $zero, .L150A5CA0
    /* D3160 150A5CB0 25CE0001 */   addiu     $t6, $t6, 0x1
    /* D3164 150A5CB4 25CE0020 */  addiu      $t6, $t6, 0x20
    /* D3168 150A5CB8 09429722 */  j          func_150A5C88
    /* D316C 150A5CBC 31CEFFE0 */   andi      $t6, $t6, 0xFFE0
  .L150A5CC0:
    /* D3170 150A5CC0 000E40C0 */  sll        $t0, $t6, 3
    /* D3174 150A5CC4 01194021 */  addu       $t0, $t0, $t9
    /* D3178 150A5CC8 85090000 */  lh         $t1, 0x0($t0)
    /* D317C 150A5CCC 02E9082A */  slt        $at, $s7, $t1
    /* D3180 150A5CD0 1420FFF5 */  bnez       $at, .L150A5CA8
    /* D3184 150A5CD4 85090002 */   lh        $t1, 0x2($t0)
    /* D3188 150A5CD8 02C9082A */  slt        $at, $s6, $t1
    /* D318C 150A5CDC 1420FFF2 */  bnez       $at, .L150A5CA8
    /* D3190 150A5CE0 85090004 */   lh        $t1, 0x4($t0)
    /* D3194 150A5CE4 0138082A */  slt        $at, $t1, $t8
    /* D3198 150A5CE8 1420FFEF */  bnez       $at, .L150A5CA8
    /* D319C 150A5CEC 85090006 */   lh        $t1, 0x6($t0)
    /* D31A0 150A5CF0 013E082A */  slt        $at, $t1, $fp
    /* D31A4 150A5CF4 1420FFEC */  bnez       $at, .L150A5CA8
    /* D31A8 150A5CF8 00A06825 */   or        $t5, $a1, $zero
    /* D31AC 150A5CFC 000E8880 */  sll        $s1, $t6, 2
    /* D31B0 150A5D00 000E60C0 */  sll        $t4, $t6, 3
    /* D31B4 150A5D04 022C8820 */  add        $s1, $s1, $t4 /* handwritten instruction */
    /* D31B8 150A5D08 022A8820 */  add        $s1, $s1, $t2 /* handwritten instruction */
    /* D31BC 150A5D0C 241200FF */  addiu      $s2, $zero, 0xFF
    /* D31C0 150A5D10 0D42984F */  jal        func_150A613C
    /* D31C4 150A5D14 8E2C0000 */   lw        $t4, 0x0($s1)
    /* D31C8 150A5D18 46006906 */  mov.s      $f4, $f13
    /* D31CC 150A5D1C 0160A025 */  or         $s4, $t3, $zero
    /* D31D0 150A5D20 46007146 */  mov.s      $f5, $f14
    /* D31D4 150A5D24 46007986 */  mov.s      $f6, $f15
    /* D31D8 150A5D28 0D42984F */  jal        func_150A613C
    /* D31DC 150A5D2C 8E2C0004 */   lw        $t4, 0x4($s1)
    /* D31E0 150A5D30 0160A825 */  or         $s5, $t3, $zero
    /* D31E4 150A5D34 460069C6 */  mov.s      $f7, $f13
    /* D31E8 150A5D38 46007206 */  mov.s      $f8, $f14
    /* D31EC 150A5D3C 46007A46 */  mov.s      $f9, $f15
    /* D31F0 150A5D40 0D42984F */  jal        func_150A613C
    /* D31F4 150A5D44 8E2C0008 */   lw        $t4, 0x8($s1)
    /* D31F8 150A5D48 1640FFD7 */  bnez       $s2, .L150A5CA8
    /* D31FC 150A5D4C 00000000 */   nop
    /* D3200 150A5D50 46072001 */  sub.s      $f0, $f4, $f7
    /* D3204 150A5D54 460D2041 */  sub.s      $f1, $f4, $f13
    /* D3208 150A5D58 46082881 */  sub.s      $f2, $f5, $f8
    /* D320C 150A5D5C 460E28C1 */  sub.s      $f3, $f5, $f14
    /* D3210 150A5D60 46020882 */  mul.s      $f2, $f1, $f2
    /* D3214 150A5D64 00000000 */  nop
    /* D3218 150A5D68 460018C2 */  mul.s      $f3, $f3, $f0
    /* D321C 150A5D6C 46021836 */  c.ole.s    $f3, $f2
    /* D3220 150A5D70 4501FFCD */  bc1t       .L150A5CA8
    /* D3224 150A5D74 00000000 */   nop
    /* D3228 150A5D78 8E280000 */  lw         $t0, 0x0($s1)
    /* D322C 150A5D7C 8E290004 */  lw         $t1, 0x4($s1)
    /* D3230 150A5D80 E5A40000 */  swc1       $f4, 0x0($t5)
    /* D3234 150A5D84 E5A50004 */  swc1       $f5, 0x4($t5)
    /* D3238 150A5D88 E5A60008 */  swc1       $f6, 0x8($t5)
    /* D323C 150A5D8C ADA8000C */  sw         $t0, 0xC($t5)
    /* D3240 150A5D90 ADB40010 */  sw         $s4, 0x10($t5)
    /* D3244 150A5D94 E5A70014 */  swc1       $f7, 0x14($t5)
    /* D3248 150A5D98 E5A80018 */  swc1       $f8, 0x18($t5)
    /* D324C 150A5D9C E5A9001C */  swc1       $f9, 0x1C($t5)
    /* D3250 150A5DA0 ADA90020 */  sw         $t1, 0x20($t5)
    /* D3254 150A5DA4 ADB50024 */  sw         $s5, 0x24($t5)
    /* D3258 150A5DA8 E5AD0028 */  swc1       $f13, 0x28($t5)
    /* D325C 150A5DAC E5AE002C */  swc1       $f14, 0x2C($t5)
    /* D3260 150A5DB0 E5AF0030 */  swc1       $f15, 0x30($t5)
    /* D3264 150A5DB4 ADAC0034 */  sw         $t4, 0x34($t5)
    /* D3268 150A5DB8 ADAB0038 */  sw         $t3, 0x38($t5)
    /* D326C 150A5DBC 21AD003C */  addi       $t5, $t5, 0x3C /* handwritten instruction */
    /* D3270 150A5DC0 01A7082A */  slt        $at, $t5, $a3
    /* D3274 150A5DC4 5420FFB8 */  bnel       $at, $zero, .L150A5CA8
    /* D3278 150A5DC8 01A02825 */   or        $a1, $t5, $zero
  .L150A5DCC:
    /* D327C 150A5DCC 00A01025 */  or         $v0, $a1, $zero
    /* D3280 150A5DD0 8FBF0000 */  lw         $ra, 0x0($sp)
    /* D3284 150A5DD4 C7B40004 */  lwc1       $f20, 0x4($sp)
    /* D3288 150A5DD8 C7B50008 */  lwc1       $f21, 0x8($sp)
    /* D328C 150A5DDC C7B6000C */  lwc1       $f22, 0xC($sp)
    /* D3290 150A5DE0 C7B70010 */  lwc1       $f23, 0x10($sp)
    /* D3294 150A5DE4 C7B80014 */  lwc1       $f24, 0x14($sp)
    /* D3298 150A5DE8 C7B90018 */  lwc1       $f25, 0x18($sp)
    /* D329C 150A5DEC C7BA001C */  lwc1       $f26, 0x1C($sp)
    /* D32A0 150A5DF0 C7BB0020 */  lwc1       $f27, 0x20($sp)
    /* D32A4 150A5DF4 C7BC0024 */  lwc1       $f28, 0x24($sp)
    /* D32A8 150A5DF8 C7BD0028 */  lwc1       $f29, 0x28($sp)
    /* D32AC 150A5DFC C7BE002C */  lwc1       $f30, 0x2C($sp)
    /* D32B0 150A5E00 C7BF0030 */  lwc1       $f31, 0x30($sp)
    /* D32B4 150A5E04 27BD0038 */  addiu      $sp, $sp, 0x38
    /* D32B8 150A5E08 8FBF0000 */  lw         $ra, 0x0($sp)
    /* D32BC 150A5E0C 8FB00004 */  lw         $s0, 0x4($sp)
    /* D32C0 150A5E10 8FB10008 */  lw         $s1, 0x8($sp)
    /* D32C4 150A5E14 8FB2000C */  lw         $s2, 0xC($sp)
    /* D32C8 150A5E18 8FB30010 */  lw         $s3, 0x10($sp)
    /* D32CC 150A5E1C 8FB40014 */  lw         $s4, 0x14($sp)
    /* D32D0 150A5E20 8FB50018 */  lw         $s5, 0x18($sp)
    /* D32D4 150A5E24 8FB6001C */  lw         $s6, 0x1C($sp)
    /* D32D8 150A5E28 8FB70020 */  lw         $s7, 0x20($sp)
    /* D32DC 150A5E2C 8FBE0024 */  lw         $fp, 0x24($sp)
    /* D32E0 150A5E30 8FBC0028 */  lw         $gp, 0x28($sp)
    /* D32E4 150A5E34 8FBF002C */  lw         $ra, 0x2C($sp)
    /* D32E8 150A5E38 27BD0030 */  addiu      $sp, $sp, 0x30
    /* D32EC 150A5E3C 03E00008 */  jr         $ra
    /* D32F0 150A5E40 00000000 */   nop
endlabel func_150A5B90
