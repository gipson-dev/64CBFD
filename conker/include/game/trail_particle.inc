/* Shared by trail slots 0 and 2. Each owner supplies its retail constants. */
typedef struct {
    f32 scale;
    u8 first0, first1, first2, first3;
    f32 firstX, firstY, firstRange, firstRate;
    u8 second0, second1, second2, second3;
    f32 secondX, secondY;
    u32 reserved24; /* Retail copies this word without initializing it. */
} TrailParticlePayload;

typedef struct {
    u32 flags, unused04;
    u16 kind, randomSize;
    u32 unused0c, unused10;
    u8 channel[8];
    u8 alpha, color;
    s16 duration, count, zero22;
    f32 zero24, scale0, scale1;
    Position161520 position, velocity, delta;
    f32 angle;
    u32 options, untouched5c;
    u8 variant0, variant1, variant2;
    s8 variant3;
    u8 untouched64[12];
} TrailParticleDescriptor;

s32 func_150ADA20(void);
f32 func_150ADA68(void);
void *func_151303BC(void *, u8, s32);

/* Emit a particle at the sampled point along the trail segment. */
void EMIT_TRAIL(Position161520 *a, Position161520 *b, Position161520 *velocityA,
                Position161520 *velocityB, f32 elapsed, Trail161520 *trail) {
    struct {
        TrailParticlePayload payload;
        u32 gap;
        TrailParticleDescriptor descriptor;
    } local;
    u8 *created;

    local.descriptor.color = 0x2F;
    local.descriptor.kind = 0xC01;
    local.descriptor.flags = 0x200005;
    local.descriptor.unused04 = 0;
    local.descriptor.channel[6] = 0;
    local.descriptor.channel[5] = 0;
    local.descriptor.channel[4] = 0;
    local.descriptor.channel[3] = 0;
    local.descriptor.channel[2] = 0;
    local.descriptor.channel[1] = 0;
    local.descriptor.channel[0] = 0;
    local.descriptor.unused10 = 0;
    local.descriptor.unused0c = 0;
    local.descriptor.alpha = 255;
    local.descriptor.zero22 = 0;
    local.descriptor.zero24 = 0.0f;
    local.descriptor.options = 0x1207;
    local.descriptor.variant0 = 5;
    local.descriptor.variant1 = 5;
    local.descriptor.variant2 = 4;
    local.descriptor.variant3 = -1;
    local.descriptor.velocity.x = 0.0f;
    local.descriptor.velocity.y = 0.0f;
    local.descriptor.velocity.z = 0.0f;
    local.descriptor.duration = 20;
    local.descriptor.count = 12;
    local.payload.first0 = 0;
    local.payload.first1 = 0;
    local.payload.second0 = 0;
    local.payload.second1 = 0;
    local.payload.firstRange = 3.5f;
    local.payload.firstRate = TRAIL_FIRST_RATE;
    local.descriptor.delta.x = (b->x - a->x) * trail->value;
    local.descriptor.delta.y = (b->y - a->y) * trail->value;
    local.descriptor.delta.z = (b->z - a->z) * trail->value;
    local.descriptor.position = *a;
    local.descriptor.position.x += local.descriptor.delta.x * elapsed;
    local.descriptor.position.y += local.descriptor.delta.y * elapsed;
    local.descriptor.position.z += local.descriptor.delta.z * elapsed;

    if (func_150ADA20() & 1) local.descriptor.options |= 0x40;
    if (func_150ADA20() & 1) local.descriptor.options |= 0x80;
    local.descriptor.randomSize = ((u32)func_150ADA20() % 51U) + 50;
    local.descriptor.channel[7] = ((u32)func_150ADA20() % 101U) + 100;
    local.descriptor.scale1 = func_150ADA68() * 39.0f + 31.0f;
    local.descriptor.scale0 = local.descriptor.scale1;
    local.payload.scale = local.descriptor.scale1;
    local.payload.first2 = (u32)func_150ADA20() % 5U + 4;
    local.payload.first3 = (u32)func_150ADA20() % 5U + 4;
    local.payload.firstX = (func_150ADA68() * 0.25f + TRAIL_FIRST_X) * local.payload.scale;
    local.payload.firstY = (func_150ADA68() * 0.25f + TRAIL_FIRST_Y) * local.payload.scale;
    local.payload.second2 = (u32)func_150ADA20() % 5U + 4;
    local.payload.second3 = (u32)func_150ADA20() % 5U + 4;
    local.payload.secondX = (func_150ADA68() * TRAIL_SECOND_X_RANGE + TRAIL_SECOND_X_BASE) * local.payload.scale;
    local.payload.secondY = (func_150ADA68() * TRAIL_SECOND_Y_RANGE + TRAIL_SECOND_Y_BASE) * local.payload.scale;
    local.descriptor.angle = (func_150ADA68() * 70.0f + 73.0f) * TRAIL_ANGLE_SCALE;
    created = func_151303BC(&local.descriptor, 2, sizeof(local.payload));
    if (created != NULL) {
        memcpy(created + 0xA8, &local.payload, sizeof(local.payload));
    }
}

#undef EMIT_TRAIL
#undef TRAIL_FIRST_RATE
#undef TRAIL_FIRST_X
#undef TRAIL_FIRST_Y
#undef TRAIL_SECOND_X_RANGE
#undef TRAIL_SECOND_X_BASE
#undef TRAIL_SECOND_Y_RANGE
#undef TRAIL_SECOND_Y_BASE
#undef TRAIL_ANGLE_SCALE
