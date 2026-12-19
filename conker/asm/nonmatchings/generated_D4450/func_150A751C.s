glabel func_150A751C
    /* D49CC 150A751C 27BDFFE0 */  addiu      $sp, $sp, -0x20
    /* D49D0 150A7520 AFB00000 */  sw         $s0, 0x0($sp)
    /* D49D4 150A7524 AFB10004 */  sw         $s1, 0x4($sp)
    /* D49D8 150A7528 AFB20008 */  sw         $s2, 0x8($sp)
    /* D49DC 150A752C AFB3000C */  sw         $s3, 0xC($sp)
    /* D49E0 150A7530 AFB40010 */  sw         $s4, 0x10($sp)
    /* D49E4 150A7534 AFB50014 */  sw         $s5, 0x14($sp)
    /* D49E8 150A7538 AFB60018 */  sw         $s6, 0x18($sp)
    /* D49EC 150A753C AFB7001C */  sw         $s7, 0x1C($sp)
    /* D49F0 150A7540 2410007F */  addiu      $s0, $zero, 0x7F
    /* D49F4 150A7544 00E0A025 */  or         $s4, $a3, $zero
    /* D49F8 150A7548 8FA70030 */  lw         $a3, 0x30($sp)
    /* D49FC 150A754C 8FA90038 */  lw         $t1, 0x38($sp)
    /* D4A00 150A7550 8FAA0034 */  lw         $t2, 0x34($sp)
    /* D4A04 150A7554 3C16800A */  lui        $s6, %hi(D_8009A220)
    /* D4A08 150A7558 26D6A220 */  addiu      $s6, $s6, %lo(D_8009A220)
    /* D4A0C 150A755C 8FA80030 */  lw         $t0, 0x30($sp)
    /* D4A10 150A7560 94CD0010 */  lhu        $t5, 0x10($a2)
    /* D4A14 150A7564 000D5903 */  sra        $t3, $t5, 4
    /* D4A18 150A7568 00052900 */  sll        $a1, $a1, 4
    /* D4A1C 150A756C 00A42821 */  addu       $a1, $a1, $a0
    /* D4A20 150A7570 44803000 */  mtc1       $zero, $f6
    /* D4A24 150A7574 3C014480 */  lui        $at, (0x44800000 >> 16)
    /* D4A28 150A7578 44818000 */  mtc1       $at, $f16
    /* D4A2C 150A757C 24190100 */  addiu      $t9, $zero, 0x100
    /* D4A30 150A7580 24170080 */  addiu      $s7, $zero, 0x80
    /* D4A34 150A7584 3C0142FE */  lui        $at, (0x42FE0000 >> 16)
    /* D4A38 150A7588 44810000 */  mtc1       $at, $f0
    /* D4A3C 150A758C 3C014280 */  lui        $at, (0x42800000 >> 16)
    /* D4A40 150A7590 44810800 */  mtc1       $at, $f1
    /* D4A44 150A7594 2415FFC0 */  addiu      $s5, $zero, -0x40
  .L150A7598:
    /* D4A48 150A7598 910C0000 */  lbu        $t4, 0x0($t0)
    /* D4A4C 150A759C C5440000 */  lwc1       $f4, 0x0($t2)
    /* D4A50 150A75A0 018B6022 */  sub        $t4, $t4, $t3 /* handwritten instruction */
    /* D4A54 150A75A4 4604303C */  c.lt.s     $f6, $f4
    /* D4A58 150A75A8 45000038 */  bc1f       .L150A768C
    /* D4A5C 150A75AC 3C02150A */   lui       $v0, %hi(D_150A75BC)
    /* D4A60 150A75B0 244275BC */  addiu      $v0, $v0, %lo(D_150A75BC)
    /* D4A64 150A75B4 09429DBC */  j          func_150A76F0
    /* D4A68 150A75B8 00000000 */   nop
  glabel D_150A75BC
    /* D4A6C 150A75BC 46044282 */  mul.s      $f10, $f8, $f4
    /* D4A70 150A75C0 460052A4 */  cvt.w.s    $f10, $f10
    /* D4A74 150A75C4 46104482 */  mul.s      $f18, $f8, $f16
    /* D4A78 150A75C8 440E5000 */  mfc1       $t6, $f10
    /* D4A7C 150A75CC 460094A4 */  cvt.w.s    $f18, $f18
    /* D4A80 150A75D0 254A0004 */  addiu      $t2, $t2, 0x4
    /* D4A84 150A75D4 440F9000 */  mfc1       $t7, $f18
    /* D4A88 150A75D8 25080001 */  addiu      $t0, $t0, 0x1
    /* D4A8C 150A75DC 01956020 */  add        $t4, $t4, $s5 /* handwritten instruction */
    /* D4A90 150A75E0 3C02150A */  lui        $v0, %hi(D_150A75F0)
    /* D4A94 150A75E4 244275F0 */  addiu      $v0, $v0, %lo(D_150A75F0)
    /* D4A98 150A75E8 09429DBC */  j          func_150A76F0
    /* D4A9C 150A75EC 00000000 */   nop
  glabel D_150A75F0
    /* D4AA0 150A75F0 46014202 */  mul.s      $f8, $f8, $f1
    /* D4AA4 150A75F4 46004224 */  cvt.w.s    $f8, $f8
    /* D4AA8 150A75F8 440C4000 */  mfc1       $t4, $f8
    /* D4AAC 150A75FC 3C02150A */  lui        $v0, %hi(D_150A760C)
    /* D4AB0 150A7600 2442760C */  addiu      $v0, $v0, %lo(D_150A760C)
    /* D4AB4 150A7604 09429DBC */  j          func_150A76F0
    /* D4AB8 150A7608 00000000 */   nop
  glabel D_150A760C
    /* D4ABC 150A760C 460041C2 */  mul.s      $f7, $f8, $f0
    /* D4AC0 150A7610 01956020 */  add        $t4, $t4, $s5 /* handwritten instruction */
    /* D4AC4 150A7614 3C02150A */  lui        $v0, %hi(D_150A7624)
    /* D4AC8 150A7618 24427624 */  addiu      $v0, $v0, %lo(D_150A7624)
    /* D4ACC 150A761C 09429DBC */  j          func_150A76F0
    /* D4AD0 150A7620 00000000 */   nop
  glabel D_150A7624
    /* D4AD4 150A7624 46004242 */  mul.s      $f9, $f8, $f0
    /* D4AD8 150A7628 928C0000 */  lbu        $t4, 0x0($s4)
    /* D4ADC 150A762C 3C02150A */  lui        $v0, %hi(D_150A763C)
    /* D4AE0 150A7630 2442763C */  addiu      $v0, $v0, %lo(D_150A763C)
    /* D4AE4 150A7634 09429DBC */  j          func_150A76F0
    /* D4AE8 150A7638 00000000 */   nop
  glabel D_150A763C
    /* D4AEC 150A763C 460040C6 */  mov.s      $f3, $f8
    /* D4AF0 150A7640 01956020 */  add        $t4, $t4, $s5 /* handwritten instruction */
    /* D4AF4 150A7644 3C02150A */  lui        $v0, %hi(D_150A7654)
    /* D4AF8 150A7648 24427654 */  addiu      $v0, $v0, %lo(D_150A7654)
    /* D4AFC 150A764C 09429DBC */  j          func_150A76F0
    /* D4B00 150A7650 00000000 */   nop
  glabel D_150A7654
    /* D4B04 150A7654 46084942 */  mul.s      $f5, $f9, $f8
    /* D4B08 150A7658 00000000 */  nop
    /* D4B0C 150A765C 46034A42 */  mul.s      $f9, $f9, $f3
    /* D4B10 150A7660 46002964 */  cvt.w.s    $f5, $f5
    /* D4B14 150A7664 44112800 */  mfc1       $s1, $f5
    /* D4B18 150A7668 460039E4 */  cvt.w.s    $f7, $f7
    /* D4B1C 150A766C 44123800 */  mfc1       $s2, $f7
    /* D4B20 150A7670 46004A64 */  cvt.w.s    $f9, $f9
    /* D4B24 150A7674 44134800 */  mfc1       $s3, $f9
    /* D4B28 150A7678 A091000C */  sb         $s1, 0xC($a0)
    /* D4B2C 150A767C A092000D */  sb         $s2, 0xD($a0)
    /* D4B30 150A7680 A093000E */  sb         $s3, 0xE($a0)
    /* D4B34 150A7684 09429DA7 */  j          func_150A769C
    /* D4B38 150A7688 00000000 */   nop
  .L150A768C:
    /* D4B3C 150A768C A080000C */  sb         $zero, 0xC($a0)
    /* D4B40 150A7690 01C07024 */  and        $t6, $t6, $zero
    /* D4B44 150A7694 A090000D */  sb         $s0, 0xD($a0)
    /* D4B48 150A7698 A080000E */  sb         $zero, 0xE($a0)
  glabel func_150A769C
    /* D4B4C 150A769C 85380002 */  lh         $t8, 0x2($t1)
    /* D4B50 150A76A0 030EC020 */  add        $t8, $t8, $t6 /* handwritten instruction */
    /* D4B54 150A76A4 A4980002 */  sh         $t8, 0x2($a0)
    /* D4B58 150A76A8 24840010 */  addiu      $a0, $a0, 0x10
    /* D4B5C 150A76AC 26940001 */  addiu      $s4, $s4, 0x1
    /* D4B60 150A76B0 14A4FFB9 */  bne        $a1, $a0, .L150A7598
    /* D4B64 150A76B4 25290010 */   addiu     $t1, $t1, 0x10
    /* D4B68 150A76B8 80C80012 */  lb         $t0, 0x12($a2)
    /* D4B6C 150A76BC 010D4020 */  add        $t0, $t0, $t5 /* handwritten instruction */
    /* D4B70 150A76C0 31080FFF */  andi       $t0, $t0, 0xFFF
    /* D4B74 150A76C4 A4C80010 */  sh         $t0, 0x10($a2)
    /* D4B78 150A76C8 27BD0020 */  addiu      $sp, $sp, 0x20
    /* D4B7C 150A76CC 8FB0FFE0 */  lw         $s0, -0x20($sp)
    /* D4B80 150A76D0 8FB1FFE4 */  lw         $s1, -0x1C($sp)
    /* D4B84 150A76D4 8FB2FFE8 */  lw         $s2, -0x18($sp)
    /* D4B88 150A76D8 8FB3FFEC */  lw         $s3, -0x14($sp)
    /* D4B8C 150A76DC 8FB4FFF0 */  lw         $s4, -0x10($sp)
    /* D4B90 150A76E0 8FB5FFF4 */  lw         $s5, -0xC($sp)
    /* D4B94 150A76E4 8FB6FFF8 */  lw         $s6, -0x8($sp)
    /* D4B98 150A76E8 03E00008 */  jr         $ra
    /* D4B9C 150A76EC 8FB7FFFC */   lw        $s7, -0x4($sp)
endlabel func_150A751C
