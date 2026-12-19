glabel func_150A7360
    /* D4810 150A7360 27BDFFE0 */  addiu      $sp, $sp, -0x20
    /* D4814 150A7364 AFB00000 */  sw         $s0, 0x0($sp)
    /* D4818 150A7368 AFB10004 */  sw         $s1, 0x4($sp)
    /* D481C 150A736C AFB20008 */  sw         $s2, 0x8($sp)
    /* D4820 150A7370 AFB3000C */  sw         $s3, 0xC($sp)
    /* D4824 150A7374 AFB40010 */  sw         $s4, 0x10($sp)
    /* D4828 150A7378 AFB50014 */  sw         $s5, 0x14($sp)
    /* D482C 150A737C AFB60018 */  sw         $s6, 0x18($sp)
    /* D4830 150A7380 AFB7001C */  sw         $s7, 0x1C($sp)
    /* D4834 150A7384 90F00000 */  lbu        $s0, 0x0($a3)
    /* D4838 150A7388 90F10001 */  lbu        $s1, 0x1($a3)
    /* D483C 150A738C 90F20002 */  lbu        $s2, 0x2($a3)
    /* D4840 150A7390 90F30003 */  lbu        $s3, 0x3($a3)
    /* D4844 150A7394 90F40004 */  lbu        $s4, 0x4($a3)
    /* D4848 150A7398 90F50005 */  lbu        $s5, 0x5($a3)
    /* D484C 150A739C 8FA70030 */  lw         $a3, 0x30($sp)
    /* D4850 150A73A0 8FA90038 */  lw         $t1, 0x38($sp)
    /* D4854 150A73A4 8FAA0034 */  lw         $t2, 0x34($sp)
    /* D4858 150A73A8 3C16800A */  lui        $s6, %hi(D_8009A220)
    /* D485C 150A73AC 26D6A220 */  addiu      $s6, $s6, %lo(D_8009A220)
    /* D4860 150A73B0 8FA80030 */  lw         $t0, 0x30($sp)
    /* D4864 150A73B4 94CD0010 */  lhu        $t5, 0x10($a2)
    /* D4868 150A73B8 000D5903 */  sra        $t3, $t5, 4
    /* D486C 150A73BC 00052900 */  sll        $a1, $a1, 4
    /* D4870 150A73C0 00A42821 */  addu       $a1, $a1, $a0
    /* D4874 150A73C4 44803000 */  mtc1       $zero, $f6
    /* D4878 150A73C8 3C014480 */  lui        $at, (0x44800000 >> 16)
    /* D487C 150A73CC 44818000 */  mtc1       $at, $f16
    /* D4880 150A73D0 24190100 */  addiu      $t9, $zero, 0x100
    /* D4884 150A73D4 24170080 */  addiu      $s7, $zero, 0x80
  .L150A73D8:
    /* D4888 150A73D8 910C0000 */  lbu        $t4, 0x0($t0)
    /* D488C 150A73DC C5440000 */  lwc1       $f4, 0x0($t2)
    /* D4890 150A73E0 018B6022 */  sub        $t4, $t4, $t3 /* handwritten instruction */
    /* D4894 150A73E4 4604303C */  c.lt.s     $f6, $f4
    /* D4898 150A73E8 45000034 */  bc1f       .L150A74BC
    /* D489C 150A73EC 318C00FF */   andi      $t4, $t4, 0xFF
    /* D48A0 150A73F0 29810041 */  slti       $at, $t4, 0x41
    /* D48A4 150A73F4 14200015 */  bnez       $at, .L150A744C
    /* D48A8 150A73F8 29810081 */   slti      $at, $t4, 0x81
    /* D48AC 150A73FC 1420000D */  bnez       $at, .L150A7434
    /* D48B0 150A7400 298100C1 */   slti      $at, $t4, 0xC1
    /* D48B4 150A7404 14200005 */  bnez       $at, .L150A741C
    /* D48B8 150A7408 032C7022 */   sub       $t6, $t9, $t4 /* handwritten instruction */
    /* D48BC 150A740C 000E7080 */  sll        $t6, $t6, 2
    /* D48C0 150A7410 01D67020 */  add        $t6, $t6, $s6 /* handwritten instruction */
    /* D48C4 150A7414 09429D17 */  j          func_150A745C
    /* D48C8 150A7418 C5C80000 */   lwc1      $f8, 0x0($t6)
  .L150A741C:
    /* D48CC 150A741C 218EFF80 */  addi       $t6, $t4, -0x80 /* handwritten instruction */
    /* D48D0 150A7420 000E7080 */  sll        $t6, $t6, 2
    /* D48D4 150A7424 01D67020 */  add        $t6, $t6, $s6 /* handwritten instruction */
    /* D48D8 150A7428 C5C80000 */  lwc1       $f8, 0x0($t6)
    /* D48DC 150A742C 09429D17 */  j          func_150A745C
    /* D48E0 150A7430 46004207 */   neg.s     $f8, $f8
  .L150A7434:
    /* D48E4 150A7434 02EC7022 */  sub        $t6, $s7, $t4 /* handwritten instruction */
    /* D48E8 150A7438 000E7080 */  sll        $t6, $t6, 2
    /* D48EC 150A743C 01D67020 */  add        $t6, $t6, $s6 /* handwritten instruction */
    /* D48F0 150A7440 C5C80000 */  lwc1       $f8, 0x0($t6)
    /* D48F4 150A7444 09429D17 */  j          func_150A745C
    /* D48F8 150A7448 46004207 */   neg.s     $f8, $f8
  .L150A744C:
    /* D48FC 150A744C 000C7080 */  sll        $t6, $t4, 2
    /* D4900 150A7450 01D67020 */  add        $t6, $t6, $s6 /* handwritten instruction */
    /* D4904 150A7454 8DCE0000 */  lw         $t6, 0x0($t6)
    /* D4908 150A7458 448E4000 */  mtc1       $t6, $f8
  glabel func_150A745C
    /* D490C 150A745C 46044282 */  mul.s      $f10, $f8, $f4
    /* D4910 150A7460 460052A4 */  cvt.w.s    $f10, $f10
    /* D4914 150A7464 46104482 */  mul.s      $f18, $f8, $f16
    /* D4918 150A7468 440E5000 */  mfc1       $t6, $f10
    /* D491C 150A746C 460094A4 */  cvt.w.s    $f18, $f18
    /* D4920 150A7470 254A0004 */  addiu      $t2, $t2, 0x4
    /* D4924 150A7474 440F9000 */  mfc1       $t7, $f18
    /* D4928 150A7478 25080001 */  addiu      $t0, $t0, 0x1
    /* D492C 150A747C 01F10018 */  mult       $t7, $s1
    /* D4930 150A7480 0000C012 */  mflo       $t8
    /* D4934 150A7484 0018C283 */  sra        $t8, $t8, 10
    /* D4938 150A7488 0310C020 */  add        $t8, $t8, $s0 /* handwritten instruction */
    /* D493C 150A748C A098000C */  sb         $t8, 0xC($a0)
    /* D4940 150A7490 01F30018 */  mult       $t7, $s3
    /* D4944 150A7494 0000C012 */  mflo       $t8
    /* D4948 150A7498 0018C283 */  sra        $t8, $t8, 10
    /* D494C 150A749C 0312C020 */  add        $t8, $t8, $s2 /* handwritten instruction */
    /* D4950 150A74A0 A098000D */  sb         $t8, 0xD($a0)
    /* D4954 150A74A4 01F50018 */  mult       $t7, $s5
    /* D4958 150A74A8 0000C012 */  mflo       $t8
    /* D495C 150A74AC 0018C283 */  sra        $t8, $t8, 10
    /* D4960 150A74B0 0314C020 */  add        $t8, $t8, $s4 /* handwritten instruction */
    /* D4964 150A74B4 09429D33 */  j          func_150A74CC
    /* D4968 150A74B8 A098000E */   sb        $t8, 0xE($a0)
  .L150A74BC:
    /* D496C 150A74BC A090000C */  sb         $s0, 0xC($a0)
    /* D4970 150A74C0 01C07024 */  and        $t6, $t6, $zero
    /* D4974 150A74C4 A092000D */  sb         $s2, 0xD($a0)
    /* D4978 150A74C8 A094000E */  sb         $s4, 0xE($a0)
  glabel func_150A74CC
    /* D497C 150A74CC 85380002 */  lh         $t8, 0x2($t1)
    /* D4980 150A74D0 030EC020 */  add        $t8, $t8, $t6 /* handwritten instruction */
    /* D4984 150A74D4 A4980002 */  sh         $t8, 0x2($a0)
    /* D4988 150A74D8 24840010 */  addiu      $a0, $a0, 0x10
    /* D498C 150A74DC 14A4FFBE */  bne        $a1, $a0, .L150A73D8
    /* D4990 150A74E0 25290010 */   addiu     $t1, $t1, 0x10
    /* D4994 150A74E4 80C80012 */  lb         $t0, 0x12($a2)
    /* D4998 150A74E8 010D4020 */  add        $t0, $t0, $t5 /* handwritten instruction */
    /* D499C 150A74EC 31080FFF */  andi       $t0, $t0, 0xFFF
    /* D49A0 150A74F0 A4C80010 */  sh         $t0, 0x10($a2)
    /* D49A4 150A74F4 27BD0020 */  addiu      $sp, $sp, 0x20
    /* D49A8 150A74F8 8FB0FFE0 */  lw         $s0, -0x20($sp)
    /* D49AC 150A74FC 8FB1FFE4 */  lw         $s1, -0x1C($sp)
    /* D49B0 150A7500 8FB2FFE8 */  lw         $s2, -0x18($sp)
    /* D49B4 150A7504 8FB3FFEC */  lw         $s3, -0x14($sp)
    /* D49B8 150A7508 8FB4FFF0 */  lw         $s4, -0x10($sp)
    /* D49BC 150A750C 8FB5FFF4 */  lw         $s5, -0xC($sp)
    /* D49C0 150A7510 8FB6FFF8 */  lw         $s6, -0x8($sp)
    /* D49C4 150A7514 03E00008 */  jr         $ra
    /* D49C8 150A7518 8FB7FFFC */   lw        $s7, -0x4($sp)
endlabel func_150A7360
