glabel func_150A71C8
    /* D4678 150A71C8 27BDFFE0 */  addiu      $sp, $sp, -0x20
    /* D467C 150A71CC AFB00000 */  sw         $s0, 0x0($sp)
    /* D4680 150A71D0 AFB10004 */  sw         $s1, 0x4($sp)
    /* D4684 150A71D4 AFB20008 */  sw         $s2, 0x8($sp)
    /* D4688 150A71D8 AFB3000C */  sw         $s3, 0xC($sp)
    /* D468C 150A71DC AFB40010 */  sw         $s4, 0x10($sp)
    /* D4690 150A71E0 AFB50014 */  sw         $s5, 0x14($sp)
    /* D4694 150A71E4 AFB60018 */  sw         $s6, 0x18($sp)
    /* D4698 150A71E8 AFB7001C */  sw         $s7, 0x1C($sp)
    /* D469C 150A71EC 90F00000 */  lbu        $s0, 0x0($a3)
    /* D46A0 150A71F0 90F10001 */  lbu        $s1, 0x1($a3)
    /* D46A4 150A71F4 90F20002 */  lbu        $s2, 0x2($a3)
    /* D46A8 150A71F8 90F30003 */  lbu        $s3, 0x3($a3)
    /* D46AC 150A71FC 90F40004 */  lbu        $s4, 0x4($a3)
    /* D46B0 150A7200 90F50005 */  lbu        $s5, 0x5($a3)
    /* D46B4 150A7204 8FA90034 */  lw         $t1, 0x34($sp)
    /* D46B8 150A7208 3C16800A */  lui        $s6, %hi(D_8009A220)
    /* D46BC 150A720C 26D6A220 */  addiu      $s6, $s6, %lo(D_8009A220)
    /* D46C0 150A7210 C4D30004 */  lwc1       $f19, 0x4($a2)
    /* D46C4 150A7214 8FA80030 */  lw         $t0, 0x30($sp)
    /* D46C8 150A7218 94CD0010 */  lhu        $t5, 0x10($a2)
    /* D46CC 150A721C 000D5903 */  sra        $t3, $t5, 4
    /* D46D0 150A7220 00052900 */  sll        $a1, $a1, 4
    /* D46D4 150A7224 00A42821 */  addu       $a1, $a1, $a0
    /* D46D8 150A7228 44803000 */  mtc1       $zero, $f6
    /* D46DC 150A722C 3C014480 */  lui        $at, (0x44800000 >> 16)
    /* D46E0 150A7230 44818000 */  mtc1       $at, $f16
    /* D46E4 150A7234 24190100 */  addiu      $t9, $zero, 0x100
    /* D46E8 150A7238 24170080 */  addiu      $s7, $zero, 0x80
  .L150A723C:
    /* D46EC 150A723C 910C0000 */  lbu        $t4, 0x0($t0)
    /* D46F0 150A7240 018B6022 */  sub        $t4, $t4, $t3 /* handwritten instruction */
    /* D46F4 150A7244 318C00FF */  andi       $t4, $t4, 0xFF
    /* D46F8 150A7248 29810041 */  slti       $at, $t4, 0x41
    /* D46FC 150A724C 14200015 */  bnez       $at, .L150A72A4
    /* D4700 150A7250 29810081 */   slti      $at, $t4, 0x81
    /* D4704 150A7254 1420000D */  bnez       $at, .L150A728C
    /* D4708 150A7258 298100C1 */   slti      $at, $t4, 0xC1
    /* D470C 150A725C 14200005 */  bnez       $at, .L150A7274
    /* D4710 150A7260 032C7022 */   sub       $t6, $t9, $t4 /* handwritten instruction */
    /* D4714 150A7264 000E7080 */  sll        $t6, $t6, 2
    /* D4718 150A7268 01D67020 */  add        $t6, $t6, $s6 /* handwritten instruction */
    /* D471C 150A726C 09429CAD */  j          func_150A72B4
    /* D4720 150A7270 C5C80000 */   lwc1      $f8, 0x0($t6)
  .L150A7274:
    /* D4724 150A7274 218EFF80 */  addi       $t6, $t4, -0x80 /* handwritten instruction */
    /* D4728 150A7278 000E7080 */  sll        $t6, $t6, 2
    /* D472C 150A727C 01D67020 */  add        $t6, $t6, $s6 /* handwritten instruction */
    /* D4730 150A7280 C5C80000 */  lwc1       $f8, 0x0($t6)
    /* D4734 150A7284 09429CAD */  j          func_150A72B4
    /* D4738 150A7288 46004207 */   neg.s     $f8, $f8
  .L150A728C:
    /* D473C 150A728C 02EC7022 */  sub        $t6, $s7, $t4 /* handwritten instruction */
    /* D4740 150A7290 000E7080 */  sll        $t6, $t6, 2
    /* D4744 150A7294 01D67020 */  add        $t6, $t6, $s6 /* handwritten instruction */
    /* D4748 150A7298 C5C80000 */  lwc1       $f8, 0x0($t6)
    /* D474C 150A729C 09429CAD */  j          func_150A72B4
    /* D4750 150A72A0 46004207 */   neg.s     $f8, $f8
  .L150A72A4:
    /* D4754 150A72A4 000C7080 */  sll        $t6, $t4, 2
    /* D4758 150A72A8 01D67020 */  add        $t6, $t6, $s6 /* handwritten instruction */
    /* D475C 150A72AC 8DCE0000 */  lw         $t6, 0x0($t6)
    /* D4760 150A72B0 448E4000 */  mtc1       $t6, $f8
  glabel func_150A72B4
    /* D4764 150A72B4 46134282 */  mul.s      $f10, $f8, $f19
    /* D4768 150A72B8 460052A4 */  cvt.w.s    $f10, $f10
    /* D476C 150A72BC 46104482 */  mul.s      $f18, $f8, $f16
    /* D4770 150A72C0 440E5000 */  mfc1       $t6, $f10
    /* D4774 150A72C4 460094A4 */  cvt.w.s    $f18, $f18
    /* D4778 150A72C8 254A0004 */  addiu      $t2, $t2, 0x4
    /* D477C 150A72CC 440F9000 */  mfc1       $t7, $f18
    /* D4780 150A72D0 25080001 */  addiu      $t0, $t0, 0x1
    /* D4784 150A72D4 01F10018 */  mult       $t7, $s1
    /* D4788 150A72D8 0000C012 */  mflo       $t8
    /* D478C 150A72DC 0018C283 */  sra        $t8, $t8, 10
    /* D4790 150A72E0 0310C020 */  add        $t8, $t8, $s0 /* handwritten instruction */
    /* D4794 150A72E4 A098000C */  sb         $t8, 0xC($a0)
    /* D4798 150A72E8 01F30018 */  mult       $t7, $s3
    /* D479C 150A72EC 0000C012 */  mflo       $t8
    /* D47A0 150A72F0 0018C283 */  sra        $t8, $t8, 10
    /* D47A4 150A72F4 0312C020 */  add        $t8, $t8, $s2 /* handwritten instruction */
    /* D47A8 150A72F8 A098000D */  sb         $t8, 0xD($a0)
    /* D47AC 150A72FC 01F50018 */  mult       $t7, $s5
    /* D47B0 150A7300 0000C012 */  mflo       $t8
    /* D47B4 150A7304 0018C283 */  sra        $t8, $t8, 10
    /* D47B8 150A7308 0314C020 */  add        $t8, $t8, $s4 /* handwritten instruction */
    /* D47BC 150A730C A098000E */  sb         $t8, 0xE($a0)
    /* D47C0 150A7310 85380002 */  lh         $t8, 0x2($t1)
    /* D47C4 150A7314 030EC020 */  add        $t8, $t8, $t6 /* handwritten instruction */
    /* D47C8 150A7318 A4980002 */  sh         $t8, 0x2($a0)
    /* D47CC 150A731C 24840010 */  addiu      $a0, $a0, 0x10
    /* D47D0 150A7320 14A4FFC6 */  bne        $a1, $a0, .L150A723C
    /* D47D4 150A7324 25290010 */   addiu     $t1, $t1, 0x10
    /* D47D8 150A7328 80C80012 */  lb         $t0, 0x12($a2)
    /* D47DC 150A732C 010D4020 */  add        $t0, $t0, $t5 /* handwritten instruction */
    /* D47E0 150A7330 31080FFF */  andi       $t0, $t0, 0xFFF
    /* D47E4 150A7334 A4C80010 */  sh         $t0, 0x10($a2)
    /* D47E8 150A7338 27BD0020 */  addiu      $sp, $sp, 0x20
    /* D47EC 150A733C 8FB0FFE0 */  lw         $s0, -0x20($sp)
    /* D47F0 150A7340 8FB1FFE4 */  lw         $s1, -0x1C($sp)
    /* D47F4 150A7344 8FB2FFE8 */  lw         $s2, -0x18($sp)
    /* D47F8 150A7348 8FB3FFEC */  lw         $s3, -0x14($sp)
    /* D47FC 150A734C 8FB4FFF0 */  lw         $s4, -0x10($sp)
    /* D4800 150A7350 8FB5FFF4 */  lw         $s5, -0xC($sp)
    /* D4804 150A7354 8FB6FFF8 */  lw         $s6, -0x8($sp)
    /* D4808 150A7358 03E00008 */  jr         $ra
    /* D480C 150A735C 8FB7FFFC */   lw        $s7, -0x4($sp)
endlabel func_150A71C8
