/* Handwritten function */
glabel func_151F8994
    /* 225E44 151F8994 27BDFFD0 */  addiu      $sp, $sp, -0x30
    /* 225E48 151F8998 AFBF0000 */  sw         $ra, 0x0($sp)
    /* 225E4C 151F899C AFB00004 */  sw         $s0, 0x4($sp)
    /* 225E50 151F89A0 AFB10008 */  sw         $s1, 0x8($sp)
    /* 225E54 151F89A4 AFB2000C */  sw         $s2, 0xC($sp)
    /* 225E58 151F89A8 AFB30010 */  sw         $s3, 0x10($sp)
    /* 225E5C 151F89AC AFB40014 */  sw         $s4, 0x14($sp)
    /* 225E60 151F89B0 AFB50018 */  sw         $s5, 0x18($sp)
    /* 225E64 151F89B4 AFB6001C */  sw         $s6, 0x1C($sp)
    /* 225E68 151F89B8 AFB70020 */  sw         $s7, 0x20($sp)
    /* 225E6C 151F89BC AFBE0024 */  sw         $fp, 0x24($sp)
    /* 225E70 151F89C0 AFBC0028 */  sw         $gp, 0x28($sp)
    /* 225E74 151F89C4 AFBF002C */  sw         $ra, 0x2C($sp)
    /* 225E78 151F89C8 8CA80000 */  lw         $t0, 0x0($a1)
    /* 225E7C 151F89CC 00068080 */  sll        $s0, $a2, 2
    /* 225E80 151F89D0 3C09800E */  lui        $t1, %hi(D_800E0E20)
    /* 225E84 151F89D4 8D290E20 */  lw         $t1, %lo(D_800E0E20)($t1)
    /* 225E88 151F89D8 3C15800E */  lui        $s5, %hi(D_800E0E24)
    /* 225E8C 151F89DC 8EB50E24 */  lw         $s5, %lo(D_800E0E24)($s5)
    /* 225E90 151F89E0 02098020 */  add        $s0, $s0, $t1 /* handwritten instruction */
    /* 225E94 151F89E4 8E100000 */  lw         $s0, 0x0($s0)
    /* 225E98 151F89E8 8FB10040 */  lw         $s1, 0x40($sp)
    /* 225E9C 151F89EC 8FB20044 */  lw         $s2, 0x44($sp)
    /* 225EA0 151F89F0 8FB30048 */  lw         $s3, 0x48($sp)
    /* 225EA4 151F89F4 8FB4004C */  lw         $s4, 0x4C($sp)
    /* 225EA8 151F89F8 8E730000 */  lw         $s3, 0x0($s3)
    /* 225EAC 151F89FC 8E940000 */  lw         $s4, 0x0($s4)
    /* 225EB0 151F8A00 000848C2 */  srl        $t1, $t0, 3
    /* 225EB4 151F8A04 00892020 */  add        $a0, $a0, $t1 /* handwritten instruction */
    /* 225EB8 151F8A08 02474822 */  sub        $t1, $s2, $a3 /* handwritten instruction */
    /* 225EBC 151F8A0C 1920003B */  blez       $t1, .L151F8AFC
    /* 225EC0 151F8A10 00000000 */   nop
  .L151F8A14:
    /* 225EC4 151F8A14 0D47E21C */  jal        func_151F8870
    /* 225EC8 151F8A18 00000000 */   nop
    /* 225ECC 151F8A1C 12200007 */  beqz       $s1, .L151F8A3C
    /* 225ED0 151F8A20 0009B020 */   add       $s6, $zero, $t1 /* handwritten instruction */
    /* 225ED4 151F8A24 240A000F */  addiu      $t2, $zero, 0xF
    /* 225ED8 151F8A28 144A0004 */  bne        $v0, $t2, .L151F8A3C
    /* 225EDC 151F8A2C 00000000 */   nop
    /* 225EE0 151F8A30 0D47E24B */  jal        func_151F892C
    /* 225EE4 151F8A34 00000000 */   nop
    /* 225EE8 151F8A38 2042000F */  addi       $v0, $v0, 0xF /* handwritten instruction */
  .L151F8A3C:
    /* 225EEC 151F8A3C 5040000F */  beql       $v0, $zero, .L151F8A7C
    /* 225EF0 151F8A40 A2800000 */   sb        $zero, 0x0($s4)
    /* 225EF4 151F8A44 80890000 */  lb         $t1, 0x0($a0)
    /* 225EF8 151F8A48 240B0007 */  addiu      $t3, $zero, 0x7
    /* 225EFC 151F8A4C 310A0007 */  andi       $t2, $t0, 0x7
    /* 225F00 151F8A50 214C0001 */  addi       $t4, $t2, 0x1 /* handwritten instruction */
    /* 225F04 151F8A54 000C60C2 */  srl        $t4, $t4, 3
    /* 225F08 151F8A58 008C2020 */  add        $a0, $a0, $t4 /* handwritten instruction */
    /* 225F0C 151F8A5C 016A5022 */  sub        $t2, $t3, $t2 /* handwritten instruction */
    /* 225F10 151F8A60 01494806 */  srlv       $t1, $t1, $t2
    /* 225F14 151F8A64 31290001 */  andi       $t1, $t1, 0x1
    /* 225F18 151F8A68 21080001 */  addi       $t0, $t0, 0x1 /* handwritten instruction */
    /* 225F1C 151F8A6C 240A0001 */  addiu      $t2, $zero, 0x1
    /* 225F20 151F8A70 51200002 */  beql       $t1, $zero, .L151F8A7C
    /* 225F24 151F8A74 A2800000 */   sb        $zero, 0x0($s4)
    /* 225F28 151F8A78 A28A0000 */  sb         $t2, 0x0($s4)
  .L151F8A7C:
    /* 225F2C 151F8A7C 12200008 */  beqz       $s1, .L151F8AA0
    /* 225F30 151F8A80 0002B820 */   add       $s7, $zero, $v0 /* handwritten instruction */
    /* 225F34 151F8A84 240A000F */  addiu      $t2, $zero, 0xF
    /* 225F38 151F8A88 16CA0005 */  bne        $s6, $t2, .L151F8AA0
    /* 225F3C 151F8A8C 00000000 */   nop
    /* 225F40 151F8A90 0D47E24B */  jal        func_151F892C
    /* 225F44 151F8A94 00000000 */   nop
    /* 225F48 151F8A98 2056000F */  addi       $s6, $v0, 0xF /* handwritten instruction */
    /* 225F4C 151F8A9C 00171020 */  add        $v0, $zero, $s7 /* handwritten instruction */
  .L151F8AA0:
    /* 225F50 151F8AA0 A6620000 */  sh         $v0, 0x0($s3)
    /* 225F54 151F8AA4 A6760002 */  sh         $s6, 0x2($s3)
    /* 225F58 151F8AA8 22730004 */  addi       $s3, $s3, 0x4 /* handwritten instruction */
    /* 225F5C 151F8AAC 52C0000F */  beql       $s6, $zero, .L151F8AEC
    /* 225F60 151F8AB0 A2800001 */   sb        $zero, 0x1($s4)
    /* 225F64 151F8AB4 80890000 */  lb         $t1, 0x0($a0)
    /* 225F68 151F8AB8 240B0007 */  addiu      $t3, $zero, 0x7
    /* 225F6C 151F8ABC 310A0007 */  andi       $t2, $t0, 0x7
    /* 225F70 151F8AC0 214C0001 */  addi       $t4, $t2, 0x1 /* handwritten instruction */
    /* 225F74 151F8AC4 000C60C2 */  srl        $t4, $t4, 3
    /* 225F78 151F8AC8 008C2020 */  add        $a0, $a0, $t4 /* handwritten instruction */
    /* 225F7C 151F8ACC 016A5022 */  sub        $t2, $t3, $t2 /* handwritten instruction */
    /* 225F80 151F8AD0 01494806 */  srlv       $t1, $t1, $t2
    /* 225F84 151F8AD4 31290001 */  andi       $t1, $t1, 0x1
    /* 225F88 151F8AD8 21080001 */  addi       $t0, $t0, 0x1 /* handwritten instruction */
    /* 225F8C 151F8ADC 240A0001 */  addiu      $t2, $zero, 0x1
    /* 225F90 151F8AE0 51200002 */  beql       $t1, $zero, .L151F8AEC
    /* 225F94 151F8AE4 A2800001 */   sb        $zero, 0x1($s4)
    /* 225F98 151F8AE8 A28A0001 */  sb         $t2, 0x1($s4)
  .L151F8AEC:
    /* 225F9C 151F8AEC 20E70002 */  addi       $a3, $a3, 0x2 /* handwritten instruction */
    /* 225FA0 151F8AF0 02474822 */  sub        $t1, $s2, $a3 /* handwritten instruction */
    /* 225FA4 151F8AF4 1D20FFC7 */  bgtz       $t1, .L151F8A14
    /* 225FA8 151F8AF8 22940002 */   addi      $s4, $s4, 0x2 /* handwritten instruction */
  .L151F8AFC:
    /* 225FAC 151F8AFC ACA80000 */  sw         $t0, 0x0($a1)
    /* 225FB0 151F8B00 8FA80048 */  lw         $t0, 0x48($sp)
    /* 225FB4 151F8B04 8FA9004C */  lw         $t1, 0x4C($sp)
    /* 225FB8 151F8B08 AD130000 */  sw         $s3, 0x0($t0)
    /* 225FBC 151F8B0C AD340000 */  sw         $s4, 0x0($t1)
    /* 225FC0 151F8B10 8FBF0000 */  lw         $ra, 0x0($sp)
    /* 225FC4 151F8B14 8FB00004 */  lw         $s0, 0x4($sp)
    /* 225FC8 151F8B18 8FB10008 */  lw         $s1, 0x8($sp)
    /* 225FCC 151F8B1C 8FB2000C */  lw         $s2, 0xC($sp)
    /* 225FD0 151F8B20 8FB30010 */  lw         $s3, 0x10($sp)
    /* 225FD4 151F8B24 8FB40014 */  lw         $s4, 0x14($sp)
    /* 225FD8 151F8B28 8FB50018 */  lw         $s5, 0x18($sp)
    /* 225FDC 151F8B2C 8FB6001C */  lw         $s6, 0x1C($sp)
    /* 225FE0 151F8B30 8FB70020 */  lw         $s7, 0x20($sp)
    /* 225FE4 151F8B34 8FBE0024 */  lw         $fp, 0x24($sp)
    /* 225FE8 151F8B38 8FBC0028 */  lw         $gp, 0x28($sp)
    /* 225FEC 151F8B3C 8FBF002C */  lw         $ra, 0x2C($sp)
    /* 225FF0 151F8B40 27BD0030 */  addiu      $sp, $sp, 0x30
    /* 225FF4 151F8B44 03E00008 */  jr         $ra
    /* 225FF8 151F8B48 00071020 */   add       $v0, $zero, $a3 /* handwritten instruction */
endlabel func_151F8994
