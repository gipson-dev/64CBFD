glabel func_150A6FA0
    /* D4450 150A6FA0 27BDFFE0 */  addiu      $sp, $sp, -0x20
    /* D4454 150A6FA4 AFB00000 */  sw         $s0, 0x0($sp)
    /* D4458 150A6FA8 AFB60018 */  sw         $s6, 0x18($sp)
    /* D445C 150A6FAC AFB7001C */  sw         $s7, 0x1C($sp)
    /* D4460 150A6FB0 8FA90034 */  lw         $t1, 0x34($sp)
    /* D4464 150A6FB4 8FAA0030 */  lw         $t2, 0x30($sp)
    /* D4468 150A6FB8 3C16800A */  lui        $s6, %hi(D_8009A220)
    /* D446C 150A6FBC 26D6A220 */  addiu      $s6, $s6, %lo(D_8009A220)
    /* D4470 150A6FC0 94CD0010 */  lhu        $t5, 0x10($a2)
    /* D4474 150A6FC4 000D5903 */  sra        $t3, $t5, 4
    /* D4478 150A6FC8 00052900 */  sll        $a1, $a1, 4
    /* D447C 150A6FCC 00A42821 */  addu       $a1, $a1, $a0
    /* D4480 150A6FD0 44803000 */  mtc1       $zero, $f6
    /* D4484 150A6FD4 3C014480 */  lui        $at, (0x44800000 >> 16)
    /* D4488 150A6FD8 44818000 */  mtc1       $at, $f16
    /* D448C 150A6FDC 24190100 */  addiu      $t9, $zero, 0x100
    /* D4490 150A6FE0 24170080 */  addiu      $s7, $zero, 0x80
  .L150A6FE4:
    /* D4494 150A6FE4 90EC0000 */  lbu        $t4, 0x0($a3)
    /* D4498 150A6FE8 C5440000 */  lwc1       $f4, 0x0($t2)
    /* D449C 150A6FEC 018B6022 */  sub        $t4, $t4, $t3 /* handwritten instruction */
    /* D44A0 150A6FF0 4604303C */  c.lt.s     $f6, $f4
    /* D44A4 150A6FF4 45000021 */  bc1f       .L150A707C
    /* D44A8 150A6FF8 318C00FF */   andi      $t4, $t4, 0xFF
    /* D44AC 150A6FFC 29810041 */  slti       $at, $t4, 0x41
    /* D44B0 150A7000 14200015 */  bnez       $at, .L150A7058
    /* D44B4 150A7004 29810081 */   slti      $at, $t4, 0x81
    /* D44B8 150A7008 1420000D */  bnez       $at, .L150A7040
    /* D44BC 150A700C 298100C1 */   slti      $at, $t4, 0xC1
    /* D44C0 150A7010 14200005 */  bnez       $at, .L150A7028
    /* D44C4 150A7014 032C7022 */   sub       $t6, $t9, $t4 /* handwritten instruction */
    /* D44C8 150A7018 000E7080 */  sll        $t6, $t6, 2
    /* D44CC 150A701C 01D67020 */  add        $t6, $t6, $s6 /* handwritten instruction */
    /* D44D0 150A7020 09429C1A */  j          func_150A7068
    /* D44D4 150A7024 C5C80000 */   lwc1      $f8, 0x0($t6)
  .L150A7028:
    /* D44D8 150A7028 218EFF80 */  addi       $t6, $t4, -0x80 /* handwritten instruction */
    /* D44DC 150A702C 000E7080 */  sll        $t6, $t6, 2
    /* D44E0 150A7030 01D67020 */  add        $t6, $t6, $s6 /* handwritten instruction */
    /* D44E4 150A7034 C5C80000 */  lwc1       $f8, 0x0($t6)
    /* D44E8 150A7038 09429C1A */  j          func_150A7068
    /* D44EC 150A703C 46004207 */   neg.s     $f8, $f8
  .L150A7040:
    /* D44F0 150A7040 02EC7022 */  sub        $t6, $s7, $t4 /* handwritten instruction */
    /* D44F4 150A7044 000E7080 */  sll        $t6, $t6, 2
    /* D44F8 150A7048 01D67020 */  add        $t6, $t6, $s6 /* handwritten instruction */
    /* D44FC 150A704C C5C80000 */  lwc1       $f8, 0x0($t6)
    /* D4500 150A7050 09429C1A */  j          func_150A7068
    /* D4504 150A7054 46004207 */   neg.s     $f8, $f8
  .L150A7058:
    /* D4508 150A7058 000C7080 */  sll        $t6, $t4, 2
    /* D450C 150A705C 01D67020 */  add        $t6, $t6, $s6 /* handwritten instruction */
    /* D4510 150A7060 8DCE0000 */  lw         $t6, 0x0($t6)
    /* D4514 150A7064 448E4000 */  mtc1       $t6, $f8
  glabel func_150A7068
    /* D4518 150A7068 46044282 */  mul.s      $f10, $f8, $f4
    /* D451C 150A706C 460052A4 */  cvt.w.s    $f10, $f10
    /* D4520 150A7070 440E5000 */  mfc1       $t6, $f10
    /* D4524 150A7074 09429C20 */  j          func_150A7080
    /* D4528 150A7078 00000000 */   nop
  .L150A707C:
    /* D452C 150A707C 01C07024 */  and        $t6, $t6, $zero
  glabel func_150A7080
    /* D4530 150A7080 85380002 */  lh         $t8, 0x2($t1)
    /* D4534 150A7084 030EC020 */  add        $t8, $t8, $t6 /* handwritten instruction */
    /* D4538 150A7088 A4980002 */  sh         $t8, 0x2($a0)
    /* D453C 150A708C 254A0004 */  addiu      $t2, $t2, 0x4
    /* D4540 150A7090 24E70001 */  addiu      $a3, $a3, 0x1
    /* D4544 150A7094 24840010 */  addiu      $a0, $a0, 0x10
    /* D4548 150A7098 14A4FFD2 */  bne        $a1, $a0, .L150A6FE4
    /* D454C 150A709C 25290010 */   addiu     $t1, $t1, 0x10
    /* D4550 150A70A0 80C80012 */  lb         $t0, 0x12($a2)
    /* D4554 150A70A4 010D4020 */  add        $t0, $t0, $t5 /* handwritten instruction */
    /* D4558 150A70A8 31080FFF */  andi       $t0, $t0, 0xFFF
    /* D455C 150A70AC A4C80010 */  sh         $t0, 0x10($a2)
    /* D4560 150A70B0 27BD0020 */  addiu      $sp, $sp, 0x20
    /* D4564 150A70B4 8FB6FFF8 */  lw         $s6, -0x8($sp)
    /* D4568 150A70B8 03E00008 */  jr         $ra
    /* D456C 150A70BC 8FB7FFFC */   lw        $s7, -0x4($sp)
endlabel func_150A6FA0
