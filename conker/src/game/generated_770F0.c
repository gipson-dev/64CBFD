#include <ultra64.h>

/* Quaternion operations from asm/770F0.s. */

void func_15049C40(f32 *arg0, f32 *arg1) {
    f32 dot = arg0[0] * arg1[0] + arg0[1] * arg1[1] +
              arg0[2] * arg1[2] + arg0[3] * arg1[3];

    if (dot < 0.0f) {
        arg1[0] = -arg1[0];
        arg1[1] = -arg1[1];
        arg1[2] = -arg1[2];
        arg1[3] = -arg1[3];
    }
}

typedef struct { s32 v[3]; } QuaternionNext770F0;
extern const QuaternionNext770F0 D_80085FF0;
extern const f32 D_80099090;
f32 sqrtf(f32);

#pragma function sqrtf

/* Recover a scalar-first quaternion from the matrix's rotation block. */
void func_15049CB8(f32 matrix[4][4], f32 *quaternion) {
    f32 trace;
    f32 root;
    f32 scale;
    s32 i;
    s32 j;
    QuaternionNext770F0 next;

    trace = (matrix[0][0] + matrix[1][1]) + matrix[2][2] + 1.0f;
    if (trace > D_80099090) {
        root = sqrtf(trace);
        scale = 0.5f / root;
        quaternion[0] = root * 0.5f;
        quaternion[1] = (matrix[1][2] - matrix[2][1]) * scale;
        quaternion[2] = (matrix[2][0] - matrix[0][2]) * scale;
        quaternion[3] = (matrix[0][1] - matrix[1][0]) * scale;
        /* Keep the return-address reload in the trace branch delay slot. */
        goto traceComplete;
traceComplete:
        return;
    } else {
        s32 k;

        next = D_80085FF0;
        /* On a tie, retain the earlier axis. The table cycles X, Y, Z. */
        i = 0;
        if (matrix[0][0] < matrix[1][1]) {
            i = 1;
        }
        if (matrix[i][i] < matrix[2][2]) {
            i = 2;
        }
        j = next.v[i];
        k = next.v[j];
        root = sqrtf((matrix[i][i] - matrix[j][j]) - matrix[k][k] + 1.0f);
        scale = 0.5f / root;
        quaternion[i + 1] = root * 0.5f;
        quaternion[0] = (matrix[j][k] - matrix[k][j]) * scale;
        quaternion[j + 1] = (matrix[i][j] + matrix[j][i]) * scale;
        quaternion[k + 1] = (matrix[i][k] + matrix[k][i]) * scale;
    }
}

#pragma intrinsic (sqrtf)

extern f32 D_80099094, D_80099098;
f32 func_15048360(f32);
f32 sinf(f32);

/* Interpolate four quaternion components, using linear blends near either pole. */
void func_15049EDC(f32 *from, f32 *to, f32 t, f32 *out) {
    f32 dotOrAngle;
    f32 remaining;

    dotOrAngle = (from[0] * to[0] + from[1] * to[1] + from[2] * to[2]) +
        from[3] * to[3];
    if (dotOrAngle < D_80099094) {
        remaining = 1.0f - t;
        out[0] = remaining * from[0] - to[0] * t;
        out[1] = remaining * from[1] - to[1] * t;
        out[2] = remaining * from[2] - to[2] * t;
        out[3] = remaining * from[3] - to[3] * t;
    } else if (dotOrAngle <= D_80099098) {
        f32 fromAngle;
        f32 toAngle;
        f32 denominator;
        f32 fromWeight;
        f32 toWeight;

        dotOrAngle = func_15048360(dotOrAngle);
        fromAngle = (1.0f - t) * dotOrAngle;
        toAngle = t * dotOrAngle;
        denominator = sinf(dotOrAngle);
        fromWeight = sinf(fromAngle) / denominator;
        toWeight = sinf(toAngle) / denominator;
        out[0] = fromWeight * from[0] + to[0] * toWeight;
        out[1] = fromWeight * from[1] + to[1] * toWeight;
        out[2] = fromWeight * from[2] + to[2] * toWeight;
        out[3] = fromWeight * from[3] + to[3] * toWeight;
    } else {
        remaining = 1.0f - t;
        out[0] = remaining * from[0] + to[0] * t;
        out[1] = remaining * from[1] + to[1] * t;
        out[2] = remaining * from[2] + to[2] * t;
        out[3] = remaining * from[3] + to[3] * t;
    }
}

/* Write a scalar-first quaternion's rotation while preserving translation. */
void func_1504A140(f32 *quaternion, f32 *matrix) {
    f32 scale = 2.0f / (((quaternion[0] * quaternion[0] +
        quaternion[1] * quaternion[1]) + quaternion[2] * quaternion[2]) +
        quaternion[3] * quaternion[3]);
    f32 scaledX = quaternion[1] * scale;
    f32 scaledY = quaternion[2] * scale;
    f32 scaledZ = quaternion[3] * scale;
    f32 wx = quaternion[0] * scaledX;
    f32 wy = quaternion[0] * scaledY;
    f32 wz = quaternion[0] * scaledZ;
    f32 xx = quaternion[1] * scaledX;
    f32 xy = quaternion[1] * scaledY;
    f32 xz = quaternion[1] * scaledZ;
    f32 yy = quaternion[2] * scaledY;
    f32 yz = quaternion[2] * scaledZ;
    f32 zz = quaternion[3] * scaledZ;

    matrix[0] = 1.0f - (yy + zz);
    matrix[1] = xy + wz;
    matrix[2] = xz - wy;
    matrix[4] = xy - wz;
    matrix[5] = 1.0f - (xx + zz);
    matrix[6] = yz + wx;
    matrix[8] = xz + wy;
    matrix[9] = yz - wx;
    matrix[10] = 1.0f - (xx + yy);
    matrix[3] = 0.0f;
    matrix[7] = 0.0f;
    matrix[11] = 0.0f;
    matrix[15] = 1.0f;
}
