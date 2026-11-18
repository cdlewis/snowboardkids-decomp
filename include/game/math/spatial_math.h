#ifndef SPATIAL_MATH_H
#define SPATIAL_MATH_H

#include "common.h"

s32 isPositionNearCurrentRaceViewportCamera(Vec3i *position);
/* X/Z deltas use the same units; returned angles use 0x1000 per turn.
 * The original arctangent table and quadrant handling determine rounding. */
s16 calculateFixedAngleFromDeltaXZ(s32 deltaX, s32 deltaZ);
s16 calculateFixedAngleBetweenXZPoints(s32 fromX, s32 fromZ, s32 toX, s32 toZ);

#endif
