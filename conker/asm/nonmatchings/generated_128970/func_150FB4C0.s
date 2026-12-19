glabel func_150FB4C0
    /* 128970 150FB4C0 27BDFF90 */  addiu      $sp, $sp, -0x70
    /* 128974 150FB4C4 AFB00010 */  sw         $s0, 0x10($sp)
    /* 128978 150FB4C8 AFB10014 */  sw         $s1, 0x14($sp)
    /* 12897C 150FB4CC AFB20018 */  sw         $s2, 0x18($sp)
    /* 128980 150FB4D0 AFB3001C */  sw         $s3, 0x1C($sp)
    /* 128984 150FB4D4 AFB40020 */  sw         $s4, 0x20($sp)
    /* 128988 150FB4D8 AFB50024 */  sw         $s5, 0x24($sp)
    /* 12898C 150FB4DC AFB60028 */  sw         $s6, 0x28($sp)
    /* 128990 150FB4E0 AFB7002C */  sw         $s7, 0x2C($sp)
    /* 128994 150FB4E4 AFBE0030 */  sw         $fp, 0x30($sp)
    /* 128998 150FB4E8 AFBC0034 */  sw         $gp, 0x34($sp)
    /* 12899C 150FB4EC E7B40038 */  swc1       $f20, 0x38($sp)
    /* 1289A0 150FB4F0 E7B5003C */  swc1       $f21, 0x3C($sp)
    /* 1289A4 150FB4F4 E7B60040 */  swc1       $f22, 0x40($sp)
    /* 1289A8 150FB4F8 E7B70044 */  swc1       $f23, 0x44($sp)
    /* 1289AC 150FB4FC E7B80048 */  swc1       $f24, 0x48($sp)
    /* 1289B0 150FB500 E7B9004C */  swc1       $f25, 0x4C($sp)
    /* 1289B4 150FB504 E7BA0050 */  swc1       $f26, 0x50($sp)
    /* 1289B8 150FB508 E7BB0054 */  swc1       $f27, 0x54($sp)
    /* 1289BC 150FB50C E7BC0058 */  swc1       $f28, 0x58($sp)
    /* 1289C0 150FB510 E7BD005C */  swc1       $f29, 0x5C($sp)
    /* 1289C4 150FB514 E7BE0060 */  swc1       $f30, 0x60($sp)
    /* 1289C8 150FB518 E7BF0064 */  swc1       $f31, 0x64($sp)
    /* 1289CC 150FB51C AFBF0068 */  sw         $ra, 0x68($sp)
    /* 1289D0 150FB520 C4A00000 */  lwc1       $f0, 0x0($a1)
    /* 1289D4 150FB524 C4A10004 */  lwc1       $f1, 0x4($a1)
    /* 1289D8 150FB528 C4A20008 */  lwc1       $f2, 0x8($a1)
    /* 1289DC 150FB52C C4A3000C */  lwc1       $f3, 0xC($a1)
    /* 1289E0 150FB530 C4A40010 */  lwc1       $f4, 0x10($a1)
    /* 1289E4 150FB534 C4A50014 */  lwc1       $f5, 0x14($a1)
    /* 1289E8 150FB538 C4A60018 */  lwc1       $f6, 0x18($a1)
    /* 1289EC 150FB53C C4A7001C */  lwc1       $f7, 0x1C($a1)
    /* 1289F0 150FB540 C4A80020 */  lwc1       $f8, 0x20($a1)
    /* 1289F4 150FB544 C4A90024 */  lwc1       $f9, 0x24($a1)
    /* 1289F8 150FB548 C4AA0028 */  lwc1       $f10, 0x28($a1)
    /* 1289FC 150FB54C C4AB002C */  lwc1       $f11, 0x2C($a1)
    /* 128A00 150FB550 C4AC0030 */  lwc1       $f12, 0x30($a1)
    /* 128A04 150FB554 C4AD0034 */  lwc1       $f13, 0x34($a1)
    /* 128A08 150FB558 C4AE0038 */  lwc1       $f14, 0x38($a1)
    /* 128A0C 150FB55C C4AF003C */  lwc1       $f15, 0x3C($a1)
    /* 128A10 150FB560 3C10800E */  lui        $s0, %hi(D_800DBE80)
    /* 128A14 150FB564 8E10BE80 */  lw         $s0, %lo(D_800DBE80)($s0)
    /* 128A18 150FB568 24111F40 */  addiu      $s1, $zero, 0x1F40
    /* 128A1C 150FB56C 24080008 */  addiu      $t0, $zero, 0x8
    /* 128A20 150FB570 01110018 */  mult       $t0, $s1
    /* 128A24 150FB574 00008812 */  mflo       $s1
    /* 128A28 150FB578 02308821 */  addu       $s1, $s1, $s0
    /* 128A2C 150FB57C 44809000 */  mtc1       $zero, $f18
    /* 128A30 150FB580 3C08800C */  lui        $t0, %hi(D_800BE628)
    /* 128A34 150FB584 8D08E628 */  lw         $t0, %lo(D_800BE628)($t0)
    /* 128A38 150FB588 3C098008 */  lui        $t1, %hi(D_80082FA4)
    /* 128A3C 150FB58C 8D292FA4 */  lw         $t1, %lo(D_80082FA4)($t1)
    /* 128A40 150FB590 240A0180 */  addiu      $t2, $zero, 0x180
    /* 128A44 150FB594 012A0018 */  mult       $t1, $t2
    /* 128A48 150FB598 00004812 */  mflo       $t1
    /* 128A4C 150FB59C 01094020 */  add        $t0, $t0, $t1 /* handwritten instruction */
    /* 128A50 150FB5A0 C510000C */  lwc1       $f16, 0xC($t0)
    /* 128A54 150FB5A4 C5110010 */  lwc1       $f17, 0x10($t0)
    /* 128A58 150FB5A8 C5130004 */  lwc1       $f19, 0x4($t0)
    /* 128A5C 150FB5AC C5140008 */  lwc1       $f20, 0x8($t0)
    /* 128A60 150FB5B0 C515002C */  lwc1       $f21, 0x2C($t0)
    /* 128A64 150FB5B4 4610AD40 */  add.s      $f21, $f21, $f16
    /* 128A68 150FB5B8 C5160024 */  lwc1       $f22, 0x24($t0)
    /* 128A6C 150FB5BC 4611B580 */  add.s      $f22, $f22, $f17
    /* 128A70 150FB5C0 3C12FA00 */  lui        $s2, (0xFA000000 >> 16)
    /* 128A74 150FB5C4 36520000 */  ori        $s2, $s2, (0xFA000000 & 0xFFFF)
    /* 128A78 150FB5C8 3C13F600 */  lui        $s3, (0xF6000000 >> 16)
    /* 128A7C 150FB5CC 3C01434B */  lui        $at, (0x434B0000 >> 16)
    /* 128A80 150FB5D0 4481F800 */  mtc1       $at, $f31
    /* 128A84 150FB5D4 3C173F80 */  lui        $s7, (0x3F800000 >> 16)
    /* 128A88 150FB5D8 3C1EFFFF */  lui        $fp, (0xFFFFFF00 >> 16)
    /* 128A8C 150FB5DC 37DEFF00 */  ori        $fp, $fp, (0xFFFFFF00 & 0xFFFF)
    /* 128A90 150FB5E0 3C1CDAFB */  lui        $gp, (0xDAFBDC00 >> 16)
    /* 128A94 150FB5E4 379CDC00 */  ori        $gp, $gp, (0xDAFBDC00 & 0xFFFF)
    /* 128A98 150FB5E8 3C06CDD3 */  lui        $a2, (0xCDD3FF00 >> 16)
    /* 128A9C 150FB5EC 34C6FF00 */  ori        $a2, $a2, (0xCDD3FF00 & 0xFFFF)
    /* 128AA0 150FB5F0 3C07FFCD */  lui        $a3, (0xFFCDCD00 >> 16)
    /* 128AA4 150FB5F4 34E7CD00 */  ori        $a3, $a3, (0xFFCDCD00 & 0xFFFF)
    /* 128AA8 150FB5F8 24080001 */  addiu      $t0, $zero, 0x1
    /* 128AAC 150FB5FC 0008483C */  dsll32     $t1, $t0, 0
    /* 128AB0 150FB600 0128482F */  dsubu      $t1, $t1, $t0
    /* 128AB4 150FB604 03C9F024 */  and        $fp, $fp, $t1
    /* 128AB8 150FB608 0389E024 */  and        $gp, $gp, $t1
    /* 128ABC 150FB60C 00C93024 */  and        $a2, $a2, $t1
    /* 128AC0 150FB610 00E93824 */  and        $a3, $a3, $t1
    /* 128AC4 150FB614 0012403C */  dsll32     $t0, $s2, 0
    /* 128AC8 150FB618 03C8F025 */  or         $fp, $fp, $t0
    /* 128ACC 150FB61C 0388E025 */  or         $gp, $gp, $t0
    /* 128AD0 150FB620 00C83025 */  or         $a2, $a2, $t0
    /* 128AD4 150FB624 00E83825 */  or         $a3, $a3, $t0
    /* 128AD8 150FB628 24024000 */  addiu      $v0, $zero, 0x4000
    /* 128ADC 150FB62C 0002103C */  dsll32     $v0, $v0, 0
    /* 128AE0 150FB630 34424000 */  ori        $v0, $v0, 0x4000
    /* 128AE4 150FB634 24030004 */  addiu      $v1, $zero, 0x4
    /* 128AE8 150FB638 0003183C */  dsll32     $v1, $v1, 0
    /* 128AEC 150FB63C 34630004 */  ori        $v1, $v1, 0x4
    /* 128AF0 150FB640 30880008 */  andi       $t0, $a0, 0x8
    /* 128AF4 150FB644 11000003 */  beqz       $t0, .L150FB654
    /* 128AF8 150FB648 3C082000 */   lui       $t0, 0x2000
    /* 128AFC 150FB64C FC800000 */  sd         $zero, 0x0($a0)
    /* 128B00 150FB650 24840008 */  addiu      $a0, $a0, 0x8
  .L150FB654:
    /* 128B04 150FB654 00882025 */  or         $a0, $a0, $t0
    /* 128B08 150FB658 86140000 */  lh         $s4, 0x0($s0)
    /* 128B0C 150FB65C 86150002 */  lh         $s5, 0x2($s0)
    /* 128B10 150FB660 86160004 */  lh         $s6, 0x4($s0)
  .L150FB664:
    /* 128B14 150FB664 0014A400 */  sll        $s4, $s4, 16
    /* 128B18 150FB668 0015AC00 */  sll        $s5, $s5, 16
    /* 128B1C 150FB66C 0016B400 */  sll        $s6, $s6, 16
    /* 128B20 150FB670 4494C800 */  mtc1       $s4, $f25
    /* 128B24 150FB674 46191F82 */  mul.s      $f30, $f3, $f25
    /* 128B28 150FB678 4495D000 */  mtc1       $s5, $f26
    /* 128B2C 150FB67C 461A3DC2 */  mul.s      $f23, $f7, $f26
    /* 128B30 150FB680 4496D800 */  mtc1       $s6, $f27
    /* 128B34 150FB684 4617F780 */  add.s      $f30, $f30, $f23
    /* 128B38 150FB688 461B5DC2 */  mul.s      $f23, $f11, $f27
    /* 128B3C 150FB68C 86140008 */  lh         $s4, 0x8($s0)
    /* 128B40 150FB690 4617F780 */  add.s      $f30, $f30, $f23
    /* 128B44 150FB694 8615000A */  lh         $s5, 0xA($s0)
    /* 128B48 150FB698 461FF036 */  c.ole.s    $f30, $f31
    /* 128B4C 150FB69C 45030063 */  bc1tl      .L150FB82C
    /* 128B50 150FB6A0 26100008 */   addiu     $s0, $s0, 0x8
    /* 128B54 150FB6A4 46190702 */  mul.s      $f28, $f0, $f25
    /* 128B58 150FB6A8 00000000 */  nop
    /* 128B5C 150FB6AC 461A25C2 */  mul.s      $f23, $f4, $f26
    /* 128B60 150FB6B0 4617E700 */  add.s      $f28, $f28, $f23
    /* 128B64 150FB6B4 461B45C2 */  mul.s      $f23, $f8, $f27
    /* 128B68 150FB6B8 4617E700 */  add.s      $f28, $f28, $f23
    /* 128B6C 150FB6BC 4497C000 */  mtc1       $s7, $f24
    /* 128B70 150FB6C0 4610E702 */  mul.s      $f28, $f28, $f16
    /* 128B74 150FB6C4 461EC603 */  div.s      $f24, $f24, $f30
    /* 128B78 150FB6C8 4618E702 */  mul.s      $f28, $f28, $f24
    /* 128B7C 150FB6CC 4615E700 */  add.s      $f28, $f28, $f21
    /* 128B80 150FB6D0 4612E034 */  c.olt.s    $f28, $f18
    /* 128B84 150FB6D4 45010054 */  bc1t       .L150FB828
    /* 128B88 150FB6D8 4613E035 */   c.ult.s   $f28, $f19
    /* 128B8C 150FB6DC 45000052 */  bc1f       .L150FB828
    /* 128B90 150FB6E0 00000000 */   nop
    /* 128B94 150FB6E4 46190F42 */  mul.s      $f29, $f1, $f25
    /* 128B98 150FB6E8 00000000 */  nop
    /* 128B9C 150FB6EC 461A2DC2 */  mul.s      $f23, $f5, $f26
    /* 128BA0 150FB6F0 4617EF40 */  add.s      $f29, $f29, $f23
    /* 128BA4 150FB6F4 461B4DC2 */  mul.s      $f23, $f9, $f27
    /* 128BA8 150FB6F8 4617EF40 */  add.s      $f29, $f29, $f23
    /* 128BAC 150FB6FC 4611EF42 */  mul.s      $f29, $f29, $f17
    /* 128BB0 150FB700 00000000 */  nop
    /* 128BB4 150FB704 4618EF42 */  mul.s      $f29, $f29, $f24
    /* 128BB8 150FB708 461DB741 */  sub.s      $f29, $f22, $f29
    /* 128BBC 150FB70C 4612E834 */  c.olt.s    $f29, $f18
    /* 128BC0 150FB710 45010045 */  bc1t       .L150FB828
    /* 128BC4 150FB714 4614E835 */   c.ult.s   $f29, $f20
    /* 128BC8 150FB718 45000043 */  bc1f       .L150FB828
    /* 128BCC 150FB71C 00000000 */   nop
    /* 128BD0 150FB720 4600E5CD */  trunc.w.s  $f23, $f28
    /* 128BD4 150FB724 4600EE0D */  trunc.w.s  $f24, $f29
    /* 128BD8 150FB728 440CB800 */  mfc1       $t4, $f23
    /* 128BDC 150FB72C 440DC000 */  mfc1       $t5, $f24
    /* 128BE0 150FB730 4680BE60 */  cvt.s.w    $f25, $f23
    /* 128BE4 150FB734 4680C6A0 */  cvt.s.w    $f26, $f24
    /* 128BE8 150FB738 4619E641 */  sub.s      $f25, $f28, $f25
    /* 128BEC 150FB73C 4497B800 */  mtc1       $s7, $f23
    /* 128BF0 150FB740 461AEE81 */  sub.s      $f26, $f29, $f26
    /* 128BF4 150FB744 4619BF01 */  sub.s      $f28, $f23, $f25
    /* 128BF8 150FB748 461ABF41 */  sub.s      $f29, $f23, $f26
    /* 128BFC 150FB74C 258E0001 */  addiu      $t6, $t4, 0x1
    /* 128C00 150FB750 25AF0001 */  addiu      $t7, $t5, 0x1
    /* 128C04 150FB754 920B0007 */  lbu        $t3, 0x7($s0)
    /* 128C08 150FB758 92080006 */  lbu        $t0, 0x6($s0)
    /* 128C0C 150FB75C 448BD800 */  mtc1       $t3, $f27
    /* 128C10 150FB760 4680DEE0 */  cvt.s.w    $f27, $f27
    /* 128C14 150FB764 51000008 */  beql       $t0, $zero, .L150FB788
    /* 128C18 150FB768 00E0C025 */   or        $t8, $a3, $zero
    /* 128C1C 150FB76C 24010001 */  addiu      $at, $zero, 0x1
    /* 128C20 150FB770 51010005 */  beql       $t0, $at, .L150FB788
    /* 128C24 150FB774 00C0C025 */   or        $t8, $a2, $zero
    /* 128C28 150FB778 24010002 */  addiu      $at, $zero, 0x2
    /* 128C2C 150FB77C 51010002 */  beql       $t0, $at, .L150FB788
    /* 128C30 150FB780 0380C025 */   or        $t8, $gp, $zero
    /* 128C34 150FB784 03C0C025 */  or         $t8, $fp, $zero
  .L150FB788:
    /* 128C38 150FB788 461DDE02 */  mul.s      $f24, $f27, $f29
    /* 128C3C 150FB78C 000E4B80 */  sll        $t1, $t6, 14
    /* 128C40 150FB790 461CC5C2 */  mul.s      $f23, $f24, $f28
    /* 128C44 150FB794 02690821 */  addu       $at, $s3, $t1
    /* 128C48 150FB798 4600BDE4 */  cvt.w.s    $f23, $f23
    /* 128C4C 150FB79C 000F4880 */  sll        $t1, $t7, 2
    /* 128C50 150FB7A0 440BB800 */  mfc1       $t3, $f23
    /* 128C54 150FB7A4 030B4025 */  or         $t0, $t8, $t3
    /* 128C58 150FB7A8 FC880000 */  sd         $t0, 0x0($a0)
    /* 128C5C 150FB7AC 00295021 */  addu       $t2, $at, $t1
    /* 128C60 150FB7B0 000A503C */  dsll32     $t2, $t2, 0
    /* 128C64 150FB7B4 000C0B80 */  sll        $at, $t4, 14
    /* 128C68 150FB7B8 000D4080 */  sll        $t0, $t5, 2
    /* 128C6C 150FB7BC 00280821 */  addu       $at, $at, $t0
    /* 128C70 150FB7C0 01415025 */  or         $t2, $t2, $at
    /* 128C74 150FB7C4 FC8A0008 */  sd         $t2, 0x8($a0)
    /* 128C78 150FB7C8 4619C5C2 */  mul.s      $f23, $f24, $f25
    /* 128C7C 150FB7CC 4600BDE4 */  cvt.w.s    $f23, $f23
    /* 128C80 150FB7D0 440BB800 */  mfc1       $t3, $f23
    /* 128C84 150FB7D4 030B4025 */  or         $t0, $t8, $t3
    /* 128C88 150FB7D8 FC880010 */  sd         $t0, 0x10($a0)
    /* 128C8C 150FB7DC 0142502D */  daddu      $t2, $t2, $v0
    /* 128C90 150FB7E0 FC8A0018 */  sd         $t2, 0x18($a0)
    /* 128C94 150FB7E4 461ADE02 */  mul.s      $f24, $f27, $f26
    /* 128C98 150FB7E8 00000000 */  nop
    /* 128C9C 150FB7EC 4619C5C2 */  mul.s      $f23, $f24, $f25
    /* 128CA0 150FB7F0 4600BDE4 */  cvt.w.s    $f23, $f23
    /* 128CA4 150FB7F4 440BB800 */  mfc1       $t3, $f23
    /* 128CA8 150FB7F8 030B4025 */  or         $t0, $t8, $t3
    /* 128CAC 150FB7FC FC880020 */  sd         $t0, 0x20($a0)
    /* 128CB0 150FB800 0143502D */  daddu      $t2, $t2, $v1
    /* 128CB4 150FB804 FC8A0028 */  sd         $t2, 0x28($a0)
    /* 128CB8 150FB808 461CC5C2 */  mul.s      $f23, $f24, $f28
    /* 128CBC 150FB80C 4600BDE4 */  cvt.w.s    $f23, $f23
    /* 128CC0 150FB810 440BB800 */  mfc1       $t3, $f23
    /* 128CC4 150FB814 030B4025 */  or         $t0, $t8, $t3
    /* 128CC8 150FB818 FC880030 */  sd         $t0, 0x30($a0)
    /* 128CCC 150FB81C 0142502F */  dsubu      $t2, $t2, $v0
    /* 128CD0 150FB820 FC8A0038 */  sd         $t2, 0x38($a0)
    /* 128CD4 150FB824 24840040 */  addiu      $a0, $a0, 0x40
  .L150FB828:
    /* 128CD8 150FB828 26100008 */  addiu      $s0, $s0, 0x8
  .L150FB82C:
    /* 128CDC 150FB82C 5611FF8D */  bnel       $s0, $s1, .L150FB664
    /* 128CE0 150FB830 86160004 */   lh        $s6, 0x4($s0)
    /* 128CE4 150FB834 8FB00010 */  lw         $s0, 0x10($sp)
    /* 128CE8 150FB838 8FB10014 */  lw         $s1, 0x14($sp)
    /* 128CEC 150FB83C 8FB20018 */  lw         $s2, 0x18($sp)
    /* 128CF0 150FB840 8FB3001C */  lw         $s3, 0x1C($sp)
    /* 128CF4 150FB844 8FB40020 */  lw         $s4, 0x20($sp)
    /* 128CF8 150FB848 8FB50024 */  lw         $s5, 0x24($sp)
    /* 128CFC 150FB84C 8FB60028 */  lw         $s6, 0x28($sp)
    /* 128D00 150FB850 8FB7002C */  lw         $s7, 0x2C($sp)
    /* 128D04 150FB854 8FBE0030 */  lw         $fp, 0x30($sp)
    /* 128D08 150FB858 8FBC0034 */  lw         $gp, 0x34($sp)
    /* 128D0C 150FB85C C7B40038 */  lwc1       $f20, 0x38($sp)
    /* 128D10 150FB860 C7B5003C */  lwc1       $f21, 0x3C($sp)
    /* 128D14 150FB864 C7B60040 */  lwc1       $f22, 0x40($sp)
    /* 128D18 150FB868 C7B70044 */  lwc1       $f23, 0x44($sp)
    /* 128D1C 150FB86C C7B80048 */  lwc1       $f24, 0x48($sp)
    /* 128D20 150FB870 C7B9004C */  lwc1       $f25, 0x4C($sp)
    /* 128D24 150FB874 C7BA0050 */  lwc1       $f26, 0x50($sp)
    /* 128D28 150FB878 C7BB0054 */  lwc1       $f27, 0x54($sp)
    /* 128D2C 150FB87C C7BC0058 */  lwc1       $f28, 0x58($sp)
    /* 128D30 150FB880 C7BD005C */  lwc1       $f29, 0x5C($sp)
    /* 128D34 150FB884 C7BE0060 */  lwc1       $f30, 0x60($sp)
    /* 128D38 150FB888 C7BF0064 */  lwc1       $f31, 0x64($sp)
    /* 128D3C 150FB88C 8FBF0068 */  lw         $ra, 0x68($sp)
    /* 128D40 150FB890 27BD0070 */  addiu      $sp, $sp, 0x70
    /* 128D44 150FB894 30880008 */  andi       $t0, $a0, 0x8
    /* 128D48 150FB898 11000003 */  beqz       $t0, .L150FB8A8
    /* 128D4C 150FB89C 3C082000 */   lui       $t0, (0x20000000 >> 16)
    /* 128D50 150FB8A0 FC800000 */  sd         $zero, 0x0($a0)
    /* 128D54 150FB8A4 24840008 */  addiu      $a0, $a0, 0x8
  .L150FB8A8:
    /* 128D58 150FB8A8 00882026 */  xor        $a0, $a0, $t0
    /* 128D5C 150FB8AC 03E00008 */  jr         $ra
    /* 128D60 150FB8B0 00801025 */   or        $v0, $a0, $zero
endlabel func_150FB4C0
