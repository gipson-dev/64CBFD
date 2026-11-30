/* Handwritten function */
glabel func_151F8B4C
    /* 225FFC 151F8B4C 27BDFFD0 */  addiu      $sp, $sp, -0x30
    /* 226000 151F8B50 AFBF0000 */  sw         $ra, 0x0($sp)
    /* 226004 151F8B54 AFB00004 */  sw         $s0, 0x4($sp)
    /* 226008 151F8B58 AFB10008 */  sw         $s1, 0x8($sp)
    /* 22600C 151F8B5C AFB2000C */  sw         $s2, 0xC($sp)
    /* 226010 151F8B60 AFB30010 */  sw         $s3, 0x10($sp)
    /* 226014 151F8B64 AFB40014 */  sw         $s4, 0x14($sp)
    /* 226018 151F8B68 AFB50018 */  sw         $s5, 0x18($sp)
    /* 22601C 151F8B6C AFB6001C */  sw         $s6, 0x1C($sp)
    /* 226020 151F8B70 AFB70020 */  sw         $s7, 0x20($sp)
    /* 226024 151F8B74 AFBE0024 */  sw         $fp, 0x24($sp)
    /* 226028 151F8B78 AFBC0028 */  sw         $gp, 0x28($sp)
    /* 22602C 151F8B7C AFBF002C */  sw         $ra, 0x2C($sp)
    /* 226030 151F8B80 8CA80000 */  lw         $t0, 0x0($a1)
    /* 226034 151F8B84 00068080 */  sll        $s0, $a2, 2
    /* 226038 151F8B88 3C09800E */  lui        $t1, %hi(D_800E0E20)
    /* 22603C 151F8B8C 8D290E20 */  lw         $t1, %lo(D_800E0E20)($t1)
    /* 226040 151F8B90 3C15800E */  lui        $s5, %hi(D_800E0E24)
    /* 226044 151F8B94 8EB50E24 */  lw         $s5, %lo(D_800E0E24)($s5)
    /* 226048 151F8B98 02098020 */  add        $s0, $s0, $t1 /* handwritten instruction */
    /* 22604C 151F8B9C 8E100000 */  lw         $s0, 0x0($s0)
    /* 226050 151F8BA0 8FB20040 */  lw         $s2, 0x40($sp)
    /* 226054 151F8BA4 8FB30044 */  lw         $s3, 0x44($sp)
    /* 226058 151F8BA8 8FB40048 */  lw         $s4, 0x48($sp)
    /* 22605C 151F8BAC 8E730000 */  lw         $s3, 0x0($s3)
    /* 226060 151F8BB0 8E940000 */  lw         $s4, 0x0($s4)
    /* 226064 151F8BB4 000848C2 */  srl        $t1, $t0, 3
    /* 226068 151F8BB8 00892020 */  add        $a0, $a0, $t1 /* handwritten instruction */
    /* 22606C 151F8BBC 02484822 */  sub        $t1, $s2, $t0 /* handwritten instruction */
    /* 226070 151F8BC0 19200037 */  blez       $t1, .L151F8CA0
    /* 226074 151F8BC4 00000000 */   nop
    /* 226078 151F8BC8 20E9FDC0 */  addi       $t1, $a3, -0x240 /* handwritten instruction */
    /* 22607C 151F8BCC 05210034 */  bgez       $t1, .L151F8CA0
    /* 226080 151F8BD0 00000000 */   nop
  .L151F8BD4:
    /* 226084 151F8BD4 0D47E21C */  jal        func_151F8870
    /* 226088 151F8BD8 00000000 */   nop
    /* 22608C 151F8BDC 000258C2 */  srl        $t3, $v0, 3
    /* 226090 151F8BE0 316B0001 */  andi       $t3, $t3, 0x1
    /* 226094 151F8BE4 00026082 */  srl        $t4, $v0, 2
    /* 226098 151F8BE8 318C0001 */  andi       $t4, $t4, 0x1
    /* 22609C 151F8BEC 00026842 */  srl        $t5, $v0, 1
    /* 2260A0 151F8BF0 31AD0001 */  andi       $t5, $t5, 0x1
    /* 2260A4 151F8BF4 304E0001 */  andi       $t6, $v0, 0x1
    /* 2260A8 151F8BF8 A66B0000 */  sh         $t3, 0x0($s3)
    /* 2260AC 151F8BFC A66C0002 */  sh         $t4, 0x2($s3)
    /* 2260B0 151F8C00 A66D0004 */  sh         $t5, 0x4($s3)
    /* 2260B4 151F8C04 A66E0006 */  sh         $t6, 0x6($s3)
    /* 2260B8 151F8C08 0D47E24B */  jal        func_151F892C
    /* 2260BC 151F8C0C 24110004 */   addiu     $s1, $zero, 0x4
    /* 2260C0 151F8C10 24110003 */  addiu      $s1, $zero, 0x3
    /* 2260C4 151F8C14 A2820000 */  sb         $v0, 0x0($s4)
    /* 2260C8 151F8C18 11600003 */  beqz       $t3, .L151F8C28
    /* 2260CC 151F8C1C 02224806 */   srlv      $t1, $v0, $s1
    /* 2260D0 151F8C20 01695824 */  and        $t3, $t3, $t1
    /* 2260D4 151F8C24 2231FFFF */  addi       $s1, $s1, -0x1 /* handwritten instruction */
  .L151F8C28:
    /* 2260D8 151F8C28 11800004 */  beqz       $t4, .L151F8C3C
    /* 2260DC 151F8C2C A28B0000 */   sb        $t3, 0x0($s4)
    /* 2260E0 151F8C30 02224806 */  srlv       $t1, $v0, $s1
    /* 2260E4 151F8C34 01896024 */  and        $t4, $t4, $t1
    /* 2260E8 151F8C38 2231FFFF */  addi       $s1, $s1, -0x1 /* handwritten instruction */
  .L151F8C3C:
    /* 2260EC 151F8C3C 11A00004 */  beqz       $t5, .L151F8C50
    /* 2260F0 151F8C40 A28C0001 */   sb        $t4, 0x1($s4)
    /* 2260F4 151F8C44 02224806 */  srlv       $t1, $v0, $s1
    /* 2260F8 151F8C48 01A96824 */  and        $t5, $t5, $t1
    /* 2260FC 151F8C4C 2231FFFF */  addi       $s1, $s1, -0x1 /* handwritten instruction */
  .L151F8C50:
    /* 226100 151F8C50 11C00004 */  beqz       $t6, .L151F8C64
    /* 226104 151F8C54 A28D0002 */   sb        $t5, 0x2($s4)
    /* 226108 151F8C58 02224806 */  srlv       $t1, $v0, $s1
    /* 22610C 151F8C5C 01C97024 */  and        $t6, $t6, $t1
    /* 226110 151F8C60 2231FFFF */  addi       $s1, $s1, -0x1 /* handwritten instruction */
  .L151F8C64:
    /* 226114 151F8C64 A28E0003 */  sb         $t6, 0x3($s4)
    /* 226118 151F8C68 22310001 */  addi       $s1, $s1, 0x1 /* handwritten instruction */
    /* 22611C 151F8C6C 31090007 */  andi       $t1, $t0, 0x7
    /* 226120 151F8C70 01314822 */  sub        $t1, $t1, $s1 /* handwritten instruction */
    /* 226124 151F8C74 05210002 */  bgez       $t1, .L151F8C80
    /* 226128 151F8C78 01114022 */   sub       $t0, $t0, $s1 /* handwritten instruction */
    /* 22612C 151F8C7C 2084FFFF */  addi       $a0, $a0, -0x1 /* handwritten instruction */
  .L151F8C80:
    /* 226130 151F8C80 22730008 */  addi       $s3, $s3, 0x8 /* handwritten instruction */
    /* 226134 151F8C84 22940004 */  addi       $s4, $s4, 0x4 /* handwritten instruction */
    /* 226138 151F8C88 20E70004 */  addi       $a3, $a3, 0x4 /* handwritten instruction */
    /* 22613C 151F8C8C 20E9FDC0 */  addi       $t1, $a3, -0x240 /* handwritten instruction */
    /* 226140 151F8C90 05210003 */  bgez       $t1, .L151F8CA0
    /* 226144 151F8C94 02484822 */   sub       $t1, $s2, $t0 /* handwritten instruction */
    /* 226148 151F8C98 1D20FFCE */  bgtz       $t1, .L151F8BD4
    /* 22614C 151F8C9C 00000000 */   nop
  .L151F8CA0:
    /* 226150 151F8CA0 ACA80000 */  sw         $t0, 0x0($a1)
    /* 226154 151F8CA4 8FA80044 */  lw         $t0, 0x44($sp)
    /* 226158 151F8CA8 8FA90048 */  lw         $t1, 0x48($sp)
    /* 22615C 151F8CAC AD130000 */  sw         $s3, 0x0($t0)
    /* 226160 151F8CB0 AD340000 */  sw         $s4, 0x0($t1)
    /* 226164 151F8CB4 8FBF0000 */  lw         $ra, 0x0($sp)
    /* 226168 151F8CB8 8FB00004 */  lw         $s0, 0x4($sp)
    /* 22616C 151F8CBC 8FB10008 */  lw         $s1, 0x8($sp)
    /* 226170 151F8CC0 8FB2000C */  lw         $s2, 0xC($sp)
    /* 226174 151F8CC4 8FB30010 */  lw         $s3, 0x10($sp)
    /* 226178 151F8CC8 8FB40014 */  lw         $s4, 0x14($sp)
    /* 22617C 151F8CCC 8FB50018 */  lw         $s5, 0x18($sp)
    /* 226180 151F8CD0 8FB6001C */  lw         $s6, 0x1C($sp)
    /* 226184 151F8CD4 8FB70020 */  lw         $s7, 0x20($sp)
    /* 226188 151F8CD8 8FBE0024 */  lw         $fp, 0x24($sp)
    /* 22618C 151F8CDC 8FBC0028 */  lw         $gp, 0x28($sp)
    /* 226190 151F8CE0 8FBF002C */  lw         $ra, 0x2C($sp)
    /* 226194 151F8CE4 27BD0030 */  addiu      $sp, $sp, 0x30
    /* 226198 151F8CE8 03E00008 */  jr         $ra
    /* 22619C 151F8CEC 00071020 */   add       $v0, $zero, $a3 /* handwritten instruction */
endlabel func_151F8B4C
