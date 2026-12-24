/*
 * Slots 3, 4 and 5 use the emitter extension's height. Slot 7 supplies 1000.
 * The horizontal delta opposes movement. Vertical movement is ignored.
 * Keep the 0.2f literal local so each owner binds its own retail constant.
 * IDO schedules the opening stores differently if they start at the top
 * of this include. Verify all four objects after changing the prologue.
 */
void EMIT_MOVING_PARTICLE(f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz, Emitter1513418C *emitter) {
    TrailParticleDescriptor descriptor;
    u8 *created;
    TrailParticlePayload payload;

    descriptor.color = 0x2F;
    descriptor.kind = 0xC01;
    descriptor.flags = 0x200005;
    descriptor.unused04 = 0;
    descriptor.channel[6] = 0;
    descriptor.channel[5] = 0;
    descriptor.channel[4] = 0;
    descriptor.channel[3] = 0;
    descriptor.channel[2] = 0;
    descriptor.channel[1] = 0;
    descriptor.channel[0] = 0;
    descriptor.unused10 = 0;
    descriptor.unused0c = 0;
    descriptor.alpha = 255;
    descriptor.zero22 = 0;
    descriptor.zero24 = 0.0f;
    descriptor.options = 0x3207;
    descriptor.variant0 = 5;
    descriptor.variant1 = 5;
    descriptor.variant2 = 4;
    descriptor.variant3 = -1;
    descriptor.position.x = x;
    descriptor.position.y = y;
    descriptor.velocity.x = 0.0f;
    descriptor.velocity.y = 0.0f;
    descriptor.velocity.z = 0.0f;
    descriptor.duration = 30;
    descriptor.count = 8;
    descriptor.position.z = z;
    payload.height = PARTICLE_HEIGHT;
    payload.firstRange = 4.0f;
    payload.firstRate = 0.25f;
    payload.first0 = 0;
    payload.first1 = 0;
    payload.second0 = 0;
    payload.second1 = 0;
    descriptor.delta.x = -dx * 0.2f;
    descriptor.delta.y = 0.0f;
    descriptor.delta.z = -dz * 0.2f;

    if (func_150ADA20() & 1) descriptor.options |= 0x40;
    if (func_150ADA20() & 1) descriptor.options |= 0x80;
    descriptor.randomSize = ((u32)func_150ADA20() % 51U) + 106;
    descriptor.channel[7] = ((u32)func_150ADA20() % 101U) + 100;
    descriptor.scale1 = func_150ADA68() * 62.0f + 41.0f;
    descriptor.scale0 = descriptor.scale1;
    payload.scale = descriptor.scale1;
    payload.first2 = (u32)func_150ADA20() % 5U + 4;
    payload.first3 = (u32)func_150ADA20() % 5U + 4;
    payload.firstX = (func_150ADA68() * 0.25f + PARTICLE_FIRST_X) * payload.scale;
    payload.firstY = (func_150ADA68() * 0.25f + PARTICLE_FIRST_Y) * payload.scale;
    payload.second2 = (u32)func_150ADA20() % 5U + 4;
    payload.second3 = (u32)func_150ADA20() % 5U + 4;
    payload.secondX = (func_150ADA68() * PARTICLE_SECOND_X_RANGE + PARTICLE_SECOND_X_BASE) * payload.scale;
    payload.secondY = (func_150ADA68() * PARTICLE_SECOND_Y_RANGE + PARTICLE_SECOND_Y_BASE) * payload.scale;
    descriptor.angle = (func_150ADA68() * 60.0f + 21.0f) * PARTICLE_ANGLE_SCALE;

    created = func_151303BC(&descriptor, 2, sizeof(payload));
    if (created != NULL) {
        memcpy(created + 0xA8, &payload, sizeof(payload));
    }
}

#undef EMIT_MOVING_PARTICLE
#undef PARTICLE_HEIGHT
#undef PARTICLE_FIRST_X
#undef PARTICLE_FIRST_Y
#undef PARTICLE_SECOND_X_RANGE
#undef PARTICLE_SECOND_X_BASE
#undef PARTICLE_SECOND_Y_RANGE
#undef PARTICLE_SECOND_Y_BASE
#undef PARTICLE_ANGLE_SCALE
