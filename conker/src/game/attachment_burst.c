#include "game/attachment_position.h"

typedef struct {
    s32 baseCount;
    s32 countRange;
    CompositeEffectPosition position;
    f32 field14Base;
    f32 field18Range;
    f32 field1CBase;
    f32 field20Range;
    f32 radiusBase;
    f32 radiusRange;
    s16 firstBase;
    s16 firstRange;
    s16 secondBase;
    s16 secondRange;
    s32 headerByteBase;
    s32 headerByteRange;
    s16 headerShortBase;
    s16 headerShortRange;
    u16 field40;
    u8 fixed42;
    u8 fixed43;
    u8 fixed44;
    u8 byteBase45;
    u8 byteBase46;
    u8 byteBase47;
    u8 byteBase48;
    u8 byteRange49;
    u8 byteRange4A;
    u8 byteRange4B;
    u8 byteRange4C;
    u8 byteBase4D;
    u8 byteBase4E;
    u8 byteBase4F;
    u8 byteBase50;
    u8 byteRange51;
    u8 byteRange52;
    u8 byteRange53;
    u8 byteRange54;
    u8 byteBase55;
    u8 byteRange56;
    u8 fixed57;
    u8 fixed58;
    u8 padding59[3];
    s32 field5C;
    s32 field60;
    s16 field64;
    s16 field66;
    s16 field68;
    u8 field6A;
    u8 padding6B;
    f32 field6C;
    s8 field70;
    s8 field71;
    u8 privateTail72[2];
} CompositeEffectInput;

extern f32 D_800A1854, D_800A1858, D_800A185C;
void func_15152B38(CompositeEffectInput *, u8, s32);

/* Submit the fixed nine-plus-random composite effect at the attachment position. */
void func_150F0A24(CompositePositionStorage150F0A24 *position) {
    CompositeEffectInput packet;
    /* IDO pools the shared coefficient. Portable builds read the live value once. */
#if defined(__sgi) && !defined(__GNUC__)
    f32 coefficient = 14.88f;
#else
    f32 coefficient = D_800A1854;
#endif


    packet.baseCount=9;
    packet.countRange=6;
    packet.position=position->vector;
    packet.field14Base=coefficient;
    packet.field18Range=coefficient;
    packet.field1CBase=D_800A1858;
    packet.field20Range=D_800A185C;
    packet.radiusBase=39.0f;
    packet.radiusRange=35.0f;
    packet.firstBase=0;
    packet.firstRange=255;
    packet.secondBase=-31;
    packet.secondRange=80;
    packet.headerByteBase=3;
    packet.headerByteRange=4;
    packet.headerShortBase=20;
    packet.headerShortRange=30;
    packet.field40=1;
    packet.fixed42=4;
    packet.fixed43=2;
    packet.fixed44=3;
    packet.byteBase45=255;
    packet.byteBase46=255;
    packet.byteBase47=255;
    packet.byteBase48=255;
    packet.byteBase4D=255;
    packet.byteBase4E=255;
    packet.byteBase4F=255;
    packet.byteBase50=255;
    packet.byteBase55=255;
    packet.byteRange49=0;
    packet.byteRange4A=0;
    packet.byteRange4B=0;
    packet.byteRange4C=0;
    packet.byteRange51=0;
    packet.byteRange52=0;
    packet.byteRange53=0;
    packet.byteRange54=0;
    packet.byteRange56=0;
    packet.fixed57=3;
    packet.fixed58=36;
    packet.field5C=0x200005;
    packet.field60=0x60600;
    packet.field64=8;
    packet.field66=31;
    packet.field68=1;
    packet.field6A=0;
    packet.field70=-1;
    packet.field71=0;
    ((s8 *)packet.privateTail72)[0]=-1;
    ((s8 *)packet.privateTail72)[1]=-1;
    packet.field6C=1.0f;
    func_15152B38(&packet,255,1);
}
