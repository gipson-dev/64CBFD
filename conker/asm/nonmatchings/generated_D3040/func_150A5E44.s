glabel func_150A5E44
    /* D32F4 150A5E44 27BDFFD0 */  addiu      $sp, $sp, -0x30
    /* D32F8 150A5E48 AFBF0000 */  sw         $ra, 0x0($sp)
    /* D32FC 150A5E4C AFB00004 */  sw         $s0, 0x4($sp)
    /* D3300 150A5E50 AFB10008 */  sw         $s1, 0x8($sp)
    /* D3304 150A5E54 AFB2000C */  sw         $s2, 0xC($sp)
    /* D3308 150A5E58 AFB30010 */  sw         $s3, 0x10($sp)
    /* D330C 150A5E5C AFB40014 */  sw         $s4, 0x14($sp)
    /* D3310 150A5E60 AFB50018 */  sw         $s5, 0x18($sp)
    /* D3314 150A5E64 AFB6001C */  sw         $s6, 0x1C($sp)
    /* D3318 150A5E68 AFB70020 */  sw         $s7, 0x20($sp)
    /* D331C 150A5E6C AFBE0024 */  sw         $fp, 0x24($sp)
    /* D3320 150A5E70 AFBC0028 */  sw         $gp, 0x28($sp)
    /* D3324 150A5E74 AFBF002C */  sw         $ra, 0x2C($sp)
    /* D3328 150A5E78 27BDFFC8 */  addiu      $sp, $sp, -0x38
    /* D332C 150A5E7C AFBF0000 */  sw         $ra, 0x0($sp)
    /* D3330 150A5E80 E7B40004 */  swc1       $f20, 0x4($sp)
    /* D3334 150A5E84 E7B50008 */  swc1       $f21, 0x8($sp)
    /* D3338 150A5E88 E7B6000C */  swc1       $f22, 0xC($sp)
    /* D333C 150A5E8C E7B70010 */  swc1       $f23, 0x10($sp)
    /* D3340 150A5E90 E7B80014 */  swc1       $f24, 0x14($sp)
    /* D3344 150A5E94 E7B90018 */  swc1       $f25, 0x18($sp)
    /* D3348 150A5E98 E7BA001C */  swc1       $f26, 0x1C($sp)
    /* D334C 150A5E9C E7BB0020 */  swc1       $f27, 0x20($sp)
    /* D3350 150A5EA0 E7BC0024 */  swc1       $f28, 0x24($sp)
    /* D3354 150A5EA4 E7BD0028 */  swc1       $f29, 0x28($sp)
    /* D3358 150A5EA8 E7BE002C */  swc1       $f30, 0x2C($sp)
    /* D335C 150A5EAC E7BF0030 */  swc1       $f31, 0x30($sp)
    /* D3360 150A5EB0 3C01800D */  lui        $at, %hi(D_800D3680)
    /* D3364 150A5EB4 C4303680 */  lwc1       $f16, %lo(D_800D3680)($at)
    /* D3368 150A5EB8 3C01800D */  lui        $at, %hi(D_800D3680 + 0x4)
    /* D336C 150A5EBC C4313684 */  lwc1       $f17, %lo(D_800D3680 + 0x4)($at)
    /* D3370 150A5EC0 3C01800D */  lui        $at, %hi(D_800D368C)
    /* D3374 150A5EC4 C432368C */  lwc1       $f18, %lo(D_800D368C)($at)
    /* D3378 150A5EC8 3C01800D */  lui        $at, %hi(D_800D3688)
    /* D337C 150A5ECC C4333688 */  lwc1       $f19, %lo(D_800D3688)($at)
    /* D3380 150A5ED0 C4D40000 */  lwc1       $f20, 0x0($a2)
    /* D3384 150A5ED4 C4D50004 */  lwc1       $f21, 0x4($a2)
    /* D3388 150A5ED8 C4D60008 */  lwc1       $f22, 0x8($a2)
    /* D338C 150A5EDC C4D70010 */  lwc1       $f23, 0x10($a2)
    /* D3390 150A5EE0 C4D80014 */  lwc1       $f24, 0x14($a2)
    /* D3394 150A5EE4 C4D90018 */  lwc1       $f25, 0x18($a2)
    /* D3398 150A5EE8 C4DA0020 */  lwc1       $f26, 0x20($a2)
    /* D339C 150A5EEC C4DB0024 */  lwc1       $f27, 0x24($a2)
    /* D33A0 150A5EF0 C4DC0028 */  lwc1       $f28, 0x28($a2)
    /* D33A4 150A5EF4 C4DD0030 */  lwc1       $f29, 0x30($a2)
    /* D33A8 150A5EF8 C4DE0034 */  lwc1       $f30, 0x34($a2)
    /* D33AC 150A5EFC C4DF0038 */  lwc1       $f31, 0x38($a2)
    /* D33B0 150A5F00 3C0A800D */  lui        $t2, %hi(D_800D3690)
    /* D33B4 150A5F04 8D4A3690 */  lw         $t2, %lo(D_800D3690)($t2)
    /* D33B8 150A5F08 3C18800E */  lui        $t8, %hi(D_800DF0E4)
    /* D33BC 150A5F0C 8F18F0E4 */  lw         $t8, %lo(D_800DF0E4)($t8)
    /* D33C0 150A5F10 3C0F800E */  lui        $t7, %hi(D_800DBEF8)
    /* D33C4 150A5F14 8DEFBEF8 */  lw         $t7, %lo(D_800DBEF8)($t7)
    /* D33C8 150A5F18 0018C040 */  sll        $t8, $t8, 1
    /* D33CC 150A5F1C 0304C021 */  addu       $t8, $t8, $a0
    /* D33D0 150A5F20 3C10800E */  lui        $s0, %hi(D_800DBE40)
    /* D33D4 150A5F24 8E10BE40 */  lw         $s0, %lo(D_800DBE40)($s0)
    /* D33D8 150A5F28 3C13800E */  lui        $s3, %hi(D_800DF0E8)
    /* D33DC 150A5F2C 8E73F0E8 */  lw         $s3, %lo(D_800DF0E8)($s3)
    /* D33E0 150A5F30 3C1E800E */  lui        $fp, %hi(D_800DF0F0)
    /* D33E4 150A5F34 8FDEF0F0 */  lw         $fp, %lo(D_800DF0F0)($fp)
    /* D33E8 150A5F38 3C17800E */  lui        $s7, %hi(D_800DF0EC)
    /* D33EC 150A5F3C 8EF7F0EC */  lw         $s7, %lo(D_800DF0EC)($s7)
    /* D33F0 150A5F40 3C16800E */  lui        $s6, %hi(D_800DF0F4)
    /* D33F4 150A5F44 8ED6F0F4 */  lw         $s6, %lo(D_800DF0F4)($s6)
  .L150A5F48:
    /* D33F8 150A5F48 94880000 */  lhu        $t0, 0x0($a0)
    /* D33FC 150A5F4C 24840002 */  addiu      $a0, $a0, 0x2
    /* D3400 150A5F50 240900A0 */  addiu      $t1, $zero, 0xA0
    /* D3404 150A5F54 01090018 */  mult       $t0, $t1
    /* D3408 150A5F58 00084080 */  sll        $t0, $t0, 2
    /* D340C 150A5F5C 01E8E021 */  addu       $gp, $t7, $t0
    /* D3410 150A5F60 8F9C0000 */  lw         $gp, 0x0($gp)
    /* D3414 150A5F64 00004012 */  mflo       $t0
    /* D3418 150A5F68 3C09800E */  lui        $t1, %hi(D_800DBEF4)
    /* D341C 150A5F6C 8D29BEF4 */  lw         $t1, %lo(D_800DBEF4)($t1)
    /* D3420 150A5F70 01094020 */  add        $t0, $t0, $t1 /* handwritten instruction */
    /* D3424 150A5F74 950E0058 */  lhu        $t6, 0x58($t0)
    /* D3428 150A5F78 95190056 */  lhu        $t9, 0x56($t0)
    /* D342C 150A5F7C 032EC821 */  addu       $t9, $t9, $t6
  .L150A5F80:
    /* D3430 150A5F80 094297E9 */  j          func_150A5FA4
    /* D3434 150A5F84 00000000 */   nop
  .L150A5F88:
    /* D3438 150A5F88 25CE0001 */  addiu      $t6, $t6, 0x1
    /* D343C 150A5F8C 15D9FFFC */  bne        $t6, $t9, .L150A5F80
    /* D3440 150A5F90 00000000 */   nop
    /* D3444 150A5F94 1498FFEC */  bne        $a0, $t8, .L150A5F48
    /* D3448 150A5F98 00000000 */   nop
    /* D344C 150A5F9C 09429831 */  j          func_150A60C4
    /* D3450 150A5FA0 00000000 */   nop
  glabel func_150A5FA4
    /* D3454 150A5FA4 000E40C0 */  sll        $t0, $t6, 3
    /* D3458 150A5FA8 01104021 */  addu       $t0, $t0, $s0
    /* D345C 150A5FAC 85090000 */  lh         $t1, 0x0($t0)
    /* D3460 150A5FB0 02E9082A */  slt        $at, $s7, $t1
    /* D3464 150A5FB4 1420FFF4 */  bnez       $at, .L150A5F88
    /* D3468 150A5FB8 85090002 */   lh        $t1, 0x2($t0)
    /* D346C 150A5FBC 02C9082A */  slt        $at, $s6, $t1
    /* D3470 150A5FC0 1420FFF1 */  bnez       $at, .L150A5F88
    /* D3474 150A5FC4 85090004 */   lh        $t1, 0x4($t0)
    /* D3478 150A5FC8 0133082A */  slt        $at, $t1, $s3
    /* D347C 150A5FCC 1420FFEE */  bnez       $at, .L150A5F88
    /* D3480 150A5FD0 85090006 */   lh        $t1, 0x6($t0)
    /* D3484 150A5FD4 013E082A */  slt        $at, $t1, $fp
    /* D3488 150A5FD8 1420FFEB */  bnez       $at, .L150A5F88
    /* D348C 150A5FDC 00A06825 */   or        $t5, $a1, $zero
    /* D3490 150A5FE0 000E8880 */  sll        $s1, $t6, 2
    /* D3494 150A5FE4 000E60C0 */  sll        $t4, $t6, 3
    /* D3498 150A5FE8 022C8820 */  add        $s1, $s1, $t4 /* handwritten instruction */
    /* D349C 150A5FEC 022A8820 */  add        $s1, $s1, $t2 /* handwritten instruction */
    /* D34A0 150A5FF0 241200FF */  addiu      $s2, $zero, 0xFF
    /* D34A4 150A5FF4 8E2C0000 */  lw         $t4, 0x0($s1)
    /* D34A8 150A5FF8 0D42984F */  jal        func_150A613C
    /* D34AC 150A5FFC 019C6021 */   addu      $t4, $t4, $gp
    /* D34B0 150A6000 46006906 */  mov.s      $f4, $f13
    /* D34B4 150A6004 0160A025 */  or         $s4, $t3, $zero
    /* D34B8 150A6008 46007146 */  mov.s      $f5, $f14
    /* D34BC 150A600C 46007986 */  mov.s      $f6, $f15
    /* D34C0 150A6010 8E2C0004 */  lw         $t4, 0x4($s1)
    /* D34C4 150A6014 0D42984F */  jal        func_150A613C
    /* D34C8 150A6018 019C6021 */   addu      $t4, $t4, $gp
    /* D34CC 150A601C 0160A825 */  or         $s5, $t3, $zero
    /* D34D0 150A6020 460069C6 */  mov.s      $f7, $f13
    /* D34D4 150A6024 46007206 */  mov.s      $f8, $f14
    /* D34D8 150A6028 46007A46 */  mov.s      $f9, $f15
    /* D34DC 150A602C 8E2C0008 */  lw         $t4, 0x8($s1)
    /* D34E0 150A6030 0D42984F */  jal        func_150A613C
    /* D34E4 150A6034 019C6021 */   addu      $t4, $t4, $gp
    /* D34E8 150A6038 1640FFD3 */  bnez       $s2, .L150A5F88
    /* D34EC 150A603C 00000000 */   nop
    /* D34F0 150A6040 46072001 */  sub.s      $f0, $f4, $f7
    /* D34F4 150A6044 460D2041 */  sub.s      $f1, $f4, $f13
    /* D34F8 150A6048 46082881 */  sub.s      $f2, $f5, $f8
    /* D34FC 150A604C 460E28C1 */  sub.s      $f3, $f5, $f14
    /* D3500 150A6050 46020882 */  mul.s      $f2, $f1, $f2
    /* D3504 150A6054 00000000 */  nop
    /* D3508 150A6058 460018C2 */  mul.s      $f3, $f3, $f0
    /* D350C 150A605C 46021836 */  c.ole.s    $f3, $f2
    /* D3510 150A6060 4501FFC9 */  bc1t       .L150A5F88
    /* D3514 150A6064 00000000 */   nop
    /* D3518 150A6068 8E280000 */  lw         $t0, 0x0($s1)
    /* D351C 150A606C 011C4021 */  addu       $t0, $t0, $gp
    /* D3520 150A6070 8E290004 */  lw         $t1, 0x4($s1)
    /* D3524 150A6074 013C4821 */  addu       $t1, $t1, $gp
    /* D3528 150A6078 E5A40000 */  swc1       $f4, 0x0($t5)
    /* D352C 150A607C E5A50004 */  swc1       $f5, 0x4($t5)
    /* D3530 150A6080 E5A60008 */  swc1       $f6, 0x8($t5)
    /* D3534 150A6084 ADA8000C */  sw         $t0, 0xC($t5)
    /* D3538 150A6088 ADB40010 */  sw         $s4, 0x10($t5)
    /* D353C 150A608C E5A70014 */  swc1       $f7, 0x14($t5)
    /* D3540 150A6090 E5A80018 */  swc1       $f8, 0x18($t5)
    /* D3544 150A6094 E5A9001C */  swc1       $f9, 0x1C($t5)
    /* D3548 150A6098 ADA90020 */  sw         $t1, 0x20($t5)
    /* D354C 150A609C ADB50024 */  sw         $s5, 0x24($t5)
    /* D3550 150A60A0 E5AD0028 */  swc1       $f13, 0x28($t5)
    /* D3554 150A60A4 E5AE002C */  swc1       $f14, 0x2C($t5)
    /* D3558 150A60A8 E5AF0030 */  swc1       $f15, 0x30($t5)
    /* D355C 150A60AC ADAC0034 */  sw         $t4, 0x34($t5)
    /* D3560 150A60B0 ADAB0038 */  sw         $t3, 0x38($t5)
    /* D3564 150A60B4 21AD003C */  addi       $t5, $t5, 0x3C /* handwritten instruction */
    /* D3568 150A60B8 01A7082A */  slt        $at, $t5, $a3
    /* D356C 150A60BC 5420FFB2 */  bnel       $at, $zero, .L150A5F88
    /* D3570 150A60C0 01A02825 */   or        $a1, $t5, $zero
  glabel func_150A60C4
    /* D3574 150A60C4 00A01025 */  or         $v0, $a1, $zero
    /* D3578 150A60C8 8FBF0000 */  lw         $ra, 0x0($sp)
    /* D357C 150A60CC C7B40004 */  lwc1       $f20, 0x4($sp)
    /* D3580 150A60D0 C7B50008 */  lwc1       $f21, 0x8($sp)
    /* D3584 150A60D4 C7B6000C */  lwc1       $f22, 0xC($sp)
    /* D3588 150A60D8 C7B70010 */  lwc1       $f23, 0x10($sp)
    /* D358C 150A60DC C7B80014 */  lwc1       $f24, 0x14($sp)
    /* D3590 150A60E0 C7B90018 */  lwc1       $f25, 0x18($sp)
    /* D3594 150A60E4 C7BA001C */  lwc1       $f26, 0x1C($sp)
    /* D3598 150A60E8 C7BB0020 */  lwc1       $f27, 0x20($sp)
    /* D359C 150A60EC C7BC0024 */  lwc1       $f28, 0x24($sp)
    /* D35A0 150A60F0 C7BD0028 */  lwc1       $f29, 0x28($sp)
    /* D35A4 150A60F4 C7BE002C */  lwc1       $f30, 0x2C($sp)
    /* D35A8 150A60F8 C7BF0030 */  lwc1       $f31, 0x30($sp)
    /* D35AC 150A60FC 27BD0038 */  addiu      $sp, $sp, 0x38
    /* D35B0 150A6100 8FBF0000 */  lw         $ra, 0x0($sp)
    /* D35B4 150A6104 8FB00004 */  lw         $s0, 0x4($sp)
    /* D35B8 150A6108 8FB10008 */  lw         $s1, 0x8($sp)
    /* D35BC 150A610C 8FB2000C */  lw         $s2, 0xC($sp)
    /* D35C0 150A6110 8FB30010 */  lw         $s3, 0x10($sp)
    /* D35C4 150A6114 8FB40014 */  lw         $s4, 0x14($sp)
    /* D35C8 150A6118 8FB50018 */  lw         $s5, 0x18($sp)
    /* D35CC 150A611C 8FB6001C */  lw         $s6, 0x1C($sp)
    /* D35D0 150A6120 8FB70020 */  lw         $s7, 0x20($sp)
    /* D35D4 150A6124 8FBE0024 */  lw         $fp, 0x24($sp)
    /* D35D8 150A6128 8FBC0028 */  lw         $gp, 0x28($sp)
    /* D35DC 150A612C 8FBF002C */  lw         $ra, 0x2C($sp)
    /* D35E0 150A6130 27BD0030 */  addiu      $sp, $sp, 0x30
    /* D35E4 150A6134 03E00008 */  jr         $ra
    /* D35E8 150A6138 00000000 */   nop
endlabel func_150A5E44
