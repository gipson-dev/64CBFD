glabel func_150AC9C0
    /* D9E70 150AC9C0 27BDFF90 */  addiu      $sp, $sp, -0x70
    /* D9E74 150AC9C4 AFB00010 */  sw         $s0, 0x10($sp)
    /* D9E78 150AC9C8 AFB10014 */  sw         $s1, 0x14($sp)
    /* D9E7C 150AC9CC AFB20018 */  sw         $s2, 0x18($sp)
    /* D9E80 150AC9D0 AFB3001C */  sw         $s3, 0x1C($sp)
    /* D9E84 150AC9D4 AFB40020 */  sw         $s4, 0x20($sp)
    /* D9E88 150AC9D8 AFB50024 */  sw         $s5, 0x24($sp)
    /* D9E8C 150AC9DC AFB60028 */  sw         $s6, 0x28($sp)
    /* D9E90 150AC9E0 AFB7002C */  sw         $s7, 0x2C($sp)
    /* D9E94 150AC9E4 AFBE0030 */  sw         $fp, 0x30($sp)
    /* D9E98 150AC9E8 AFBC0034 */  sw         $gp, 0x34($sp)
    /* D9E9C 150AC9EC E7B40038 */  swc1       $f20, 0x38($sp)
    /* D9EA0 150AC9F0 E7B5003C */  swc1       $f21, 0x3C($sp)
    /* D9EA4 150AC9F4 E7B60040 */  swc1       $f22, 0x40($sp)
    /* D9EA8 150AC9F8 E7B70044 */  swc1       $f23, 0x44($sp)
    /* D9EAC 150AC9FC E7B80048 */  swc1       $f24, 0x48($sp)
    /* D9EB0 150ACA00 E7B9004C */  swc1       $f25, 0x4C($sp)
    /* D9EB4 150ACA04 E7BA0050 */  swc1       $f26, 0x50($sp)
    /* D9EB8 150ACA08 E7BB0054 */  swc1       $f27, 0x54($sp)
    /* D9EBC 150ACA0C E7BC0058 */  swc1       $f28, 0x58($sp)
    /* D9EC0 150ACA10 E7BD005C */  swc1       $f29, 0x5C($sp)
    /* D9EC4 150ACA14 E7BE0060 */  swc1       $f30, 0x60($sp)
    /* D9EC8 150ACA18 E7BF0064 */  swc1       $f31, 0x64($sp)
    /* D9ECC 150ACA1C AFBF0068 */  sw         $ra, 0x68($sp)
    /* D9ED0 150ACA20 4486C800 */  mtc1       $a2, $f25
    /* D9ED4 150ACA24 4487A000 */  mtc1       $a3, $f20
    /* D9ED8 150ACA28 460065C6 */  mov.s      $f23, $f12
    /* D9EDC 150ACA2C 46007606 */  mov.s      $f24, $f14
    /* D9EE0 150ACA30 0D443E00 */  jal        func_1510F800
    /* D9EE4 150ACA34 24040000 */   addiu     $a0, $zero, 0x0
    /* D9EE8 150ACA38 44800000 */  mtc1       $zero, $f0
    /* D9EEC 150ACA3C C7B50080 */  lwc1       $f21, 0x80($sp)
    /* D9EF0 150ACA40 C7B60084 */  lwc1       $f22, 0x84($sp)
    /* D9EF4 150ACA44 241E0000 */  addiu      $fp, $zero, 0x0
    /* D9EF8 150ACA48 14E00005 */  bnez       $a3, .L150ACA60
    /* D9EFC 150ACA4C 4600A832 */   c.eq.s    $f21, $f0
    /* D9F00 150ACA50 45000003 */  bc1f       .L150ACA60
    /* D9F04 150ACA54 4600B032 */   c.eq.s    $f22, $f0
    /* D9F08 150ACA58 45010228 */  bc1t       .L150AD2FC
    /* D9F0C 150ACA5C 00001025 */   or        $v0, $zero, $zero
  .L150ACA60:
    /* D9F10 150ACA60 4614A042 */  mul.s      $f1, $f20, $f20
    /* D9F14 150ACA64 00008025 */  or         $s0, $zero, $zero
    /* D9F18 150ACA68 4615A882 */  mul.s      $f2, $f21, $f21
    /* D9F1C 150ACA6C 46020840 */  add.s      $f1, $f1, $f2
    /* D9F20 150ACA70 4616B082 */  mul.s      $f2, $f22, $f22
    /* D9F24 150ACA74 46020840 */  add.s      $f1, $f1, $f2
    /* D9F28 150ACA78 3C014780 */  lui        $at, (0x47800000 >> 16)
    /* D9F2C 150ACA7C 44811000 */  mtc1       $at, $f2
    /* D9F30 150ACA80 46000844 */  sqrt.s     $f1, $f1
    /* D9F34 150ACA84 46011043 */  div.s      $f1, $f2, $f1
    /* D9F38 150ACA88 4601A502 */  mul.s      $f20, $f20, $f1
    /* D9F3C 150ACA8C 2416FFFF */  addiu      $s6, $zero, -0x1
    /* D9F40 150ACA90 4601AD42 */  mul.s      $f21, $f21, $f1
    /* D9F44 150ACA94 00000000 */  nop
    /* D9F48 150ACA98 4601B582 */  mul.s      $f22, $f22, $f1
    /* D9F4C 150ACA9C 4600A035 */  c.ult.s    $f20, $f0
    /* D9F50 150ACAA0 45020002 */  bc1fl      .L150ACAAC
    /* D9F54 150ACAA4 24110001 */   addiu     $s1, $zero, 0x1
    /* D9F58 150ACAA8 24110000 */  addiu      $s1, $zero, 0x0
  .L150ACAAC:
    /* D9F5C 150ACAAC 4600B035 */  c.ult.s    $f22, $f0
    /* D9F60 150ACAB0 45020002 */  bc1fl      .L150ACABC
    /* D9F64 150ACAB4 24120000 */   addiu     $s2, $zero, 0x0
    /* D9F68 150ACAB8 24120001 */  addiu      $s2, $zero, 0x1
  .L150ACABC:
    /* D9F6C 150ACABC 4614B840 */  add.s      $f1, $f23, $f20
    /* D9F70 150ACAC0 4616C880 */  add.s      $f2, $f25, $f22
    /* D9F74 150ACAC4 4600A0C5 */  abs.s      $f3, $f20
    /* D9F78 150ACAC8 4600B105 */  abs.s      $f4, $f22
    /* D9F7C 150ACACC 3C0838D1 */  lui        $t0, (0x38D1B717 >> 16)
    /* D9F80 150ACAD0 46041836 */  c.ole.s    $f3, $f4
    /* D9F84 150ACAD4 4501000B */  bc1t       .L150ACB04
    /* D9F88 150ACAD8 3508B717 */   ori       $t0, $t0, (0x38D1B717 & 0xFFFF)
    /* D9F8C 150ACADC 24130001 */  addiu      $s3, $zero, 0x1
    /* D9F90 150ACAE0 46191081 */  sub.s      $f2, $f2, $f25
    /* D9F94 150ACAE4 46170841 */  sub.s      $f1, $f1, $f23
    /* D9F98 150ACAE8 46000832 */  c.eq.s     $f1, $f0
    /* D9F9C 150ACAEC 45030001 */  bc1tl      .L150ACAF4
    /* D9FA0 150ACAF0 44880800 */   mtc1      $t0, $f1
  .L150ACAF4:
    /* D9FA4 150ACAF4 46011683 */  div.s      $f26, $f2, $f1
    /* D9FA8 150ACAF8 4617D6C2 */  mul.s      $f27, $f26, $f23
    /* D9FAC 150ACAFC 0942B2CA */  j          func_150ACB28
    /* D9FB0 150ACB00 461BCEC1 */   sub.s     $f27, $f25, $f27
  .L150ACB04:
    /* D9FB4 150ACB04 24130000 */  addiu      $s3, $zero, 0x0
    /* D9FB8 150ACB08 46191081 */  sub.s      $f2, $f2, $f25
    /* D9FBC 150ACB0C 46170841 */  sub.s      $f1, $f1, $f23
    /* D9FC0 150ACB10 46001032 */  c.eq.s     $f2, $f0
    /* D9FC4 150ACB14 45030001 */  bc1tl      .L150ACB1C
    /* D9FC8 150ACB18 44881000 */   mtc1      $t0, $f2
  .L150ACB1C:
    /* D9FCC 150ACB1C 46020E83 */  div.s      $f26, $f1, $f2
    /* D9FD0 150ACB20 4619D6C2 */  mul.s      $f27, $f26, $f25
    /* D9FD4 150ACB24 461BBEC1 */  sub.s      $f27, $f23, $f27
  glabel func_150ACB28
    /* D9FD8 150ACB28 C7BC00A8 */  lwc1       $f28, 0xA8($sp)
    /* D9FDC 150ACB2C 4600E032 */  c.eq.s     $f28, $f0
    /* D9FE0 150ACB30 45000005 */  bc1f       .L150ACB48
    /* D9FE4 150ACB34 3C014780 */   lui       $at, (0x47800000 >> 16)
    /* D9FE8 150ACB38 44810800 */  mtc1       $at, $f1
    /* D9FEC 150ACB3C 46010F02 */  mul.s      $f28, $f1, $f1
    /* D9FF0 150ACB40 00000000 */  nop
    /* D9FF4 150ACB44 4601E702 */  mul.s      $f28, $f28, $f1
  .L150ACB48:
    /* D9FF8 150ACB48 3C14800E */  lui        $s4, %hi(D_800DBE08)
    /* D9FFC 150ACB4C 8E94BE08 */  lw         $s4, %lo(D_800DBE08)($s4)
  glabel func_150ACB50
    /* DA000 150ACB50 86880008 */  lh         $t0, 0x8($s4)
    /* DA004 150ACB54 8689000A */  lh         $t1, 0xA($s4)
    /* DA008 150ACB58 44881000 */  mtc1       $t0, $f2
    /* DA00C 150ACB5C 44891800 */  mtc1       $t1, $f3
    /* DA010 150ACB60 96890006 */  lhu        $t1, 0x6($s4)
    /* DA014 150ACB64 468010A0 */  cvt.s.w    $f2, $f2
    /* DA018 150ACB68 44892000 */  mtc1       $t1, $f4
    /* DA01C 150ACB6C 468018E0 */  cvt.s.w    $f3, $f3
    /* DA020 150ACB70 46802120 */  cvt.s.w    $f4, $f4
    /* DA024 150ACB74 46041041 */  sub.s      $f1, $f2, $f4
    /* DA028 150ACB78 46170837 */  c.ule.s    $f1, $f23
    /* DA02C 150ACB7C 4500000A */  bc1f       .L150ACBA8
    /* DA030 150ACB80 46041040 */   add.s     $f1, $f2, $f4
    /* DA034 150ACB84 4601B837 */  c.ule.s    $f23, $f1
    /* DA038 150ACB88 45000007 */  bc1f       .L150ACBA8
    /* DA03C 150ACB8C 46041841 */   sub.s     $f1, $f3, $f4
    /* DA040 150ACB90 46190837 */  c.ule.s    $f1, $f25
    /* DA044 150ACB94 45000004 */  bc1f       .L150ACBA8
    /* DA048 150ACB98 46041840 */   add.s     $f1, $f3, $f4
    /* DA04C 150ACB9C 4601C836 */  c.ole.s    $f25, $f1
    /* DA050 150ACBA0 45010008 */  bc1t       .L150ACBC4
    /* DA054 150ACBA4 00000000 */   nop
  .L150ACBA8:
    /* DA058 150ACBA8 86880004 */  lh         $t0, 0x4($s4)
    /* DA05C 150ACBAC 11000003 */  beqz       $t0, .L150ACBBC
    /* DA060 150ACBB0 00000000 */   nop
    /* DA064 150ACBB4 0942B2D4 */  j          func_150ACB50
    /* DA068 150ACBB8 0288A021 */   addu      $s4, $s4, $t0
  .L150ACBBC:
    /* DA06C 150ACBBC 0942B2F6 */  j          func_150ACBD8
    /* DA070 150ACBC0 0000A025 */   or        $s4, $zero, $zero
  .L150ACBC4:
    /* DA074 150ACBC4 8688000C */  lh         $t0, 0xC($s4)
    /* DA078 150ACBC8 11000003 */  beqz       $t0, func_150ACBD8
    /* DA07C 150ACBCC 00000000 */   nop
    /* DA080 150ACBD0 0942B2D4 */  j          func_150ACB50
    /* DA084 150ACBD4 0288A021 */   addu      $s4, $s4, $t0
  glabel func_150ACBD8
    /* DA088 150ACBD8 128000BC */  beqz       $s4, .L150ACECC
    /* DA08C 150ACBDC 2689000E */   addiu     $t1, $s4, 0xE
    /* DA090 150ACBE0 3C06800E */  lui        $a2, %hi(D_800DBE40)
    /* DA094 150ACBE4 8CC6BE40 */  lw         $a2, %lo(D_800DBE40)($a2)
    /* DA098 150ACBE8 00C03825 */  or         $a3, $a2, $zero
    /* DA09C 150ACBEC 56600002 */  bnel       $s3, $zero, func_150ACBF8
    /* DA0A0 150ACBF0 24E70002 */   addiu     $a3, $a3, 0x2
    /* DA0A4 150ACBF4 24C60002 */  addiu      $a2, $a2, 0x2
  glabel func_150ACBF8
    /* DA0A8 150ACBF8 912A0000 */  lbu        $t2, 0x0($t1)
    /* DA0AC 150ACBFC 25290001 */  addiu      $t1, $t1, 0x1
    /* DA0B0 150ACC00 11400042 */  beqz       $t2, .L150ACD0C
    /* DA0B4 150ACC04 31480080 */   andi      $t0, $t2, 0x80
    /* DA0B8 150ACC08 51000006 */  beql       $t0, $zero, .L150ACC24
    /* DA0BC 150ACC0C 014B5021 */   addu      $t2, $t2, $t3
    /* DA0C0 150ACC10 314A007F */  andi       $t2, $t2, 0x7F
    /* DA0C4 150ACC14 000A5200 */  sll        $t2, $t2, 8
    /* DA0C8 150ACC18 91280000 */  lbu        $t0, 0x0($t1)
    /* DA0CC 150ACC1C 25290001 */  addiu      $t1, $t1, 0x1
    /* DA0D0 150ACC20 01485021 */  addu       $t2, $t2, $t0
  .L150ACC24:
    /* DA0D4 150ACC24 01405825 */  or         $t3, $t2, $zero
    /* DA0D8 150ACC28 00006825 */  or         $t5, $zero, $zero
    /* DA0DC 150ACC2C 00006025 */  or         $t4, $zero, $zero
    /* DA0E0 150ACC30 000A40C0 */  sll        $t0, $t2, 3
    /* DA0E4 150ACC34 00C87021 */  addu       $t6, $a2, $t0
    /* DA0E8 150ACC38 00E8C821 */  addu       $t9, $a3, $t0
    /* DA0EC 150ACC3C 85CF0000 */  lh         $t7, 0x0($t6)
    /* DA0F0 150ACC40 87380000 */  lh         $t8, 0x0($t9)
    /* DA0F4 150ACC44 448F1800 */  mtc1       $t7, $f3
    /* DA0F8 150ACC48 44982000 */  mtc1       $t8, $f4
    /* DA0FC 150ACC4C 468018E0 */  cvt.s.w    $f3, $f3
    /* DA100 150ACC50 46802120 */  cvt.s.w    $f4, $f4
    /* DA104 150ACC54 4603D142 */  mul.s      $f5, $f26, $f3
    /* DA108 150ACC58 4604D881 */  sub.s      $f2, $f27, $f4
    /* DA10C 150ACC5C 87380004 */  lh         $t8, 0x4($t9)
    /* DA110 150ACC60 46051080 */  add.s      $f2, $f2, $f5
    /* DA114 150ACC64 44982000 */  mtc1       $t8, $f4
    /* DA118 150ACC68 46001035 */  c.ult.s    $f2, $f0
    /* DA11C 150ACC6C 45020001 */  bc1fl      .L150ACC74
    /* DA120 150ACC70 258C0001 */   addiu     $t4, $t4, 0x1
  .L150ACC74:
    /* DA124 150ACC74 25AD0001 */  addiu      $t5, $t5, 0x1
    /* DA128 150ACC78 46802120 */  cvt.s.w    $f4, $f4
    /* DA12C 150ACC7C 461B2880 */  add.s      $f2, $f5, $f27
    /* DA130 150ACC80 85CF0004 */  lh         $t7, 0x4($t6)
    /* DA134 150ACC84 46041081 */  sub.s      $f2, $f2, $f4
    /* DA138 150ACC88 448F1800 */  mtc1       $t7, $f3
    /* DA13C 150ACC8C 46001035 */  c.ult.s    $f2, $f0
    /* DA140 150ACC90 45020002 */  bc1fl      .L150ACC9C
    /* DA144 150ACC94 258C0001 */   addiu     $t4, $t4, 0x1
    /* DA148 150ACC98 11800002 */  beqz       $t4, .L150ACCA4
  .L150ACC9C:
    /* DA14C 150ACC9C 25AD0001 */   addiu     $t5, $t5, 0x1
    /* DA150 150ACCA0 158D0012 */  bne        $t4, $t5, .L150ACCEC
  .L150ACCA4:
    /* DA154 150ACCA4 468018E0 */   cvt.s.w   $f3, $f3
    /* DA158 150ACCA8 4604D841 */  sub.s      $f1, $f27, $f4
    /* DA15C 150ACCAC 4603D142 */  mul.s      $f5, $f26, $f3
    /* DA160 150ACCB0 87380000 */  lh         $t8, 0x0($t9)
    /* DA164 150ACCB4 46012880 */  add.s      $f2, $f5, $f1
    /* DA168 150ACCB8 44982000 */  mtc1       $t8, $f4
    /* DA16C 150ACCBC 46001035 */  c.ult.s    $f2, $f0
    /* DA170 150ACCC0 45020002 */  bc1fl      .L150ACCCC
    /* DA174 150ACCC4 258C0001 */   addiu     $t4, $t4, 0x1
    /* DA178 150ACCC8 11800002 */  beqz       $t4, .L150ACCD4
  .L150ACCCC:
    /* DA17C 150ACCCC 25AD0001 */   addiu     $t5, $t5, 0x1
    /* DA180 150ACCD0 158D0006 */  bne        $t4, $t5, .L150ACCEC
  .L150ACCD4:
    /* DA184 150ACCD4 46802120 */   cvt.s.w   $f4, $f4
    /* DA188 150ACCD8 461B2880 */  add.s      $f2, $f5, $f27
    /* DA18C 150ACCDC 46041081 */  sub.s      $f2, $f2, $f4
    /* DA190 150ACCE0 46001035 */  c.ult.s    $f2, $f0
    /* DA194 150ACCE4 45020001 */  bc1fl      .L150ACCEC
    /* DA198 150ACCE8 258C0001 */   addiu     $t4, $t4, 0x1
  .L150ACCEC:
    /* DA19C 150ACCEC 1180FFC2 */  beqz       $t4, func_150ACBF8
    /* DA1A0 150ACCF0 24010004 */   addiu     $at, $zero, 0x4
    /* DA1A4 150ACCF4 1181FFC0 */  beq        $t4, $at, func_150ACBF8
    /* DA1A8 150ACCF8 00000000 */   nop
    /* DA1AC 150ACCFC 0D42B4D9 */  jal        func_150AD364
    /* DA1B0 150ACD00 00000000 */   nop
    /* DA1B4 150ACD04 0942B2FE */  j          func_150ACBF8
    /* DA1B8 150ACD08 00000000 */   nop
  .L150ACD0C:
    /* DA1BC 150ACD0C 1600006F */  bnez       $s0, .L150ACECC
    /* DA1C0 150ACD10 00000000 */   nop
    /* DA1C4 150ACD14 86880008 */  lh         $t0, 0x8($s4)
    /* DA1C8 150ACD18 8689000A */  lh         $t1, 0xA($s4)
    /* DA1CC 150ACD1C 44882800 */  mtc1       $t0, $f5
    /* DA1D0 150ACD20 96880006 */  lhu        $t0, 0x6($s4)
    /* DA1D4 150ACD24 44893000 */  mtc1       $t1, $f6
    /* DA1D8 150ACD28 44883800 */  mtc1       $t0, $f7
    /* DA1DC 150ACD2C 46802960 */  cvt.s.w    $f5, $f5
    /* DA1E0 150ACD30 468031A0 */  cvt.s.w    $f6, $f6
    /* DA1E4 150ACD34 3C014120 */  lui        $at, (0x41200000 >> 16)
    /* DA1E8 150ACD38 44814000 */  mtc1       $at, $f8
    /* DA1EC 150ACD3C 4600A032 */  c.eq.s     $f20, $f0
    /* DA1F0 150ACD40 4500000A */  bc1f       .L150ACD6C
    /* DA1F4 150ACD44 468039E0 */   cvt.s.w   $f7, $f7
    /* DA1F8 150ACD48 4600B8C6 */  mov.s      $f3, $f23
    /* DA1FC 150ACD4C 12400004 */  beqz       $s2, .L150ACD60
    /* DA200 150ACD50 240B0000 */   addiu     $t3, $zero, 0x0
    /* DA204 150ACD54 46073101 */  sub.s      $f4, $f6, $f7
    /* DA208 150ACD58 0942B382 */  j          func_150ACE08
    /* DA20C 150ACD5C 46082101 */   sub.s     $f4, $f4, $f8
  .L150ACD60:
    /* DA210 150ACD60 46073100 */  add.s      $f4, $f6, $f7
    /* DA214 150ACD64 0942B382 */  j          func_150ACE08
    /* DA218 150ACD68 46082100 */   add.s     $f4, $f4, $f8
  .L150ACD6C:
    /* DA21C 150ACD6C 4600B032 */  c.eq.s     $f22, $f0
    /* DA220 150ACD70 45000009 */  bc1f       .L150ACD98
    /* DA224 150ACD74 4600C906 */   mov.s     $f4, $f25
    /* DA228 150ACD78 12200004 */  beqz       $s1, .L150ACD8C
    /* DA22C 150ACD7C 240B0001 */   addiu     $t3, $zero, 0x1
    /* DA230 150ACD80 460728C0 */  add.s      $f3, $f5, $f7
    /* DA234 150ACD84 0942B382 */  j          func_150ACE08
    /* DA238 150ACD88 460818C0 */   add.s     $f3, $f3, $f8
  .L150ACD8C:
    /* DA23C 150ACD8C 460728C1 */  sub.s      $f3, $f5, $f7
    /* DA240 150ACD90 0942B382 */  j          func_150ACE08
    /* DA244 150ACD94 460818C1 */   sub.s     $f3, $f3, $f8
  .L150ACD98:
    /* DA248 150ACD98 56200002 */  bnel       $s1, $zero, .L150ACDA4
    /* DA24C 150ACD9C 460728C0 */   add.s     $f3, $f5, $f7
    /* DA250 150ACDA0 460728C1 */  sub.s      $f3, $f5, $f7
  .L150ACDA4:
    /* DA254 150ACDA4 46171A41 */  sub.s      $f9, $f3, $f23
    /* DA258 150ACDA8 46144A43 */  div.s      $f9, $f9, $f20
    /* DA25C 150ACDAC 46164902 */  mul.s      $f4, $f9, $f22
    /* DA260 150ACDB0 46192100 */  add.s      $f4, $f4, $f25
    /* DA264 150ACDB4 46073041 */  sub.s      $f1, $f6, $f7
    /* DA268 150ACDB8 46012034 */  c.olt.s    $f4, $f1
    /* DA26C 150ACDBC 45010004 */  bc1t       .L150ACDD0
    /* DA270 150ACDC0 46073040 */   add.s     $f1, $f6, $f7
    /* DA274 150ACDC4 46012036 */  c.ole.s    $f4, $f1
    /* DA278 150ACDC8 45030009 */  bc1tl      .L150ACDF0
    /* DA27C 150ACDCC 240B0001 */   addiu     $t3, $zero, 0x1
  .L150ACDD0:
    /* DA280 150ACDD0 240B0000 */  addiu      $t3, $zero, 0x0
    /* DA284 150ACDD4 56400002 */  bnel       $s2, $zero, .L150ACDE0
    /* DA288 150ACDD8 46073101 */   sub.s     $f4, $f6, $f7
    /* DA28C 150ACDDC 46073100 */  add.s      $f4, $f6, $f7
  .L150ACDE0:
    /* DA290 150ACDE0 46192241 */  sub.s      $f9, $f4, $f25
    /* DA294 150ACDE4 46164A43 */  div.s      $f9, $f9, $f22
    /* DA298 150ACDE8 461448C2 */  mul.s      $f3, $f9, $f20
    /* DA29C 150ACDEC 461718C0 */  add.s      $f3, $f3, $f23
  .L150ACDF0:
    /* DA2A0 150ACDF0 56200002 */  bnel       $s1, $zero, .L150ACDFC
    /* DA2A4 150ACDF4 460818C0 */   add.s     $f3, $f3, $f8
    /* DA2A8 150ACDF8 460818C1 */  sub.s      $f3, $f3, $f8
  .L150ACDFC:
    /* DA2AC 150ACDFC 56400002 */  bnel       $s2, $zero, func_150ACE08
    /* DA2B0 150ACE00 46082101 */   sub.s     $f4, $f4, $f8
    /* DA2B4 150ACE04 46082100 */  add.s      $f4, $f4, $f8
  glabel func_150ACE08
    /* DA2B8 150ACE08 C7A100A8 */  lwc1       $f1, 0xA8($sp)
    /* DA2BC 150ACE0C 3C0C800E */  lui        $t4, %hi(D_800DBE08)
    /* DA2C0 150ACE10 8D8CBE08 */  lw         $t4, %lo(D_800DBE08)($t4)
    /* DA2C4 150ACE14 46000832 */  c.eq.s     $f1, $f0
    /* DA2C8 150ACE18 4501000C */  bc1t       .L150ACE4C
    /* DA2CC 150ACE1C 00000000 */   nop
    /* DA2D0 150ACE20 4603B881 */  sub.s      $f2, $f23, $f3
    /* DA2D4 150ACE24 46021082 */  mul.s      $f2, $f2, $f2
    /* DA2D8 150ACE28 4604CB41 */  sub.s      $f13, $f25, $f4
    /* DA2DC 150ACE2C 460D6B42 */  mul.s      $f13, $f13, $f13
    /* DA2E0 150ACE30 460D1080 */  add.s      $f2, $f2, $f13
    /* DA2E4 150ACE34 46001084 */  sqrt.s     $f2, $f2
    /* DA2E8 150ACE38 46011034 */  c.olt.s    $f2, $f1
    /* DA2EC 150ACE3C 45010003 */  bc1t       .L150ACE4C
    /* DA2F0 150ACE40 00000000 */   nop
    /* DA2F4 150ACE44 0942B3B1 */  j          func_150ACEC4
    /* DA2F8 150ACE48 00006025 */   or        $t4, $zero, $zero
  .L150ACE4C:
    /* DA2FC 150ACE4C 85880008 */  lh         $t0, 0x8($t4)
    /* DA300 150ACE50 8589000A */  lh         $t1, 0xA($t4)
    /* DA304 150ACE54 44885000 */  mtc1       $t0, $f10
    /* DA308 150ACE58 95880006 */  lhu        $t0, 0x6($t4)
    /* DA30C 150ACE5C 44895800 */  mtc1       $t1, $f11
    /* DA310 150ACE60 44886000 */  mtc1       $t0, $f12
    /* DA314 150ACE64 468052A0 */  cvt.s.w    $f10, $f10
    /* DA318 150ACE68 46805AE0 */  cvt.s.w    $f11, $f11
    /* DA31C 150ACE6C 46806320 */  cvt.s.w    $f12, $f12
    /* DA320 150ACE70 1194000C */  beq        $t4, $s4, .L150ACEA4
    /* DA324 150ACE74 460C5041 */   sub.s     $f1, $f10, $f12
    /* DA328 150ACE78 46030837 */  c.ule.s    $f1, $f3
    /* DA32C 150ACE7C 45000009 */  bc1f       .L150ACEA4
    /* DA330 150ACE80 460C5040 */   add.s     $f1, $f10, $f12
    /* DA334 150ACE84 46011837 */  c.ule.s    $f3, $f1
    /* DA338 150ACE88 45000006 */  bc1f       .L150ACEA4
    /* DA33C 150ACE8C 460C5841 */   sub.s     $f1, $f11, $f12
    /* DA340 150ACE90 46040837 */  c.ule.s    $f1, $f4
    /* DA344 150ACE94 45000003 */  bc1f       .L150ACEA4
    /* DA348 150ACE98 460C5840 */   add.s     $f1, $f11, $f12
    /* DA34C 150ACE9C 46012036 */  c.ole.s    $f4, $f1
    /* DA350 150ACEA0 45010005 */  bc1t       .L150ACEB8
  .L150ACEA4:
    /* DA354 150ACEA4 85880004 */   lh        $t0, 0x4($t4)
    /* DA358 150ACEA8 1500FFE8 */  bnez       $t0, .L150ACE4C
    /* DA35C 150ACEAC 01886021 */   addu      $t4, $t4, $t0
    /* DA360 150ACEB0 0942B3B1 */  j          func_150ACEC4
    /* DA364 150ACEB4 240C0000 */   addiu     $t4, $zero, 0x0
  .L150ACEB8:
    /* DA368 150ACEB8 8588000C */  lh         $t0, 0xC($t4)
    /* DA36C 150ACEBC 1500FFE3 */  bnez       $t0, .L150ACE4C
    /* DA370 150ACEC0 01886021 */   addu      $t4, $t4, $t0
  glabel func_150ACEC4
    /* DA374 150ACEC4 0942B2F6 */  j          func_150ACBD8
    /* DA378 150ACEC8 0180A025 */   or        $s4, $t4, $zero
  .L150ACECC:
    /* DA37C 150ACECC 0D443E00 */  jal        func_1510F800
    /* DA380 150ACED0 24040002 */   addiu     $a0, $zero, 0x2
    /* DA384 150ACED4 3C0B800E */  lui        $t3, %hi(D_800DBEF0)
    /* DA388 150ACED8 8D6BBEF0 */  lw         $t3, %lo(D_800DBEF0)($t3)
    /* DA38C 150ACEDC 240800A0 */  addiu      $t0, $zero, 0xA0
    /* DA390 150ACEE0 01680018 */  mult       $t3, $t0
    /* DA394 150ACEE4 3C0A800E */  lui        $t2, %hi(D_800DBEF4)
    /* DA398 150ACEE8 8D4ABEF4 */  lw         $t2, %lo(D_800DBEF4)($t2)
    /* DA39C 150ACEEC 44800000 */  mtc1       $zero, $f0
    /* DA3A0 150ACEF0 00005812 */  mflo       $t3
    /* DA3A4 150ACEF4 016A5820 */  add        $t3, $t3, $t2 /* handwritten instruction */
    /* DA3A8 150ACEF8 114B00B4 */  beq        $t2, $t3, .L150AD1CC
    /* DA3AC 150ACEFC 240C0020 */   addiu     $t4, $zero, 0x20
    /* DA3B0 150ACF00 3C0D800D */  lui        $t5, %hi(D_800D37E0)
    /* DA3B4 150ACF04 25AD37E0 */  addiu      $t5, $t5, %lo(D_800D37E0)
    /* DA3B8 150ACF08 4614A202 */  mul.s      $f8, $f20, $f20
    /* DA3BC 150ACF0C 3C014080 */  lui        $at, (0x40800000 >> 16)
    /* DA3C0 150ACF10 44811000 */  mtc1       $at, $f2
    /* DA3C4 150ACF14 4615A842 */  mul.s      $f1, $f21, $f21
    /* DA3C8 150ACF18 46014200 */  add.s      $f8, $f8, $f1
    /* DA3CC 150ACF1C 4616B042 */  mul.s      $f1, $f22, $f22
    /* DA3D0 150ACF20 46014200 */  add.s      $f8, $f8, $f1
    /* DA3D4 150ACF24 46024202 */  mul.s      $f8, $f8, $f2
    /* DA3D8 150ACF28 3C014000 */  lui        $at, (0x40000000 >> 16)
    /* DA3DC 150ACF2C 44811000 */  mtc1       $at, $f2
    /* DA3E0 150ACF30 46141282 */  mul.s      $f10, $f2, $f20
    /* DA3E4 150ACF34 00000000 */  nop
    /* DA3E8 150ACF38 461512C2 */  mul.s      $f11, $f2, $f21
    /* DA3EC 150ACF3C 00000000 */  nop
    /* DA3F0 150ACF40 46161302 */  mul.s      $f12, $f2, $f22
    /* DA3F4 150ACF44 240E0000 */  addiu      $t6, $zero, 0x0
    /* DA3F8 150ACF48 24040000 */  addiu      $a0, $zero, 0x0
  .L150ACF4C:
    /* DA3FC 150ACF4C 9148006E */  lbu        $t0, 0x6E($t2)
    /* DA400 150ACF50 9149004F */  lbu        $t1, 0x4F($t2)
    /* DA404 150ACF54 15000039 */  bnez       $t0, .L150AD03C
    /* DA408 150ACF58 31290060 */   andi      $t1, $t1, 0x60
    /* DA40C 150ACF5C 112C0037 */  beq        $t1, $t4, .L150AD03C
    /* DA410 150ACF60 00000000 */   nop
    /* DA414 150ACF64 85480010 */  lh         $t0, 0x10($t2)
    /* DA418 150ACF68 85490012 */  lh         $t1, 0x12($t2)
    /* DA41C 150ACF6C 44880800 */  mtc1       $t0, $f1
    /* DA420 150ACF70 85480014 */  lh         $t0, 0x14($t2)
    /* DA424 150ACF74 44891000 */  mtc1       $t1, $f2
    /* DA428 150ACF78 44881800 */  mtc1       $t0, $f3
    /* DA42C 150ACF7C 46800860 */  cvt.s.w    $f1, $f1
    /* DA430 150ACF80 468010A0 */  cvt.s.w    $f2, $f2
    /* DA434 150ACF84 468018E0 */  cvt.s.w    $f3, $f3
    /* DA438 150ACF88 4601B841 */  sub.s      $f1, $f23, $f1
    /* DA43C 150ACF8C 95480050 */  lhu        $t0, 0x50($t2)
    /* DA440 150ACF90 4602C081 */  sub.s      $f2, $f24, $f2
    /* DA444 150ACF94 95490052 */  lhu        $t1, 0x52($t2)
    /* DA448 150ACF98 4603C8C1 */  sub.s      $f3, $f25, $f3
    /* DA44C 150ACF9C 0109082A */  slt        $at, $t0, $t1
    /* DA450 150ACFA0 54200001 */  bnel       $at, $zero, .L150ACFA8
    /* DA454 150ACFA4 01204025 */   or        $t0, $t1, $zero
  .L150ACFA8:
    /* DA458 150ACFA8 44882000 */  mtc1       $t0, $f4
    /* DA45C 150ACFAC 46802120 */  cvt.s.w    $f4, $f4
    /* DA460 150ACFB0 46042102 */  mul.s      $f4, $f4, $f4
    /* DA464 150ACFB4 00000000 */  nop
    /* DA468 150ACFB8 460151C2 */  mul.s      $f7, $f10, $f1
    /* DA46C 150ACFBC 00000000 */  nop
    /* DA470 150ACFC0 46025942 */  mul.s      $f5, $f11, $f2
    /* DA474 150ACFC4 460539C0 */  add.s      $f7, $f7, $f5
    /* DA478 150ACFC8 46036142 */  mul.s      $f5, $f12, $f3
    /* DA47C 150ACFCC 460539C0 */  add.s      $f7, $f7, $f5
    /* DA480 150ACFD0 46010A42 */  mul.s      $f9, $f1, $f1
    /* DA484 150ACFD4 00000000 */  nop
    /* DA488 150ACFD8 46021082 */  mul.s      $f2, $f2, $f2
    /* DA48C 150ACFDC 46024A40 */  add.s      $f9, $f9, $f2
    /* DA490 150ACFE0 460318C2 */  mul.s      $f3, $f3, $f3
    /* DA494 150ACFE4 46034A40 */  add.s      $f9, $f9, $f3
    /* DA498 150ACFE8 46044A41 */  sub.s      $f9, $f9, $f4
    /* DA49C 150ACFEC 46073842 */  mul.s      $f1, $f7, $f7
    /* DA4A0 150ACFF0 00000000 */  nop
    /* DA4A4 150ACFF4 46084A42 */  mul.s      $f9, $f9, $f8
    /* DA4A8 150ACFF8 46090841 */  sub.s      $f1, $f1, $f9
    /* DA4AC 150ACFFC 46000834 */  c.olt.s    $f1, $f0
    /* DA4B0 150AD000 4501000E */  bc1t       .L150AD03C
    /* DA4B4 150AD004 00000000 */   nop
    /* DA4B8 150AD008 46000844 */  sqrt.s     $f1, $f1
    /* DA4BC 150AD00C 460039C7 */  neg.s      $f7, $f7
    /* DA4C0 150AD010 46013880 */  add.s      $f2, $f7, $f1
    /* DA4C4 150AD014 46001035 */  c.ult.s    $f2, $f0
    /* DA4C8 150AD018 45000005 */  bc1f       .L150AD030
    /* DA4CC 150AD01C 00000000 */   nop
    /* DA4D0 150AD020 46013881 */  sub.s      $f2, $f7, $f1
    /* DA4D4 150AD024 46001034 */  c.olt.s    $f2, $f0
    /* DA4D8 150AD028 45010004 */  bc1t       .L150AD03C
    /* DA4DC 150AD02C 00000000 */   nop
  .L150AD030:
    /* DA4E0 150AD030 A5AE0000 */  sh         $t6, 0x0($t5)
    /* DA4E4 150AD034 25AD0002 */  addiu      $t5, $t5, 0x2
    /* DA4E8 150AD038 24840001 */  addiu      $a0, $a0, 0x1
  .L150AD03C:
    /* DA4EC 150AD03C 254A00A0 */  addiu      $t2, $t2, 0xA0
    /* DA4F0 150AD040 154BFFC2 */  bne        $t2, $t3, .L150ACF4C
    /* DA4F4 150AD044 25CE0001 */   addiu     $t6, $t6, 0x1
    /* DA4F8 150AD048 10800060 */  beqz       $a0, .L150AD1CC
    /* DA4FC 150AD04C 3C05800D */   lui       $a1, %hi(D_800D37E0)
    /* DA500 150AD050 24A537E0 */  addiu      $a1, $a1, %lo(D_800D37E0)
    /* DA504 150AD054 0080F025 */  or         $fp, $a0, $zero
    /* DA508 150AD058 0D42913C */  jal        func_150A44F0
    /* DA50C 150AD05C 24060000 */   addiu     $a2, $zero, 0x0
    /* DA510 150AD060 44800000 */  mtc1       $zero, $f0
    /* DA514 150AD064 3C14800D */  lui        $s4, %hi(D_800D37E0)
    /* DA518 150AD068 269437E0 */  addiu      $s4, $s4, %lo(D_800D37E0)
    /* DA51C 150AD06C 029E8821 */  addu       $s1, $s4, $fp
    /* DA520 150AD070 023E8821 */  addu       $s1, $s1, $fp
    /* DA524 150AD074 3C09800E */  lui        $t1, %hi(D_800DBEF8)
    /* DA528 150AD078 8D29BEF8 */  lw         $t1, %lo(D_800DBEF8)($t1)
    /* DA52C 150AD07C 3C06800E */  lui        $a2, %hi(D_800DBE40)
    /* DA530 150AD080 8CC6BE40 */  lw         $a2, %lo(D_800DBE40)($a2)
    /* DA534 150AD084 00C03825 */  or         $a3, $a2, $zero
    /* DA538 150AD088 56600002 */  bnel       $s3, $zero, .L150AD094
    /* DA53C 150AD08C 24E70002 */   addiu     $a3, $a3, 0x2
    /* DA540 150AD090 24C60002 */  addiu      $a2, $a2, 0x2
  .L150AD094:
    /* DA544 150AD094 968A0000 */  lhu        $t2, 0x0($s4)
    /* DA548 150AD098 240800A0 */  addiu      $t0, $zero, 0xA0
    /* DA54C 150AD09C 000AF080 */  sll        $fp, $t2, 2
    /* DA550 150AD0A0 03C9F021 */  addu       $fp, $fp, $t1
    /* DA554 150AD0A4 8FDE0000 */  lw         $fp, 0x0($fp)
    /* DA558 150AD0A8 01480018 */  mult       $t2, $t0
    /* DA55C 150AD0AC 3C08800E */  lui        $t0, %hi(D_800DBEF4)
    /* DA560 150AD0B0 8D08BEF4 */  lw         $t0, %lo(D_800DBEF4)($t0)
    /* DA564 150AD0B4 00009012 */  mflo       $s2
    /* DA568 150AD0B8 02489021 */  addu       $s2, $s2, $t0
    /* DA56C 150AD0BC 964A0058 */  lhu        $t2, 0x58($s2)
    /* DA570 150AD0C0 96530056 */  lhu        $s3, 0x56($s2)
    /* DA574 150AD0C4 026A9821 */  addu       $s3, $s3, $t2
  .L150AD0C8:
    /* DA578 150AD0C8 00006825 */  or         $t5, $zero, $zero
    /* DA57C 150AD0CC 00006025 */  or         $t4, $zero, $zero
    /* DA580 150AD0D0 000A40C0 */  sll        $t0, $t2, 3
    /* DA584 150AD0D4 00C87021 */  addu       $t6, $a2, $t0
    /* DA588 150AD0D8 00E8C821 */  addu       $t9, $a3, $t0
    /* DA58C 150AD0DC 85CF0000 */  lh         $t7, 0x0($t6)
    /* DA590 150AD0E0 87380000 */  lh         $t8, 0x0($t9)
    /* DA594 150AD0E4 448F1800 */  mtc1       $t7, $f3
    /* DA598 150AD0E8 44982000 */  mtc1       $t8, $f4
    /* DA59C 150AD0EC 468018E0 */  cvt.s.w    $f3, $f3
    /* DA5A0 150AD0F0 46802120 */  cvt.s.w    $f4, $f4
    /* DA5A4 150AD0F4 4603D142 */  mul.s      $f5, $f26, $f3
    /* DA5A8 150AD0F8 4604D881 */  sub.s      $f2, $f27, $f4
    /* DA5AC 150AD0FC 87380004 */  lh         $t8, 0x4($t9)
    /* DA5B0 150AD100 46051080 */  add.s      $f2, $f2, $f5
    /* DA5B4 150AD104 44982000 */  mtc1       $t8, $f4
    /* DA5B8 150AD108 46001035 */  c.ult.s    $f2, $f0
    /* DA5BC 150AD10C 45020001 */  bc1fl      .L150AD114
    /* DA5C0 150AD110 258C0001 */   addiu     $t4, $t4, 0x1
  .L150AD114:
    /* DA5C4 150AD114 25AD0001 */  addiu      $t5, $t5, 0x1
    /* DA5C8 150AD118 46802120 */  cvt.s.w    $f4, $f4
    /* DA5CC 150AD11C 461B2880 */  add.s      $f2, $f5, $f27
    /* DA5D0 150AD120 85CF0004 */  lh         $t7, 0x4($t6)
    /* DA5D4 150AD124 46041081 */  sub.s      $f2, $f2, $f4
    /* DA5D8 150AD128 448F1800 */  mtc1       $t7, $f3
    /* DA5DC 150AD12C 46001035 */  c.ult.s    $f2, $f0
    /* DA5E0 150AD130 45020002 */  bc1fl      .L150AD13C
    /* DA5E4 150AD134 258C0001 */   addiu     $t4, $t4, 0x1
    /* DA5E8 150AD138 11800002 */  beqz       $t4, .L150AD144
  .L150AD13C:
    /* DA5EC 150AD13C 25AD0001 */   addiu     $t5, $t5, 0x1
    /* DA5F0 150AD140 158D0012 */  bne        $t4, $t5, .L150AD18C
  .L150AD144:
    /* DA5F4 150AD144 468018E0 */   cvt.s.w   $f3, $f3
    /* DA5F8 150AD148 4604D841 */  sub.s      $f1, $f27, $f4
    /* DA5FC 150AD14C 4603D142 */  mul.s      $f5, $f26, $f3
    /* DA600 150AD150 87380000 */  lh         $t8, 0x0($t9)
    /* DA604 150AD154 46012880 */  add.s      $f2, $f5, $f1
    /* DA608 150AD158 44982000 */  mtc1       $t8, $f4
    /* DA60C 150AD15C 46001035 */  c.ult.s    $f2, $f0
    /* DA610 150AD160 45020002 */  bc1fl      .L150AD16C
    /* DA614 150AD164 258C0001 */   addiu     $t4, $t4, 0x1
    /* DA618 150AD168 11800002 */  beqz       $t4, .L150AD174
  .L150AD16C:
    /* DA61C 150AD16C 25AD0001 */   addiu     $t5, $t5, 0x1
    /* DA620 150AD170 158D0006 */  bne        $t4, $t5, .L150AD18C
  .L150AD174:
    /* DA624 150AD174 46802120 */   cvt.s.w   $f4, $f4
    /* DA628 150AD178 461B2880 */  add.s      $f2, $f5, $f27
    /* DA62C 150AD17C 46041081 */  sub.s      $f2, $f2, $f4
    /* DA630 150AD180 46001035 */  c.ult.s    $f2, $f0
    /* DA634 150AD184 45020001 */  bc1fl      .L150AD18C
    /* DA638 150AD188 258C0001 */   addiu     $t4, $t4, 0x1
  .L150AD18C:
    /* DA63C 150AD18C 11800009 */  beqz       $t4, .L150AD1B4
    /* DA640 150AD190 24010004 */   addiu     $at, $zero, 0x4
    /* DA644 150AD194 11810007 */  beq        $t4, $at, .L150AD1B4
    /* DA648 150AD198 00000000 */   nop
    /* DA64C 150AD19C 0D42B4D9 */  jal        func_150AD364
    /* DA650 150AD1A0 00000000 */   nop
    /* DA654 150AD1A4 10400003 */  beqz       $v0, .L150AD1B4
    /* DA658 150AD1A8 00000000 */   nop
    /* DA65C 150AD1AC 96960000 */  lhu        $s6, 0x0($s4)
    /* DA660 150AD1B0 24100002 */  addiu      $s0, $zero, 0x2
  .L150AD1B4:
    /* DA664 150AD1B4 254A0001 */  addiu      $t2, $t2, 0x1
    /* DA668 150AD1B8 1553FFC3 */  bne        $t2, $s3, .L150AD0C8
    /* DA66C 150AD1BC 00000000 */   nop
    /* DA670 150AD1C0 26940002 */  addiu      $s4, $s4, 0x2
    /* DA674 150AD1C4 1691FFB3 */  bne        $s4, $s1, .L150AD094
    /* DA678 150AD1C8 00000000 */   nop
  .L150AD1CC:
    /* DA67C 150AD1CC 1200004B */  beqz       $s0, .L150AD2FC
    /* DA680 150AD1D0 24020000 */   addiu     $v0, $zero, 0x0
    /* DA684 150AD1D4 8FA80088 */  lw         $t0, 0x88($sp)
    /* DA688 150AD1D8 11000002 */  beqz       $t0, .L150AD1E4
    /* DA68C 150AD1DC 8FA90090 */   lw        $t1, 0x90($sp)
    /* DA690 150AD1E0 AD150000 */  sw         $s5, 0x0($t0)
  .L150AD1E4:
    /* DA694 150AD1E4 11200002 */  beqz       $t1, .L150AD1F0
    /* DA698 150AD1E8 8FA80094 */   lw        $t0, 0x94($sp)
    /* DA69C 150AD1EC E53D0000 */  swc1       $f29, 0x0($t1)
  .L150AD1F0:
    /* DA6A0 150AD1F0 11000002 */  beqz       $t0, .L150AD1FC
    /* DA6A4 150AD1F4 8FA90098 */   lw        $t1, 0x98($sp)
    /* DA6A8 150AD1F8 E51E0000 */  swc1       $f30, 0x0($t0)
  .L150AD1FC:
    /* DA6AC 150AD1FC 11200002 */  beqz       $t1, .L150AD208
    /* DA6B0 150AD200 8FAE008C */   lw        $t6, 0x8C($sp)
    /* DA6B4 150AD204 E53F0000 */  swc1       $f31, 0x0($t1)
  .L150AD208:
    /* DA6B8 150AD208 11C00020 */  beqz       $t6, .L150AD28C
    /* DA6BC 150AD20C 00000000 */   nop
    /* DA6C0 150AD210 12A0001E */  beqz       $s5, .L150AD28C
    /* DA6C4 150AD214 02A07825 */   or        $t7, $s5, $zero
    /* DA6C8 150AD218 25EB000C */  addiu      $t3, $t7, 0xC
    /* DA6CC 150AD21C 240CFFFF */  addiu      $t4, $zero, -0x1
  .L150AD220:
    /* DA6D0 150AD220 16CC0003 */  bne        $s6, $t4, .L150AD230
    /* DA6D4 150AD224 00000000 */   nop
    /* DA6D8 150AD228 0942B499 */  j          func_150AD264
    /* DA6DC 150AD22C 8DED0000 */   lw        $t5, 0x0($t7)
  .L150AD230:
    /* DA6E0 150AD230 240800A0 */  addiu      $t0, $zero, 0xA0
    /* DA6E4 150AD234 01160018 */  mult       $t0, $s6
    /* DA6E8 150AD238 3C0D800E */  lui        $t5, %hi(D_800DBEF4)
    /* DA6EC 150AD23C 8DADBEF4 */  lw         $t5, %lo(D_800DBEF4)($t5)
    /* DA6F0 150AD240 00004012 */  mflo       $t0
    /* DA6F4 150AD244 01A8E021 */  addu       $gp, $t5, $t0
    /* DA6F8 150AD248 3C0D800E */  lui        $t5, %hi(D_800DBEF8)
    /* DA6FC 150AD24C 8DADBEF8 */  lw         $t5, %lo(D_800DBEF8)($t5)
    /* DA700 150AD250 00164080 */  sll        $t0, $s6, 2
    /* DA704 150AD254 01A86821 */  addu       $t5, $t5, $t0
    /* DA708 150AD258 8DAD0000 */  lw         $t5, 0x0($t5)
    /* DA70C 150AD25C 8DE80000 */  lw         $t0, 0x0($t7)
    /* DA710 150AD260 01A86821 */  addu       $t5, $t5, $t0
  glabel func_150AD264
    /* DA714 150AD264 85A80000 */  lh         $t0, 0x0($t5)
    /* DA718 150AD268 85A90002 */  lh         $t1, 0x2($t5)
    /* DA71C 150AD26C 85AA0004 */  lh         $t2, 0x4($t5)
    /* DA720 150AD270 A5C80000 */  sh         $t0, 0x0($t6)
    /* DA724 150AD274 A5C90002 */  sh         $t1, 0x2($t6)
    /* DA728 150AD278 A5CA0004 */  sh         $t2, 0x4($t6)
    /* DA72C 150AD27C 25CE0006 */  addiu      $t6, $t6, 0x6
    /* DA730 150AD280 25EF0004 */  addiu      $t7, $t7, 0x4
    /* DA734 150AD284 15EBFFE6 */  bne        $t7, $t3, .L150AD220
    /* DA738 150AD288 00000000 */   nop
  .L150AD28C:
    /* DA73C 150AD28C 8FA8009C */  lw         $t0, 0x9C($sp)
    /* DA740 150AD290 11000002 */  beqz       $t0, .L150AD29C
    /* DA744 150AD294 8FA900A0 */   lw        $t1, 0xA0($sp)
    /* DA748 150AD298 E51C0000 */  swc1       $f28, 0x0($t0)
  .L150AD29C:
    /* DA74C 150AD29C 11200002 */  beqz       $t1, .L150AD2A8
    /* DA750 150AD2A0 8FAA00A4 */   lw        $t2, 0xA4($sp)
    /* DA754 150AD2A4 AD360000 */  sw         $s6, 0x0($t1)
  .L150AD2A8:
    /* DA758 150AD2A8 11400013 */  beqz       $t2, .L150AD2F8
    /* DA75C 150AD2AC 24090001 */   addiu     $t1, $zero, 0x1
    /* DA760 150AD2B0 16090006 */  bne        $s0, $t1, .L150AD2CC
    /* DA764 150AD2B4 00174880 */   sll       $t1, $s7, 2
    /* DA768 150AD2B8 3C08800E */  lui        $t0, %hi(D_800DBE5C)
    /* DA76C 150AD2BC 8D08BE5C */  lw         $t0, %lo(D_800DBE5C)($t0)
    /* DA770 150AD2C0 01284821 */  addu       $t1, $t1, $t0
    /* DA774 150AD2C4 0942B4BD */  j          func_150AD2F4
    /* DA778 150AD2C8 8D290000 */   lw        $t1, 0x0($t1)
  .L150AD2CC:
    /* DA77C 150AD2CC 8F880044 */  lw         $t0, 0x44($gp)
    /* DA780 150AD2D0 11000007 */  beqz       $t0, .L150AD2F0
    /* DA784 150AD2D4 00000000 */   nop
    /* DA788 150AD2D8 97890058 */  lhu        $t1, 0x58($gp)
    /* DA78C 150AD2DC 02E94823 */  subu       $t1, $s7, $t1
    /* DA790 150AD2E0 00094880 */  sll        $t1, $t1, 2
    /* DA794 150AD2E4 01095821 */  addu       $t3, $t0, $t1
    /* DA798 150AD2E8 0942B4BD */  j          func_150AD2F4
    /* DA79C 150AD2EC 8D690000 */   lw        $t1, 0x0($t3)
  .L150AD2F0:
    /* DA7A0 150AD2F0 8F890040 */  lw         $t1, 0x40($gp)
  glabel func_150AD2F4
    /* DA7A4 150AD2F4 AD490000 */  sw         $t1, 0x0($t2)
  .L150AD2F8:
    /* DA7A8 150AD2F8 24020001 */  addiu      $v0, $zero, 0x1
  .L150AD2FC:
    /* DA7AC 150AD2FC 8FB00010 */  lw         $s0, 0x10($sp)
    /* DA7B0 150AD300 8FB10014 */  lw         $s1, 0x14($sp)
    /* DA7B4 150AD304 8FB20018 */  lw         $s2, 0x18($sp)
    /* DA7B8 150AD308 8FB3001C */  lw         $s3, 0x1C($sp)
    /* DA7BC 150AD30C 8FB40020 */  lw         $s4, 0x20($sp)
    /* DA7C0 150AD310 8FB50024 */  lw         $s5, 0x24($sp)
    /* DA7C4 150AD314 8FB60028 */  lw         $s6, 0x28($sp)
    /* DA7C8 150AD318 8FB7002C */  lw         $s7, 0x2C($sp)
    /* DA7CC 150AD31C 8FBE0030 */  lw         $fp, 0x30($sp)
    /* DA7D0 150AD320 8FBC0034 */  lw         $gp, 0x34($sp)
    /* DA7D4 150AD324 C7B40038 */  lwc1       $f20, 0x38($sp)
    /* DA7D8 150AD328 C7B5003C */  lwc1       $f21, 0x3C($sp)
    /* DA7DC 150AD32C C7B60040 */  lwc1       $f22, 0x40($sp)
    /* DA7E0 150AD330 C7B70044 */  lwc1       $f23, 0x44($sp)
    /* DA7E4 150AD334 C7B80048 */  lwc1       $f24, 0x48($sp)
    /* DA7E8 150AD338 C7B9004C */  lwc1       $f25, 0x4C($sp)
    /* DA7EC 150AD33C C7BA0050 */  lwc1       $f26, 0x50($sp)
    /* DA7F0 150AD340 C7BB0054 */  lwc1       $f27, 0x54($sp)
    /* DA7F4 150AD344 C7BC0058 */  lwc1       $f28, 0x58($sp)
    /* DA7F8 150AD348 C7BD005C */  lwc1       $f29, 0x5C($sp)
    /* DA7FC 150AD34C C7BE0060 */  lwc1       $f30, 0x60($sp)
    /* DA800 150AD350 C7BF0064 */  lwc1       $f31, 0x64($sp)
    /* DA804 150AD354 8FBF0068 */  lw         $ra, 0x68($sp)
    /* DA808 150AD358 27BD0070 */  addiu      $sp, $sp, 0x70
    /* DA80C 150AD35C 03E00008 */  jr         $ra
    /* DA810 150AD360 00000000 */   nop
endlabel func_150AC9C0
