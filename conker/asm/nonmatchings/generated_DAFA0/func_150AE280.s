glabel func_150AE280
    /* DB730 150AE280 3C0A800D */  lui        $t2, %hi(D_800D3858)
    /* DB734 150AE284 8D4A3858 */  lw         $t2, %lo(D_800D3858)($t2)
    /* DB738 150AE288 3C01800D */  lui        $at, %hi(D_800D3858)
    /* DB73C 150AE28C AC203858 */  sw         $zero, %lo(D_800D3858)($at)
    /* DB740 150AE290 1000FF86 */  b          .L150AE0AC
    /* DB744 150AE294 0140E825 */   or        $sp, $t2, $zero
endlabel func_150AE280
