#ifndef GEOMETRY_H
#define GEOMETRY_H

#include <PR/ultratypes.h>

typedef struct Vec2s {
    s16 x;
    s16 y;
} Vec2s;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Vec3i {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;

typedef s16 Mat3x3[9];

/* Rotation basis uses 0x1000 for one; world translations use signed fixed16.
 * Packed course collision coordinates and graphics vertices have their own
 * units; they must be converted before use as world translations. */
typedef struct Transform3D {
    /* 0x00 */ Mat3x3 rotation;
    /* 0x14 */ Vec3i translation;
} Transform3D;

#endif
