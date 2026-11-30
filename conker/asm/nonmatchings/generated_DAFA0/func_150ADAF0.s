glabel func_150ADAF0
    /* DAFA0 150ADAF0 27BDFFB8 */  addiu      $sp, $sp, -0x48
    /* DAFA4 150ADAF4 3C01800D */  lui        $at, %hi(D_800D3858)
    /* DAFA8 150ADAF8 AC3D3858 */  sw         $sp, %lo(D_800D3858)($at)
    /* DAFAC 150ADAFC AFB00004 */  sw         $s0, 0x4($sp)
    /* DAFB0 150ADB00 AFBF0000 */  sw         $ra, 0x0($sp)
    /* DAFB4 150ADB04 AFBC0024 */  sw         $gp, 0x24($sp)
    /* DAFB8 150ADB08 AFBE0028 */  sw         $fp, 0x28($sp)
    /* DAFBC 150ADB0C E7B4002C */  swc1       $f20, 0x2C($sp)
    /* DAFC0 150ADB10 E7B60030 */  swc1       $f22, 0x30($sp)
    /* DAFC4 150ADB14 E7B80034 */  swc1       $f24, 0x34($sp)
    /* DAFC8 150ADB18 E7BA0038 */  swc1       $f26, 0x38($sp)
    /* DAFCC 150ADB1C E7BC003C */  swc1       $f28, 0x3C($sp)
    /* DAFD0 150ADB20 E7BE0040 */  swc1       $f30, 0x40($sp)
    /* DAFD4 150ADB24 00808025 */  or         $s0, $a0, $zero
    /* DAFD8 150ADB28 AFB50018 */  sw         $s5, 0x18($sp)
    /* DAFDC 150ADB2C 3C03800D */  lui        $v1, %hi(D_800D3860)
    /* DAFE0 150ADB30 24633860 */  addiu      $v1, $v1, %lo(D_800D3860)
    /* DAFE4 150ADB34 AFB40014 */  sw         $s4, 0x14($sp)
    /* DAFE8 150ADB38 247517FC */  addiu      $s5, $v1, 0x17FC
    /* DAFEC 150ADB3C AFB2000C */  sw         $s2, 0xC($sp)
    /* DAFF0 150ADB40 02A0A025 */  or         $s4, $s5, $zero
    /* DAFF4 150ADB44 9483000A */  lhu        $v1, 0xA($a0)
    /* DAFF8 150ADB48 AFB30010 */  sw         $s3, 0x10($sp)
    /* DAFFC 150ADB4C 00649021 */  addu       $s2, $v1, $a0
    /* DB000 150ADB50 94890008 */  lhu        $t1, 0x8($a0)
    /* DB004 150ADB54 01249821 */  addu       $s3, $t1, $a0
    /* DB008 150ADB58 AFB10008 */  sw         $s1, 0x8($sp)
    /* DB00C 150ADB5C 00052880 */  sll        $a1, $a1, 2
    /* DB010 150ADB60 3C038009 */  lui        $v1, %hi(jtbl_800885C0)
    /* DB014 150ADB64 246385C0 */  addiu      $v1, $v1, %lo(jtbl_800885C0)
    /* DB018 150ADB68 AFB6001C */  sw         $s6, 0x1C($sp)
    /* DB01C 150ADB6C 00651821 */  addu       $v1, $v1, $a1
    /* DB020 150ADB70 AFB70020 */  sw         $s7, 0x20($sp)
    /* DB024 150ADB74 8C630000 */  lw         $v1, 0x0($v1)
    /* DB028 150ADB78 3C01800D */  lui        $at, %hi(D_800D3840)
    /* DB02C 150ADB7C AC203840 */  sw         $zero, %lo(D_800D3840)($at)
    /* DB030 150ADB80 3C09800D */  lui        $t1, %hi(D_800D3844)
    /* DB034 150ADB84 25293844 */  addiu      $t1, $t1, %lo(D_800D3844)
    /* DB038 150ADB88 00600008 */  jr         $v1
    /* DB03C 150ADB8C AD200000 */   sw        $zero, 0x0($t1)
  jlabel .L150ADB90_game_data
    /* DB040 150ADB90 1000000C */  b          .L150ADBC4
    /* DB044 150ADB94 24910020 */   addiu     $s1, $a0, 0x20
  jlabel .L150ADB98_game_data
    /* DB048 150ADB98 948A000E */  lhu        $t2, 0xE($a0)
    /* DB04C 150ADB9C 10000009 */  b          .L150ADBC4
    /* DB050 150ADBA0 01448821 */   addu      $s1, $t2, $a0
  jlabel .L150ADBA4_game_data
    /* DB054 150ADBA4 948A0010 */  lhu        $t2, 0x10($a0)
    /* DB058 150ADBA8 10000006 */  b          .L150ADBC4
    /* DB05C 150ADBAC 01448821 */   addu      $s1, $t2, $a0
  jlabel .L150ADBB0_game_data
    /* DB060 150ADBB0 948A0012 */  lhu        $t2, 0x12($a0)
    /* DB064 150ADBB4 10000003 */  b          .L150ADBC4
    /* DB068 150ADBB8 01448821 */   addu      $s1, $t2, $a0
  jlabel .L150ADBBC_game_data
    /* DB06C 150ADBBC 948A0014 */  lhu        $t2, 0x14($a0)
    /* DB070 150ADBC0 01448821 */  addu       $s1, $t2, $a0
  .L150ADBC4:
    /* DB074 150ADBC4 96240000 */  lhu        $a0, 0x0($s1)
    /* DB078 150ADBC8 3C038008 */  lui        $v1, %hi(D_80087358)
    /* DB07C 150ADBCC 24637358 */  addiu      $v1, $v1, %lo(D_80087358)
    /* DB080 150ADBD0 26310002 */  addiu      $s1, $s1, 0x2
    /* DB084 150ADBD4 00807825 */  or         $t7, $a0, $zero
    /* DB088 150ADBD8 3084003F */  andi       $a0, $a0, 0x3F
    /* DB08C 150ADBDC 00805025 */  or         $t2, $a0, $zero
    /* DB090 150ADBE0 01435021 */  addu       $t2, $t2, $v1
    /* DB094 150ADBE4 91580000 */  lbu        $t8, 0x0($t2)
    /* DB098 150ADBE8 24010001 */  addiu      $at, $zero, 0x1
    /* DB09C 150ADBEC 53010086 */  beql       $t8, $at, .L150ADE08
    /* DB0A0 150ADBF0 00042080 */   sll       $a0, $a0, 2
    /* DB0A4 150ADBF4 31F9E000 */  andi       $t9, $t7, 0xE000
    /* DB0A8 150ADBF8 240A000D */  addiu      $t2, $zero, 0xD
    /* DB0AC 150ADBFC 0159C806 */  srlv       $t9, $t9, $t2
    /* DB0B0 150ADC00 31F60040 */  andi       $s6, $t7, 0x40
    /* DB0B4 150ADC04 240A0006 */  addiu      $t2, $zero, 0x6
    /* DB0B8 150ADC08 0156B006 */  srlv       $s6, $s6, $t2
    /* DB0BC 150ADC0C 03202825 */  or         $a1, $t9, $zero
    /* DB0C0 150ADC10 0019C880 */  sll        $t9, $t9, 2
    /* DB0C4 150ADC14 3C038009 */  lui        $v1, %hi(jtbl_800885D4)
    /* DB0C8 150ADC18 246385D4 */  addiu      $v1, $v1, %lo(jtbl_800885D4)
    /* DB0CC 150ADC1C 00791821 */  addu       $v1, $v1, $t9
    /* DB0D0 150ADC20 8C630000 */  lw         $v1, 0x0($v1)
    /* DB0D4 150ADC24 00600008 */  jr         $v1
    /* DB0D8 150ADC28 00000000 */   nop
  jlabel .L150ADC2C_game_data
    /* DB0DC 150ADC2C 26260000 */  addiu      $a2, $s1, 0x0
    /* DB0E0 150ADC30 16C00004 */  bnez       $s6, .L150ADC44
    /* DB0E4 150ADC34 00000000 */   nop
    /* DB0E8 150ADC38 26310002 */  addiu      $s1, $s1, 0x2
    /* DB0EC 150ADC3C 1000001A */  b          .L150ADCA8
    /* DB0F0 150ADC40 84CA0000 */   lh        $t2, 0x0($a2)
  .L150ADC44:
    /* DB0F4 150ADC44 88CA0000 */  lwl        $t2, 0x0($a2)
    /* DB0F8 150ADC48 26310004 */  addiu      $s1, $s1, 0x4
    /* DB0FC 150ADC4C 0000B025 */  or         $s6, $zero, $zero
    /* DB100 150ADC50 10000015 */  b          .L150ADCA8
    /* DB104 150ADC54 98CA0003 */   lwr       $t2, 0x3($a2)
  jlabel .L150ADC58_game_data
    /* DB108 150ADC58 3C06800D */  lui        $a2, %hi(D_800D3848)
    /* DB10C 150ADC5C 24C63848 */  addiu      $a2, $a2, %lo(D_800D3848)
    /* DB110 150ADC60 3C03800D */  lui        $v1, %hi(D_800D384C)
    /* DB114 150ADC64 2463384C */  addiu      $v1, $v1, %lo(D_800D384C)
    /* DB118 150ADC68 26310002 */  addiu      $s1, $s1, 0x2
    /* DB11C 150ADC6C 1000000E */  b          .L150ADCA8
    /* DB120 150ADC70 AC660000 */   sw        $a2, 0x0($v1)
  jlabel .L150ADC74_game_data
    /* DB124 150ADC74 862A0000 */  lh         $t2, 0x0($s1)
    /* DB128 150ADC78 26310002 */  addiu      $s1, $s1, 0x2
    /* DB12C 150ADC7C 028A3021 */  addu       $a2, $s4, $t2
    /* DB130 150ADC80 10000009 */  b          .L150ADCA8
    /* DB134 150ADC84 8CCA0000 */   lw        $t2, 0x0($a2)
  jlabel .L150ADC88_game_data
    /* DB138 150ADC88 862A0000 */  lh         $t2, 0x0($s1)
    /* DB13C 150ADC8C 26310002 */  addiu      $s1, $s1, 0x2
    /* DB140 150ADC90 024A3021 */  addu       $a2, $s2, $t2
    /* DB144 150ADC94 10000004 */  b          .L150ADCA8
    /* DB148 150ADC98 8CCA0000 */   lw        $t2, 0x0($a2)
  jlabel .L150ADC9C_game_data
    /* DB14C 150ADC9C 862A0000 */  lh         $t2, 0x0($s1)
    /* DB150 150ADCA0 26310002 */  addiu      $s1, $s1, 0x2
    /* DB154 150ADCA4 026A3021 */  addu       $a2, $s3, $t2
  .L150ADCA8:
    /* DB158 150ADCA8 24010002 */  addiu      $at, $zero, 0x2
    /* DB15C 150ADCAC 53010056 */  beql       $t8, $at, .L150ADE08
    /* DB160 150ADCB0 00042080 */   sll       $a0, $a0, 2
    /* DB164 150ADCB4 31F91C00 */  andi       $t9, $t7, 0x1C00
    /* DB168 150ADCB8 240C0008 */  addiu      $t4, $zero, 0x8
    /* DB16C 150ADCBC 0199C806 */  srlv       $t9, $t9, $t4
    /* DB170 150ADCC0 3C038009 */  lui        $v1, %hi(jtbl_800885F0)
    /* DB174 150ADCC4 246385F0 */  addiu      $v1, $v1, %lo(jtbl_800885F0)
    /* DB178 150ADCC8 00791821 */  addu       $v1, $v1, $t9
    /* DB17C 150ADCCC 8C630000 */  lw         $v1, 0x0($v1)
    /* DB180 150ADCD0 00600008 */  jr         $v1
    /* DB184 150ADCD4 00000000 */   nop
  jlabel .L150ADCD8_game_data
    /* DB188 150ADCD8 26270000 */  addiu      $a3, $s1, 0x0
    /* DB18C 150ADCDC 16C00004 */  bnez       $s6, .L150ADCF0
    /* DB190 150ADCE0 00000000 */   nop
    /* DB194 150ADCE4 26310002 */  addiu      $s1, $s1, 0x2
    /* DB198 150ADCE8 1000001B */  b          .L150ADD58
    /* DB19C 150ADCEC 84EB0000 */   lh        $t3, 0x0($a3)
  .L150ADCF0:
    /* DB1A0 150ADCF0 88EB0000 */  lwl        $t3, 0x0($a3)
    /* DB1A4 150ADCF4 26310004 */  addiu      $s1, $s1, 0x4
    /* DB1A8 150ADCF8 0000B025 */  or         $s6, $zero, $zero
    /* DB1AC 150ADCFC 10000016 */  b          .L150ADD58
    /* DB1B0 150ADD00 98EB0003 */   lwr       $t3, 0x3($a3)
  jlabel .L150ADD04_game_data
    /* DB1B4 150ADD04 3C07800D */  lui        $a3, %hi(D_800D3848)
    /* DB1B8 150ADD08 24E73848 */  addiu      $a3, $a3, %lo(D_800D3848)
    /* DB1BC 150ADD0C 3C03800D */  lui        $v1, %hi(D_800D384C)
    /* DB1C0 150ADD10 2463384C */  addiu      $v1, $v1, %lo(D_800D384C)
    /* DB1C4 150ADD14 26310002 */  addiu      $s1, $s1, 0x2
    /* DB1C8 150ADD18 AC670000 */  sw         $a3, 0x0($v1)
    /* DB1CC 150ADD1C 1000000E */  b          .L150ADD58
    /* DB1D0 150ADD20 8CEB0000 */   lw        $t3, 0x0($a3)
  jlabel .L150ADD24_game_data
    /* DB1D4 150ADD24 862B0000 */  lh         $t3, 0x0($s1)
    /* DB1D8 150ADD28 26310002 */  addiu      $s1, $s1, 0x2
    /* DB1DC 150ADD2C 028B3821 */  addu       $a3, $s4, $t3
    /* DB1E0 150ADD30 10000009 */  b          .L150ADD58
    /* DB1E4 150ADD34 8CEB0000 */   lw        $t3, 0x0($a3)
  jlabel .L150ADD38_game_data
    /* DB1E8 150ADD38 862B0000 */  lh         $t3, 0x0($s1)
    /* DB1EC 150ADD3C 26310002 */  addiu      $s1, $s1, 0x2
    /* DB1F0 150ADD40 024B3821 */  addu       $a3, $s2, $t3
    /* DB1F4 150ADD44 10000004 */  b          .L150ADD58
    /* DB1F8 150ADD48 8CEB0000 */   lw        $t3, 0x0($a3)
  jlabel .L150ADD4C_game_data
    /* DB1FC 150ADD4C 862B0000 */  lh         $t3, 0x0($s1)
    /* DB200 150ADD50 26310002 */  addiu      $s1, $s1, 0x2
    /* DB204 150ADD54 026B3821 */  addu       $a3, $s3, $t3
  .L150ADD58:
    /* DB208 150ADD58 24010003 */  addiu      $at, $zero, 0x3
    /* DB20C 150ADD5C 5301002A */  beql       $t8, $at, .L150ADE08
    /* DB210 150ADD60 00042080 */   sll       $a0, $a0, 2
    /* DB214 150ADD64 31F90380 */  andi       $t9, $t7, 0x380
    /* DB218 150ADD68 240C0005 */  addiu      $t4, $zero, 0x5
    /* DB21C 150ADD6C 0199C806 */  srlv       $t9, $t9, $t4
    /* DB220 150ADD70 3C038009 */  lui        $v1, %hi(jtbl_8008860C)
    /* DB224 150ADD74 2463860C */  addiu      $v1, $v1, %lo(jtbl_8008860C)
    /* DB228 150ADD78 00791821 */  addu       $v1, $v1, $t9
    /* DB22C 150ADD7C 8C630000 */  lw         $v1, 0x0($v1)
    /* DB230 150ADD80 00600008 */  jr         $v1
    /* DB234 150ADD84 00000000 */   nop
  jlabel .L150ADD88_game_data
    /* DB238 150ADD88 26280000 */  addiu      $t0, $s1, 0x0
    /* DB23C 150ADD8C 16C00004 */  bnez       $s6, .L150ADDA0
    /* DB240 150ADD90 00000000 */   nop
    /* DB244 150ADD94 26310002 */  addiu      $s1, $s1, 0x2
    /* DB248 150ADD98 1000001A */  b          .L150ADE04
    /* DB24C 150ADD9C 850C0000 */   lh        $t4, 0x0($t0)
  .L150ADDA0:
    /* DB250 150ADDA0 890C0000 */  lwl        $t4, 0x0($t0)
    /* DB254 150ADDA4 26310004 */  addiu      $s1, $s1, 0x4
    /* DB258 150ADDA8 0000B025 */  or         $s6, $zero, $zero
    /* DB25C 150ADDAC 10000015 */  b          .L150ADE04
    /* DB260 150ADDB0 990C0003 */   lwr       $t4, 0x3($t0)
  jlabel .L150ADDB4_game_data
    /* DB264 150ADDB4 3C08800D */  lui        $t0, %hi(D_800D3848)
    /* DB268 150ADDB8 25083848 */  addiu      $t0, $t0, %lo(D_800D3848)
    /* DB26C 150ADDBC 3C03800D */  lui        $v1, %hi(D_800D384C)
    /* DB270 150ADDC0 2463384C */  addiu      $v1, $v1, %lo(D_800D384C)
    /* DB274 150ADDC4 26310002 */  addiu      $s1, $s1, 0x2
    /* DB278 150ADDC8 AC680000 */  sw         $t0, 0x0($v1)
    /* DB27C 150ADDCC 1000000D */  b          .L150ADE04
    /* DB280 150ADDD0 8D0C0000 */   lw        $t4, 0x0($t0)
  jlabel .L150ADDD4_game_data
    /* DB284 150ADDD4 862C0000 */  lh         $t4, 0x0($s1)
    /* DB288 150ADDD8 26310002 */  addiu      $s1, $s1, 0x2
    /* DB28C 150ADDDC 028C4021 */  addu       $t0, $s4, $t4
    /* DB290 150ADDE0 10000008 */  b          .L150ADE04
    /* DB294 150ADDE4 8D0C0000 */   lw        $t4, 0x0($t0)
  jlabel .L150ADDE8_game_data
    /* DB298 150ADDE8 862C0000 */  lh         $t4, 0x0($s1)
    /* DB29C 150ADDEC 26310002 */  addiu      $s1, $s1, 0x2
    /* DB2A0 150ADDF0 024C4021 */  addu       $t0, $s2, $t4
    /* DB2A4 150ADDF4 10000003 */  b          .L150ADE04
    /* DB2A8 150ADDF8 8D0C0000 */   lw        $t4, 0x0($t0)
  jlabel .L150ADDFC_game_data
    /* DB2AC 150ADDFC 26310002 */  addiu      $s1, $s1, 0x2
    /* DB2B0 150ADE00 026C4021 */  addu       $t0, $s3, $t4
  .L150ADE04:
    /* DB2B4 150ADE04 00042080 */  sll        $a0, $a0, 2
  .L150ADE08:
    /* DB2B8 150ADE08 3C038009 */  lui        $v1, %hi(D_80088628)
    /* DB2BC 150ADE0C 24638628 */  addiu      $v1, $v1, %lo(D_80088628)
    /* DB2C0 150ADE10 00641821 */  addu       $v1, $v1, $a0
    /* DB2C4 150ADE14 8C630000 */  lw         $v1, 0x0($v1)
    /* DB2C8 150ADE18 96240000 */  lhu        $a0, 0x0($s1)
    /* DB2CC 150ADE1C 00600008 */  jr         $v1
    /* DB2D0 150ADE20 00000000 */   nop
    /* DB2D4 150ADE24 016C5820 */  add        $t3, $t3, $t4 /* handwritten instruction */
    /* DB2D8 150ADE28 1000FF66 */  b          .L150ADBC4
    /* DB2DC 150ADE2C ACCB0000 */   sw        $t3, 0x0($a2)
    /* DB2E0 150ADE30 016C5822 */  sub        $t3, $t3, $t4 /* handwritten instruction */
    /* DB2E4 150ADE34 1000FF63 */  b          .L150ADBC4
    /* DB2E8 150ADE38 ACCB0000 */   sw        $t3, 0x0($a2)
    /* DB2EC 150ADE3C 016C0018 */  mult       $t3, $t4
    /* DB2F0 150ADE40 00005812 */  mflo       $t3
    /* DB2F4 150ADE44 1000FF5F */  b          .L150ADBC4
    /* DB2F8 150ADE48 ACCB0000 */   sw        $t3, 0x0($a2)
    /* DB2FC 150ADE4C 016C001A */  div        $zero, $t3, $t4
    /* DB300 150ADE50 00005812 */  mflo       $t3
    /* DB304 150ADE54 1000FF5B */  b          .L150ADBC4
    /* DB308 150ADE58 ACCB0000 */   sw        $t3, 0x0($a2)
    /* DB30C 150ADE5C 016C001A */  div        $zero, $t3, $t4
    /* DB310 150ADE60 00005810 */  mfhi       $t3
    /* DB314 150ADE64 1000FF57 */  b          .L150ADBC4
    /* DB318 150ADE68 ACCB0000 */   sw        $t3, 0x0($a2)
    /* DB31C 150ADE6C 000B5822 */  neg        $t3, $t3 /* handwritten instruction */
    /* DB320 150ADE70 1000FF54 */  b          .L150ADBC4
    /* DB324 150ADE74 ACCB0000 */   sw        $t3, 0x0($a2)
    /* DB328 150ADE78 01605826 */  xor        $t3, $t3, $zero
    /* DB32C 150ADE7C 2D6B0001 */  sltiu      $t3, $t3, 0x1
    /* DB330 150ADE80 1000FF50 */  b          .L150ADBC4
    /* DB334 150ADE84 ACCB0000 */   sw        $t3, 0x0($a2)
    /* DB338 150ADE88 01605827 */  not        $t3, $t3
    /* DB33C 150ADE8C 1000FF4D */  b          .L150ADBC4
    /* DB340 150ADE90 ACCB0000 */   sw        $t3, 0x0($a2)
    /* DB344 150ADE94 016C5824 */  and        $t3, $t3, $t4
    /* DB348 150ADE98 1000FF4A */  b          .L150ADBC4
    /* DB34C 150ADE9C ACCB0000 */   sw        $t3, 0x0($a2)
    /* DB350 150ADEA0 016C5825 */  or         $t3, $t3, $t4
    /* DB354 150ADEA4 1000FF47 */  b          .L150ADBC4
    /* DB358 150ADEA8 ACCB0000 */   sw        $t3, 0x0($a2)
    /* DB35C 150ADEAC 016C5826 */  xor        $t3, $t3, $t4
    /* DB360 150ADEB0 1000FF44 */  b          .L150ADBC4
    /* DB364 150ADEB4 ACCB0000 */   sw        $t3, 0x0($a2)
    /* DB368 150ADEB8 018B5804 */  sllv       $t3, $t3, $t4
    /* DB36C 150ADEBC 1000FF41 */  b          .L150ADBC4
    /* DB370 150ADEC0 ACCB0000 */   sw        $t3, 0x0($a2)
    /* DB374 150ADEC4 018B5807 */  srav       $t3, $t3, $t4
    /* DB378 150ADEC8 1000FF3E */  b          .L150ADBC4
    /* DB37C 150ADECC ACCB0000 */   sw        $t3, 0x0($a2)
    /* DB380 150ADED0 000C6080 */  sll        $t4, $t4, 2
    /* DB384 150ADED4 00EC3821 */  addu       $a3, $a3, $t4
    /* DB388 150ADED8 8CEA0000 */  lw         $t2, 0x0($a3)
    /* DB38C 150ADEDC 1000FF39 */  b          .L150ADBC4
    /* DB390 150ADEE0 ACCA0000 */   sw        $t2, 0x0($a2)
    /* DB394 150ADEE4 000C6080 */  sll        $t4, $t4, 2
    /* DB398 150ADEE8 00EC3821 */  addu       $a3, $a3, $t4
    /* DB39C 150ADEEC 1000FF35 */  b          .L150ADBC4
    /* DB3A0 150ADEF0 ACEA0000 */   sw        $t2, 0x0($a3)
    /* DB3A4 150ADEF4 1000FF33 */  b          .L150ADBC4
    /* DB3A8 150ADEF8 ACCB0000 */   sw        $t3, 0x0($a2)
    /* DB3AC 150ADEFC 01408825 */  or         $s1, $t2, $zero
    /* DB3B0 150ADF00 1000FF30 */  b          .L150ADBC4
    /* DB3B4 150ADF04 02308821 */   addu      $s1, $s1, $s0
    /* DB3B8 150ADF08 1540FF2E */  bnez       $t2, .L150ADBC4
    /* DB3BC 150ADF0C 00000000 */   nop
    /* DB3C0 150ADF10 01608825 */  or         $s1, $t3, $zero
    /* DB3C4 150ADF14 1000FF2B */  b          .L150ADBC4
    /* DB3C8 150ADF18 02308821 */   addu      $s1, $s1, $s0
    /* DB3CC 150ADF1C 1140FF29 */  beqz       $t2, .L150ADBC4
    /* DB3D0 150ADF20 00000000 */   nop
    /* DB3D4 150ADF24 01608825 */  or         $s1, $t3, $zero
    /* DB3D8 150ADF28 1000FF26 */  b          .L150ADBC4
    /* DB3DC 150ADF2C 02308821 */   addu      $s1, $s1, $s0
    /* DB3E0 150ADF30 016C582A */  slt        $t3, $t3, $t4
    /* DB3E4 150ADF34 1000FF23 */  b          .L150ADBC4
    /* DB3E8 150ADF38 ACCB0000 */   sw        $t3, 0x0($a2)
    /* DB3EC 150ADF3C 018B582A */  slt        $t3, $t4, $t3
    /* DB3F0 150ADF40 1000FF20 */  b          .L150ADBC4
    /* DB3F4 150ADF44 ACCB0000 */   sw        $t3, 0x0($a2)
    /* DB3F8 150ADF48 018B582A */  slt        $t3, $t4, $t3
    /* DB3FC 150ADF4C 396B0001 */  xori       $t3, $t3, 0x1
    /* DB400 150ADF50 1000FF1C */  b          .L150ADBC4
    /* DB404 150ADF54 ACCB0000 */   sw        $t3, 0x0($a2)
    /* DB408 150ADF58 016C582A */  slt        $t3, $t3, $t4
    /* DB40C 150ADF5C 396B0001 */  xori       $t3, $t3, 0x1
    /* DB410 150ADF60 1000FF18 */  b          .L150ADBC4
    /* DB414 150ADF64 ACCB0000 */   sw        $t3, 0x0($a2)
    /* DB418 150ADF68 016C5826 */  xor        $t3, $t3, $t4
    /* DB41C 150ADF6C 2D6B0001 */  sltiu      $t3, $t3, 0x1
    /* DB420 150ADF70 1000FF14 */  b          .L150ADBC4
    /* DB424 150ADF74 ACCB0000 */   sw        $t3, 0x0($a2)
    /* DB428 150ADF78 016C5826 */  xor        $t3, $t3, $t4
    /* DB42C 150ADF7C 000B582B */  sltu       $t3, $zero, $t3
    /* DB430 150ADF80 1000FF10 */  b          .L150ADBC4
    /* DB434 150ADF84 ACCB0000 */   sw        $t3, 0x0($a2)
    /* DB438 150ADF88 22B5FFFC */  addi       $s5, $s5, -0x4 /* handwritten instruction */
    /* DB43C 150ADF8C 3C0B800D */  lui        $t3, %hi(D_800D3844)
    /* DB440 150ADF90 8D6B3844 */  lw         $t3, %lo(D_800D3844)($t3)
    /* DB444 150ADF94 256B0001 */  addiu      $t3, $t3, 0x1
    /* DB448 150ADF98 3C01800D */  lui        $at, %hi(D_800D3844)
    /* DB44C 150ADF9C AC2B3844 */  sw         $t3, %lo(D_800D3844)($at)
    /* DB450 150ADFA0 24010002 */  addiu      $at, $zero, 0x2
    /* DB454 150ADFA4 14A10003 */  bne        $a1, $at, .L150ADFB4
    /* DB458 150ADFA8 00000000 */   nop
    /* DB45C 150ADFAC 1000FF05 */  b          .L150ADBC4
    /* DB460 150ADFB0 AEA60000 */   sw        $a2, 0x0($s5)
  .L150ADFB4:
    /* DB464 150ADFB4 1000FF03 */  b          .L150ADBC4
    /* DB468 150ADFB8 AEAA0000 */   sw        $t2, 0x0($s5)
    /* DB46C 150ADFBC 3C0B800D */  lui        $t3, %hi(D_800D3844)
    /* DB470 150ADFC0 8D6B3844 */  lw         $t3, %lo(D_800D3844)($t3)
    /* DB474 150ADFC4 3C01800D */  lui        $at, %hi(D_800D3840)
    /* DB478 150ADFC8 AC2B3840 */  sw         $t3, %lo(D_800D3840)($at)
    /* DB47C 150ADFCC 24010006 */  addiu      $at, $zero, 0x6
    /* DB480 150ADFD0 54A10015 */  bnel       $a1, $at, .L150AE028
    /* DB484 150ADFD4 22B5FFFC */   addi      $s5, $s5, -0x4 /* handwritten instruction */
    /* DB488 150ADFD8 02A02025 */  or         $a0, $s5, $zero
    /* DB48C 150ADFDC 3C038009 */  lui        $v1, %hi(D_800886A4)
    /* DB490 150ADFE0 246386A4 */  addiu      $v1, $v1, %lo(D_800886A4)
    /* DB494 150ADFE4 000A5080 */  sll        $t2, $t2, 2
    /* DB498 150ADFE8 006A1821 */  addu       $v1, $v1, $t2
    /* DB49C 150ADFEC 8C630000 */  lw         $v1, 0x0($v1)
    /* DB4A0 150ADFF0 3C09800D */  lui        $t1, %hi(D_800D3844)
    /* DB4A4 150ADFF4 25293844 */  addiu      $t1, $t1, %lo(D_800D3844)
    /* DB4A8 150ADFF8 27BDFFF8 */  addiu      $sp, $sp, -0x8
    /* DB4AC 150ADFFC 0060F809 */  jalr       $v1
    /* DB4B0 150AE000 AD200000 */   sw        $zero, 0x0($t1)
    /* DB4B4 150AE004 27BD0008 */  addiu      $sp, $sp, 0x8
    /* DB4B8 150AE008 3C01800D */  lui        $at, %hi(D_800D3848)
    /* DB4BC 150AE00C AC223848 */  sw         $v0, %lo(D_800D3848)($at)
    /* DB4C0 150AE010 3C0D800D */  lui        $t5, %hi(D_800D3848)
    /* DB4C4 150AE014 25AD3848 */  addiu      $t5, $t5, %lo(D_800D3848)
    /* DB4C8 150AE018 3C09800D */  lui        $t1, %hi(D_800D384C)
    /* DB4CC 150AE01C 2529384C */  addiu      $t1, $t1, %lo(D_800D384C)
    /* DB4D0 150AE020 1000FEE8 */  b          .L150ADBC4
    /* DB4D4 150AE024 AD2D0000 */   sw        $t5, 0x0($t1)
  .L150AE028:
    /* DB4D8 150AE028 AEB10000 */  sw         $s1, 0x0($s5)
    /* DB4DC 150AE02C 3C01800D */  lui        $at, %hi(D_800D3844)
    /* DB4E0 150AE030 AC203844 */  sw         $zero, %lo(D_800D3844)($at)
    /* DB4E4 150AE034 01408825 */  or         $s1, $t2, $zero
    /* DB4E8 150AE038 1000FEE2 */  b          .L150ADBC4
    /* DB4EC 150AE03C 02308821 */   addu      $s1, $s1, $s0
    /* DB4F0 150AE040 22B5FFFC */  addi       $s5, $s5, -0x4 /* handwritten instruction */
    /* DB4F4 150AE044 AEB40000 */  sw         $s4, 0x0($s5)
    /* DB4F8 150AE048 02A0A025 */  or         $s4, $s5, $zero
    /* DB4FC 150AE04C 1000FEDD */  b          .L150ADBC4
    /* DB500 150AE050 02AAA822 */   sub       $s5, $s5, $t2 /* handwritten instruction */
    /* DB504 150AE054 01401025 */  or         $v0, $t2, $zero
    /* DB508 150AE058 3C0D800D */  lui        $t5, %hi(D_800D3848)
    /* DB50C 150AE05C 25AD3848 */  addiu      $t5, $t5, %lo(D_800D3848)
    /* DB510 150AE060 3C01800D */  lui        $at, %hi(D_800D3848)
    /* DB514 150AE064 AC223848 */  sw         $v0, %lo(D_800D3848)($at)
    /* DB518 150AE068 3C01800D */  lui        $at, %hi(D_800D384C)
    /* DB51C 150AE06C AC2D384C */  sw         $t5, %lo(D_800D384C)($at)
    /* DB520 150AE070 0280A825 */  or         $s5, $s4, $zero
    /* DB524 150AE074 8EB40000 */  lw         $s4, 0x0($s5)
    /* DB528 150AE078 22B50004 */  addi       $s5, $s5, 0x4 /* handwritten instruction */
    /* DB52C 150AE07C 8EB10000 */  lw         $s1, 0x0($s5)
    /* DB530 150AE080 22B50004 */  addi       $s5, $s5, 0x4 /* handwritten instruction */
    /* DB534 150AE084 3C03800D */  lui        $v1, %hi(D_800D3860)
    /* DB538 150AE088 24633860 */  addiu      $v1, $v1, %lo(D_800D3860)
    /* DB53C 150AE08C 3C01800D */  lui        $at, %hi(D_800D3840)
    /* DB540 150AE090 AC203840 */  sw         $zero, %lo(D_800D3840)($at)
    /* DB544 150AE094 246917FC */  addiu      $t1, $v1, 0x17FC
    /* DB548 150AE098 3C03800D */  lui        $v1, %hi(D_800D3844)
    /* DB54C 150AE09C 24633844 */  addiu      $v1, $v1, %lo(D_800D3844)
    /* DB550 150AE0A0 02A9082A */  slt        $at, $s5, $t1
    /* DB554 150AE0A4 1420FEC7 */  bnez       $at, .L150ADBC4
    /* DB558 150AE0A8 AC600000 */   sw        $zero, 0x0($v1)
  .L150AE0AC:
    /* DB55C 150AE0AC 8FBF0000 */  lw         $ra, 0x0($sp)
    /* DB560 150AE0B0 8FB00004 */  lw         $s0, 0x4($sp)
    /* DB564 150AE0B4 8FB10008 */  lw         $s1, 0x8($sp)
    /* DB568 150AE0B8 8FB2000C */  lw         $s2, 0xC($sp)
    /* DB56C 150AE0BC 8FB30010 */  lw         $s3, 0x10($sp)
    /* DB570 150AE0C0 8FB40014 */  lw         $s4, 0x14($sp)
    /* DB574 150AE0C4 8FB50018 */  lw         $s5, 0x18($sp)
    /* DB578 150AE0C8 8FB6001C */  lw         $s6, 0x1C($sp)
    /* DB57C 150AE0CC 8FB70020 */  lw         $s7, 0x20($sp)
    /* DB580 150AE0D0 8FBC0024 */  lw         $gp, 0x24($sp)
    /* DB584 150AE0D4 8FBE0028 */  lw         $fp, 0x28($sp)
    /* DB588 150AE0D8 C7B4002C */  lwc1       $f20, 0x2C($sp)
    /* DB58C 150AE0DC C7B60030 */  lwc1       $f22, 0x30($sp)
    /* DB590 150AE0E0 C7B80034 */  lwc1       $f24, 0x34($sp)
    /* DB594 150AE0E4 C7BA0038 */  lwc1       $f26, 0x38($sp)
    /* DB598 150AE0E8 C7BC003C */  lwc1       $f28, 0x3C($sp)
    /* DB59C 150AE0EC C7BE0040 */  lwc1       $f30, 0x40($sp)
    /* DB5A0 150AE0F0 03E00008 */  jr         $ra
    /* DB5A4 150AE0F4 27BD0048 */   addiu     $sp, $sp, 0x48
    /* DB5A8 150AE0F8 3C038009 */  lui        $v1, %hi(D_80088420)
    /* DB5AC 150AE0FC 24638420 */  addiu      $v1, $v1, %lo(D_80088420)
    /* DB5B0 150AE100 1000000F */  b          .L150AE140
    /* DB5B4 150AE104 00802825 */   or        $a1, $a0, $zero
    /* DB5B8 150AE108 3C038009 */  lui        $v1, %hi(D_8008845C)
    /* DB5BC 150AE10C 2463845C */  addiu      $v1, $v1, %lo(D_8008845C)
    /* DB5C0 150AE110 1000000B */  b          .L150AE140
    /* DB5C4 150AE114 00802825 */   or        $a1, $a0, $zero
    /* DB5C8 150AE118 8C850004 */  lw         $a1, 0x4($a0)
    /* DB5CC 150AE11C 3C038009 */  lui        $v1, %hi(D_80088498)
    /* DB5D0 150AE120 24638498 */  addiu      $v1, $v1, %lo(D_80088498)
    /* DB5D4 150AE124 10000006 */  b          .L150AE140
    /* DB5D8 150AE128 00803025 */   or        $a2, $a0, $zero
    /* DB5DC 150AE12C 8C850004 */  lw         $a1, 0x4($a0)
    /* DB5E0 150AE130 3C038009 */  lui        $v1, %hi(D_800884D4)
    /* DB5E4 150AE134 246384D4 */  addiu      $v1, $v1, %lo(D_800884D4)
    /* DB5E8 150AE138 10000001 */  b          .L150AE140
    /* DB5EC 150AE13C 00803025 */   or        $a2, $a0, $zero
  .L150AE140:
    /* DB5F0 150AE140 03E0B825 */  or         $s7, $ra, $zero
    /* DB5F4 150AE144 8C8A0000 */  lw         $t2, 0x0($a0)
    /* DB5F8 150AE148 314BF000 */  andi       $t3, $t2, 0xF000
    /* DB5FC 150AE14C 000B5B02 */  srl        $t3, $t3, 12
    /* DB600 150AE150 15600004 */  bnez       $t3, .L150AE164
    /* DB604 150AE154 00000000 */   nop
    /* DB608 150AE158 02E0F825 */  or         $ra, $s7, $zero
    /* DB60C 150AE15C 03E00008 */  jr         $ra
    /* DB610 150AE160 00001025 */   or        $v0, $zero, $zero
  .L150AE164:
    /* DB614 150AE164 256BFFFF */  addiu      $t3, $t3, -0x1
    /* DB618 150AE168 000B5880 */  sll        $t3, $t3, 2
    /* DB61C 150AE16C 006B1821 */  addu       $v1, $v1, $t3
    /* DB620 150AE170 8C630000 */  lw         $v1, 0x0($v1)
    /* DB624 150AE174 3C0BFFFF */  lui        $t3, (0xFFFF0FFF >> 16)
    /* DB628 150AE178 356B0FFF */  ori        $t3, $t3, (0xFFFF0FFF & 0xFFFF)
    /* DB62C 150AE17C 27BDFFF0 */  addiu      $sp, $sp, -0x10
    /* DB630 150AE180 0060F809 */  jalr       $v1
    /* DB634 150AE184 014B2024 */   and       $a0, $t2, $t3
    /* DB638 150AE188 02E0F825 */  or         $ra, $s7, $zero
    /* DB63C 150AE18C 03E00008 */  jr         $ra
    /* DB640 150AE190 27BD0010 */   addiu     $sp, $sp, 0x10
    /* DB644 150AE194 03E0B825 */  or         $s7, $ra, $zero
    /* DB648 150AE198 0D42B688 */  jal        func_150ADA20
    /* DB64C 150AE19C 8C8A0000 */   lw        $t2, 0x0($a0)
    /* DB650 150AE1A0 004A001B */  divu       $zero, $v0, $t2
    /* DB654 150AE1A4 02E0F825 */  or         $ra, $s7, $zero
    /* DB658 150AE1A8 03E00008 */  jr         $ra
    /* DB65C 150AE1AC 00001010 */   mfhi      $v0
    /* DB660 150AE1B0 3C0A800C */  lui        $t2, %hi(D_800BE9A0)
    /* DB664 150AE1B4 254AE9A0 */  addiu      $t2, $t2, %lo(D_800BE9A0)
    /* DB668 150AE1B8 03E00008 */  jr         $ra
    /* DB66C 150AE1BC 91420000 */   lbu       $v0, 0x0($t2)
    /* DB670 150AE1C0 8C8A0000 */  lw         $t2, 0x0($a0)
    /* DB674 150AE1C4 8C8B0004 */  lw         $t3, 0x4($a0)
    /* DB678 150AE1C8 014B001C */  dmult      $t2, $t3
    /* DB67C 150AE1CC 00005012 */  mflo       $t2
    /* DB680 150AE1D0 240B0010 */  addiu      $t3, $zero, 0x10
    /* DB684 150AE1D4 03E00008 */  jr         $ra
    /* DB688 150AE1D8 016A1016 */   dsrlv     $v0, $t2, $t3
    /* DB68C 150AE1DC 8C8A0000 */  lw         $t2, 0x0($a0)
    /* DB690 150AE1E0 8C8B0004 */  lw         $t3, 0x4($a0)
    /* DB694 150AE1E4 000A5438 */  dsll       $t2, $t2, 16
    /* DB698 150AE1E8 014B001E */  ddiv       $zero, $t2, $t3
    /* DB69C 150AE1EC 03E00008 */  jr         $ra
    /* DB6A0 150AE1F0 00001012 */   mflo      $v0
    /* DB6A4 150AE1F4 8C8A0000 */  lw         $t2, 0x0($a0)
    /* DB6A8 150AE1F8 01405825 */  or         $t3, $t2, $zero
    /* DB6AC 150AE1FC 3C0C800C */  lui        $t4, %hi(D_800BE9A0)
    /* DB6B0 150AE200 918CE9A0 */  lbu        $t4, %lo(D_800BE9A0)($t4)
    /* DB6B4 150AE204 05410005 */  bgez       $t2, .L150AE21C
    /* DB6B8 150AE208 016C5820 */   add       $t3, $t3, $t4 /* handwritten instruction */
    /* DB6BC 150AE20C 05600003 */  bltz       $t3, .L150AE21C
    /* DB6C0 150AE210 00000000 */   nop
    /* DB6C4 150AE214 03E00008 */  jr         $ra
    /* DB6C8 150AE218 00001025 */   or        $v0, $zero, $zero
  .L150AE21C:
    /* DB6CC 150AE21C 15400003 */  bnez       $t2, .L150AE22C
    /* DB6D0 150AE220 00000000 */   nop
    /* DB6D4 150AE224 03E00008 */  jr         $ra
    /* DB6D8 150AE228 24020001 */   addiu     $v0, $zero, 0x1
  .L150AE22C:
    /* DB6DC 150AE22C 03E00008 */  jr         $ra
    /* DB6E0 150AE230 01601025 */   or        $v0, $t3, $zero
    /* DB6E4 150AE234 8C8A0000 */  lw         $t2, 0x0($a0)
    /* DB6E8 150AE238 01405825 */  or         $t3, $t2, $zero
    /* DB6EC 150AE23C 3C0C800C */  lui        $t4, %hi(D_800BE9A0)
    /* DB6F0 150AE240 918CE9A0 */  lbu        $t4, %lo(D_800BE9A0)($t4)
    /* DB6F4 150AE244 29410002 */  slti       $at, $t2, 0x2
    /* DB6F8 150AE248 14200006 */  bnez       $at, .L150AE264
    /* DB6FC 150AE24C 016C5822 */   sub       $t3, $t3, $t4 /* handwritten instruction */
    /* DB700 150AE250 29610002 */  slti       $at, $t3, 0x2
    /* DB704 150AE254 10200003 */  beqz       $at, .L150AE264
    /* DB708 150AE258 00000000 */   nop
    /* DB70C 150AE25C 03E00008 */  jr         $ra
    /* DB710 150AE260 24020001 */   addiu     $v0, $zero, 0x1
  .L150AE264:
    /* DB714 150AE264 24010001 */  addiu      $at, $zero, 0x1
    /* DB718 150AE268 15410003 */  bne        $t2, $at, .L150AE278
    /* DB71C 150AE26C 00000000 */   nop
    /* DB720 150AE270 03E00008 */  jr         $ra
    /* DB724 150AE274 00001025 */   or        $v0, $zero, $zero
  .L150AE278:
    /* DB728 150AE278 03E00008 */  jr         $ra
    /* DB72C 150AE27C 01601025 */   or        $v0, $t3, $zero
endlabel func_150ADAF0
