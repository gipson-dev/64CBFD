glabel func_150A70C0
    /* D4570 150A70C0 AFB0FFE0 */  sw         $s0, -0x20($sp)
    /* D4574 150A70C4 27BDFFE0 */  addiu      $sp, $sp, -0x20
    /* D4578 150A70C8 AFB60018 */  sw         $s6, 0x18($sp)
    /* D457C 150A70CC AFB7001C */  sw         $s7, 0x1C($sp)
    /* D4580 150A70D0 8FA90030 */  lw         $t1, 0x30($sp)
    /* D4584 150A70D4 3C16800A */  lui        $s6, %hi(D_8009A220)
    /* D4588 150A70D8 26D6A220 */  addiu      $s6, $s6, %lo(D_8009A220)
    /* D458C 150A70DC C4D30004 */  lwc1       $f19, 0x4($a2)
    /* D4590 150A70E0 94CD0010 */  lhu        $t5, 0x10($a2)
    /* D4594 150A70E4 000D5903 */  sra        $t3, $t5, 4
    /* D4598 150A70E8 00052900 */  sll        $a1, $a1, 4
    /* D459C 150A70EC 00A42821 */  addu       $a1, $a1, $a0
    /* D45A0 150A70F0 44803000 */  mtc1       $zero, $f6
    /* D45A4 150A70F4 3C014480 */  lui        $at, (0x44800000 >> 16)
    /* D45A8 150A70F8 44818000 */  mtc1       $at, $f16
    /* D45AC 150A70FC 24190100 */  addiu      $t9, $zero, 0x100
    /* D45B0 150A7100 24170080 */  addiu      $s7, $zero, 0x80
  .L150A7104:
    /* D45B4 150A7104 90EC0000 */  lbu        $t4, 0x0($a3)
    /* D45B8 150A7108 018B6022 */  sub        $t4, $t4, $t3 /* handwritten instruction */
    /* D45BC 150A710C 318C00FF */  andi       $t4, $t4, 0xFF
    /* D45C0 150A7110 29810041 */  slti       $at, $t4, 0x41
    /* D45C4 150A7114 14200015 */  bnez       $at, .L150A716C
    /* D45C8 150A7118 29810081 */   slti      $at, $t4, 0x81
    /* D45CC 150A711C 1420000D */  bnez       $at, .L150A7154
    /* D45D0 150A7120 298100C1 */   slti      $at, $t4, 0xC1
    /* D45D4 150A7124 14200005 */  bnez       $at, .L150A713C
    /* D45D8 150A7128 032C7022 */   sub       $t6, $t9, $t4 /* handwritten instruction */
    /* D45DC 150A712C 000E7080 */  sll        $t6, $t6, 2
    /* D45E0 150A7130 01D67020 */  add        $t6, $t6, $s6 /* handwritten instruction */
    /* D45E4 150A7134 09429C5F */  j          func_150A717C
    /* D45E8 150A7138 C5C80000 */   lwc1      $f8, 0x0($t6)
  .L150A713C:
    /* D45EC 150A713C 218EFF80 */  addi       $t6, $t4, -0x80 /* handwritten instruction */
    /* D45F0 150A7140 000E7080 */  sll        $t6, $t6, 2
    /* D45F4 150A7144 01D67020 */  add        $t6, $t6, $s6 /* handwritten instruction */
    /* D45F8 150A7148 C5C80000 */  lwc1       $f8, 0x0($t6)
    /* D45FC 150A714C 09429C5F */  j          func_150A717C
    /* D4600 150A7150 46004207 */   neg.s     $f8, $f8
  .L150A7154:
    /* D4604 150A7154 02EC7022 */  sub        $t6, $s7, $t4 /* handwritten instruction */
    /* D4608 150A7158 000E7080 */  sll        $t6, $t6, 2
    /* D460C 150A715C 01D67020 */  add        $t6, $t6, $s6 /* handwritten instruction */
    /* D4610 150A7160 C5C80000 */  lwc1       $f8, 0x0($t6)
    /* D4614 150A7164 09429C5F */  j          func_150A717C
    /* D4618 150A7168 46004207 */   neg.s     $f8, $f8
  .L150A716C:
    /* D461C 150A716C 000C7080 */  sll        $t6, $t4, 2
    /* D4620 150A7170 01D67020 */  add        $t6, $t6, $s6 /* handwritten instruction */
    /* D4624 150A7174 8DCE0000 */  lw         $t6, 0x0($t6)
    /* D4628 150A7178 448E4000 */  mtc1       $t6, $f8
  glabel func_150A717C
    /* D462C 150A717C 46134282 */  mul.s      $f10, $f8, $f19
    /* D4630 150A7180 460052A4 */  cvt.w.s    $f10, $f10
    /* D4634 150A7184 440E5000 */  mfc1       $t6, $f10
    /* D4638 150A7188 254A0004 */  addiu      $t2, $t2, 0x4
    /* D463C 150A718C 24E70001 */  addiu      $a3, $a3, 0x1
    /* D4640 150A7190 85380002 */  lh         $t8, 0x2($t1)
    /* D4644 150A7194 030EC020 */  add        $t8, $t8, $t6 /* handwritten instruction */
    /* D4648 150A7198 A4980002 */  sh         $t8, 0x2($a0)
    /* D464C 150A719C 24840010 */  addiu      $a0, $a0, 0x10
    /* D4650 150A71A0 14A4FFD8 */  bne        $a1, $a0, .L150A7104
    /* D4654 150A71A4 25290010 */   addiu     $t1, $t1, 0x10
    /* D4658 150A71A8 80C80012 */  lb         $t0, 0x12($a2)
    /* D465C 150A71AC 010D4020 */  add        $t0, $t0, $t5 /* handwritten instruction */
    /* D4660 150A71B0 31080FFF */  andi       $t0, $t0, 0xFFF
    /* D4664 150A71B4 A4C80010 */  sh         $t0, 0x10($a2)
    /* D4668 150A71B8 27BD0020 */  addiu      $sp, $sp, 0x20
    /* D466C 150A71BC 8FB6FFF8 */  lw         $s6, -0x8($sp)
    /* D4670 150A71C0 03E00008 */  jr         $ra
    /* D4674 150A71C4 8FB7FFFC */   lw        $s7, -0x4($sp)
endlabel func_150A70C0
