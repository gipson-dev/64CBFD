glabel func_150A7DF0
    /* D52A0 150A7DF0 27BDFFE0 */  addiu      $sp, $sp, -0x20
    /* D52A4 150A7DF4 AFBF0000 */  sw         $ra, 0x0($sp)
    /* D52A8 150A7DF8 E7B40004 */  swc1       $f20, 0x4($sp)
    /* D52AC 150A7DFC E7B60008 */  swc1       $f22, 0x8($sp)
    /* D52B0 150A7E00 E7B8000C */  swc1       $f24, 0xC($sp)
    /* D52B4 150A7E04 E7BA0010 */  swc1       $f26, 0x10($sp)
    /* D52B8 150A7E08 E7BC0014 */  swc1       $f28, 0x14($sp)
    /* D52BC 150A7E0C E7BE0018 */  swc1       $f30, 0x18($sp)
    /* D52C0 150A7E10 3C01800A */  lui        $at, %hi(D_8009F6B0)
    /* D52C4 150A7E14 C43EF6B0 */  lwc1       $f30, %lo(D_8009F6B0)($at)
    /* D52C8 150A7E18 4485C000 */  mtc1       $a1, $f24
    /* D52CC 150A7E1C 27BDFFF8 */  addiu      $sp, $sp, -0x8
    /* D52D0 150A7E20 4486D000 */  mtc1       $a2, $f26
    /* D52D4 150A7E24 AFA40000 */  sw         $a0, 0x0($sp)
    /* D52D8 150A7E28 4487E000 */  mtc1       $a3, $f28
    /* D52DC 150A7E2C 461EC602 */  mul.s      $f24, $f24, $f30
    /* D52E0 150A7E30 27BDFFF8 */  addiu      $sp, $sp, -0x8
    /* D52E4 150A7E34 0D411F00 */  jal        cosf
    /* D52E8 150A7E38 4600C306 */   mov.s     $f12, $f24
    /* D52EC 150A7E3C 27BD0008 */  addiu      $sp, $sp, 0x8
    /* D52F0 150A7E40 46000506 */  mov.s      $f20, $f0
    /* D52F4 150A7E44 27BDFFF8 */  addiu      $sp, $sp, -0x8
    /* D52F8 150A7E48 0D411F58 */  jal        sinf
    /* D52FC 150A7E4C 4600C306 */   mov.s     $f12, $f24
    /* D5300 150A7E50 27BD0008 */  addiu      $sp, $sp, 0x8
    /* D5304 150A7E54 46000586 */  mov.s      $f22, $f0
    /* D5308 150A7E58 461ED682 */  mul.s      $f26, $f26, $f30
    /* D530C 150A7E5C 27BDFFF8 */  addiu      $sp, $sp, -0x8
    /* D5310 150A7E60 0D411F00 */  jal        cosf
    /* D5314 150A7E64 4600D306 */   mov.s     $f12, $f26
    /* D5318 150A7E68 27BD0008 */  addiu      $sp, $sp, 0x8
    /* D531C 150A7E6C 46000606 */  mov.s      $f24, $f0
    /* D5320 150A7E70 27BDFFF8 */  addiu      $sp, $sp, -0x8
    /* D5324 150A7E74 0D411F58 */  jal        sinf
    /* D5328 150A7E78 4600D306 */   mov.s     $f12, $f26
    /* D532C 150A7E7C 27BD0008 */  addiu      $sp, $sp, 0x8
    /* D5330 150A7E80 46000686 */  mov.s      $f26, $f0
    /* D5334 150A7E84 461EE782 */  mul.s      $f30, $f28, $f30
    /* D5338 150A7E88 27BDFFF8 */  addiu      $sp, $sp, -0x8
    /* D533C 150A7E8C 0D411F00 */  jal        cosf
    /* D5340 150A7E90 4600F306 */   mov.s     $f12, $f30
    /* D5344 150A7E94 27BD0008 */  addiu      $sp, $sp, 0x8
    /* D5348 150A7E98 46000706 */  mov.s      $f28, $f0
    /* D534C 150A7E9C 27BDFFF8 */  addiu      $sp, $sp, -0x8
    /* D5350 150A7EA0 0D411F58 */  jal        sinf
    /* D5354 150A7EA4 4600F306 */   mov.s     $f12, $f30
    /* D5358 150A7EA8 27BD0008 */  addiu      $sp, $sp, 0x8
    /* D535C 150A7EAC 46000786 */  mov.s      $f30, $f0
    /* D5360 150A7EB0 8FA40000 */  lw         $a0, 0x0($sp)
    /* D5364 150A7EB4 27BD0008 */  addiu      $sp, $sp, 0x8
    /* D5368 150A7EB8 461CC002 */  mul.s      $f0, $f24, $f28
    /* D536C 150A7EBC 4600D107 */  neg.s      $f4, $f26
    /* D5370 150A7EC0 461EC082 */  mul.s      $f2, $f24, $f30
    /* D5374 150A7EC4 A4800006 */  sh         $zero, 0x6($a0)
    /* D5378 150A7EC8 461AB482 */  mul.s      $f18, $f22, $f26
    /* D537C 150A7ECC A480000E */  sh         $zero, 0xE($a0)
    /* D5380 150A7ED0 461C9182 */  mul.s      $f6, $f18, $f28
    /* D5384 150A7ED4 A4800016 */  sh         $zero, 0x16($a0)
    /* D5388 150A7ED8 461EA202 */  mul.s      $f8, $f20, $f30
    /* D538C 150A7EDC A4800018 */  sh         $zero, 0x18($a0)
    /* D5390 150A7EE0 46083181 */  sub.s      $f6, $f6, $f8
    /* D5394 150A7EE4 461E9202 */  mul.s      $f8, $f18, $f30
    /* D5398 150A7EE8 A480001A */  sh         $zero, 0x1A($a0)
    /* D539C 150A7EEC 461CA282 */  mul.s      $f10, $f20, $f28
    /* D53A0 150A7EF0 A480001C */  sh         $zero, 0x1C($a0)
    /* D53A4 150A7EF4 460A4200 */  add.s      $f8, $f8, $f10
    /* D53A8 150A7EF8 4618B282 */  mul.s      $f10, $f22, $f24
    /* D53AC 150A7EFC A4800026 */  sh         $zero, 0x26($a0)
    /* D53B0 150A7F00 461AA682 */  mul.s      $f26, $f20, $f26
    /* D53B4 150A7F04 A480002E */  sh         $zero, 0x2E($a0)
    /* D53B8 150A7F08 461CD302 */  mul.s      $f12, $f26, $f28
    /* D53BC 150A7F0C A4800036 */  sh         $zero, 0x36($a0)
    /* D53C0 150A7F10 461EB382 */  mul.s      $f14, $f22, $f30
    /* D53C4 150A7F14 A4800038 */  sh         $zero, 0x38($a0)
    /* D53C8 150A7F18 460E6300 */  add.s      $f12, $f12, $f14
    /* D53CC 150A7F1C 461ED382 */  mul.s      $f14, $f26, $f30
    /* D53D0 150A7F20 A480003A */  sh         $zero, 0x3A($a0)
    /* D53D4 150A7F24 461CB402 */  mul.s      $f16, $f22, $f28
    /* D53D8 150A7F28 A480003C */  sh         $zero, 0x3C($a0)
    /* D53DC 150A7F2C 46107381 */  sub.s      $f14, $f14, $f16
    /* D53E0 150A7F30 A480003E */  sh         $zero, 0x3E($a0)
    /* D53E4 150A7F34 4618A402 */  mul.s      $f16, $f20, $f24
    /* D53E8 150A7F38 3C014780 */  lui        $at, (0x47800000 >> 16)
    /* D53EC 150A7F3C 4481F000 */  mtc1       $at, $f30
    /* D53F0 150A7F40 24080001 */  addiu      $t0, $zero, 0x1
    /* D53F4 150A7F44 461E0002 */  mul.s      $f0, $f0, $f30
    /* D53F8 150A7F48 4600000D */  trunc.w.s  $f0, $f0
    /* D53FC 150A7F4C A4800018 */  sh         $zero, 0x18($a0)
    /* D5400 150A7F50 440A0000 */  mfc1       $t2, $f0
    /* D5404 150A7F54 461E1082 */  mul.s      $f2, $f2, $f30
    /* D5408 150A7F58 A48A0020 */  sh         $t2, 0x20($a0)
    /* D540C 150A7F5C 4600108D */  trunc.w.s  $f2, $f2
    /* D5410 150A7F60 000A5402 */  srl        $t2, $t2, 16
    /* D5414 150A7F64 440B1000 */  mfc1       $t3, $f2
    /* D5418 150A7F68 A48A0000 */  sh         $t2, 0x0($a0)
    /* D541C 150A7F6C 461E2102 */  mul.s      $f4, $f4, $f30
    /* D5420 150A7F70 A48B0022 */  sh         $t3, 0x22($a0)
    /* D5424 150A7F74 4600210D */  trunc.w.s  $f4, $f4
    /* D5428 150A7F78 000B5C02 */  srl        $t3, $t3, 16
    /* D542C 150A7F7C 440C2000 */  mfc1       $t4, $f4
    /* D5430 150A7F80 A48B0002 */  sh         $t3, 0x2($a0)
    /* D5434 150A7F84 461E3182 */  mul.s      $f6, $f6, $f30
    /* D5438 150A7F88 A48C0024 */  sh         $t4, 0x24($a0)
    /* D543C 150A7F8C 4600318D */  trunc.w.s  $f6, $f6
    /* D5440 150A7F90 000C6402 */  srl        $t4, $t4, 16
    /* D5444 150A7F94 440A3000 */  mfc1       $t2, $f6
    /* D5448 150A7F98 A48C0004 */  sh         $t4, 0x4($a0)
    /* D544C 150A7F9C 461E4202 */  mul.s      $f8, $f8, $f30
    /* D5450 150A7FA0 A48A0028 */  sh         $t2, 0x28($a0)
    /* D5454 150A7FA4 4600420D */  trunc.w.s  $f8, $f8
    /* D5458 150A7FA8 000A5402 */  srl        $t2, $t2, 16
    /* D545C 150A7FAC 440B4000 */  mfc1       $t3, $f8
    /* D5460 150A7FB0 A48A0008 */  sh         $t2, 0x8($a0)
    /* D5464 150A7FB4 461E5282 */  mul.s      $f10, $f10, $f30
    /* D5468 150A7FB8 A48B002A */  sh         $t3, 0x2A($a0)
    /* D546C 150A7FBC 4600528D */  trunc.w.s  $f10, $f10
    /* D5470 150A7FC0 000B5C02 */  srl        $t3, $t3, 16
    /* D5474 150A7FC4 440C5000 */  mfc1       $t4, $f10
    /* D5478 150A7FC8 A48B000A */  sh         $t3, 0xA($a0)
    /* D547C 150A7FCC 461E6302 */  mul.s      $f12, $f12, $f30
    /* D5480 150A7FD0 A48C002C */  sh         $t4, 0x2C($a0)
    /* D5484 150A7FD4 4600630D */  trunc.w.s  $f12, $f12
    /* D5488 150A7FD8 000C6402 */  srl        $t4, $t4, 16
    /* D548C 150A7FDC 440A6000 */  mfc1       $t2, $f12
    /* D5490 150A7FE0 A48C000C */  sh         $t4, 0xC($a0)
    /* D5494 150A7FE4 461E7382 */  mul.s      $f14, $f14, $f30
    /* D5498 150A7FE8 A48A0030 */  sh         $t2, 0x30($a0)
    /* D549C 150A7FEC 4600738D */  trunc.w.s  $f14, $f14
    /* D54A0 150A7FF0 000A5402 */  srl        $t2, $t2, 16
    /* D54A4 150A7FF4 440B7000 */  mfc1       $t3, $f14
    /* D54A8 150A7FF8 A48A0010 */  sh         $t2, 0x10($a0)
    /* D54AC 150A7FFC 461E8402 */  mul.s      $f16, $f16, $f30
    /* D54B0 150A8000 A48B0032 */  sh         $t3, 0x32($a0)
    /* D54B4 150A8004 4600840D */  trunc.w.s  $f16, $f16
    /* D54B8 150A8008 000B5C02 */  srl        $t3, $t3, 16
    /* D54BC 150A800C 440C8000 */  mfc1       $t4, $f16
    /* D54C0 150A8010 A48B0012 */  sh         $t3, 0x12($a0)
    /* D54C4 150A8014 A48C0034 */  sh         $t4, 0x34($a0)
    /* D54C8 150A8018 000C6402 */  srl        $t4, $t4, 16
    /* D54CC 150A801C A48C0014 */  sh         $t4, 0x14($a0)
    /* D54D0 150A8020 8FBF0000 */  lw         $ra, 0x0($sp)
    /* D54D4 150A8024 C7B40004 */  lwc1       $f20, 0x4($sp)
    /* D54D8 150A8028 C7B60008 */  lwc1       $f22, 0x8($sp)
    /* D54DC 150A802C C7B8000C */  lwc1       $f24, 0xC($sp)
    /* D54E0 150A8030 C7BA0010 */  lwc1       $f26, 0x10($sp)
    /* D54E4 150A8034 C7BC0014 */  lwc1       $f28, 0x14($sp)
    /* D54E8 150A8038 C7BE0018 */  lwc1       $f30, 0x18($sp)
    /* D54EC 150A803C 27BD0020 */  addiu      $sp, $sp, 0x20
    /* D54F0 150A8040 03E00008 */  jr         $ra
    /* D54F4 150A8044 A488001E */   sh        $t0, 0x1E($a0)
endlabel func_150A7DF0
