#ifndef RACE_MOTION_H
#define RACE_MOTION_H

#include "common.h"
#include "game/race/player/race_player_input.h"

#define RACE_MOTION_JOINT_COUNT 12
#define RACE_MOTION_FRAME_SAMPLE_COUNT 2
#define RACE_MOTION_DECODED_JOINT_FRAME_PADDING_COUNT 2
#define RACE_MOTION_DECODED_JOINT_FRAME_STRIDE (RACE_MOTION_JOINT_COUNT + RACE_MOTION_DECODED_JOINT_FRAME_PADDING_COUNT)
#define RACE_MOTION_PARTIAL_ANIMATION_JOINT_COUNT 5
#define RACE_MOTION_PARTIAL_ANIMATION_START_JOINT 6
#define RACE_MOTION_PACKED_JOINT_ROTATION_SKIP_BYTES 0x24
#define RACE_MOTION_PACKED_JOINT_ROTATION_PREFIX_COUNT 9
#define RACE_MOTION_MODEL_POSITION_FRAC_BITS 14

typedef struct RaceCourseSurfaceFace {
    u16 coord0;
    u16 coord1;
    u16 coord2;
    /* 17..24 displace riders along eight sector-relative directions. See
     * updateRacePlayer: yaw = pathAngle - (surfaceType - 17) * 0x200,
     * applied to local (0, 0, -0x2000) in fixed16 world units before velocity
     * is derived. stateFlags bit 0x200 suppresses this displacement. */
    s8 surfaceType;
    u8 skipFirstEdgeCheck;
} RaceCourseSurfaceFace;

/* Each asset 0x1B table has a u16 element count followed immediately by its
 * payload at offset 2; sizeof this struct includes padding and is not a stride.
 * Starting at the asset base, read count, then advance through count Vec3s,
 * count RaceCourseSurfaceFace, and count RaceCourseSurface entries in order.
 * Read each header count independently; maxSurfaceIndex is an inclusive maximum. */
typedef struct RaceMotionCountedTable {
    u16 count;
    u8 data[1];
} RaceMotionCountedTable;

typedef struct RaceCourseSurface {
    s16 neighborIndices[4]; /* Forward traversal uses slot 1; negative entries are boundaries. */
    s16 boundaryCoordIndices[4];
    s16 referenceCoordIndex;
    s16 pathAngle; /* 0x1000 per turn; yaw for spawn and directional surfaces. */
    u16 faceStartIndex;
    u16 faceEndIndex;
    u16 unused18;
    u16 edgeClampFlags;
} RaceCourseSurface;

typedef struct RaceMotionPackedJointRotation {
    s16 xy;
    s16 zAndFlags;
} RaceMotionPackedJointRotation;

typedef struct RaceMotionAnimationHeader {
    s16 frameCount;
} RaceMotionAnimationHeader;

typedef struct RaceMotionAnimationAsset {
    u16 animationOffsets[1];
} RaceMotionAnimationAsset;

typedef struct RaceMotionDecodedRootFrame {
    Vec3i position;
    Vec3i rotation;
} RaceMotionDecodedRootFrame;

typedef struct RaceMotionDecodedJointFrame {
    Vec3i joints[RACE_MOTION_JOINT_COUNT];
    Vec3i stridePadding[RACE_MOTION_DECODED_JOINT_FRAME_PADDING_COUNT];
} RaceMotionDecodedJointFrame;

typedef char RaceCourseSurfaceFaceSizeCheck[(sizeof(RaceCourseSurfaceFace) == 8) ? 1 : -1];
typedef char RaceCourseSurfaceSizeCheck[(sizeof(RaceCourseSurface) == 0x1C) ? 1 : -1];

extern Vec3i gRaceMotionJointDecodeFrameBuffer[];
extern volatile s32 gRaceMotionRotationDecodeFrameBuffer[];

extern s32 gRaceCourseCollisionAdjustedX;
extern s32 gRaceCourseCollisionAdjustedZ;
extern s32 gRaceCourseCollisionDeltaX;
extern s32 gRaceCourseCollisionDeltaZ;
extern s32 gRaceCourseCollisionEdgeDeltaX;
extern s32 gRaceCourseCollisionEdgeDeltaZ;
extern s32 gRaceCourseSurfaceAngleCos;
extern s32 gRaceCourseSurfaceAngleSin;
/* Payload pointers after the counted headers in asset 0x1B. Stored collision
 * coordinates become fixed16 positions via << 17: two world units per stored
 * unit. These are not graphics vertices. */
extern Vec3s *gRaceCourseSurfaceCoords;
extern RaceCourseSurfaceFace *gRaceCourseSurfaceFaces;
extern RaceCourseSurface *gRaceCourseSurfaces;
extern RaceMotionDecodedJointFrame gRaceMotionJointFrameBuffer[];
extern volatile s32 gRaceMotionRotationFrameBuffer[];

void initRaceCourseSurfaceData(void);
/* Local adjacency traversal from a nearby hint. All negative neighbors are
 * boundaries. An arbitrary distant hint (including zero) can return an unrelated
 * boundary surface; this is not a global nearest-surface search. */
s32 findRaceCourseSurfaceFromHint(s32 surfaceIndex, s32 x, s32 z);
s32 findRaceCourseSurfaceAtPoint(s32 x, s32 z);
void pushRaceCourseSurfaceBoundaryWithVelocity(s32 *velocityX, s32 *velocityZ, s32 radius);
void resolveRaceCourseSurfaceCollisionWithNormal(
    s32 surfaceIndex,
    s32 x,
    s32 z,
    s32 radius,
    s8 normalIndex,
    s32 *pushX,
    s32 *pushZ,
    s32 *velocityX,
    s32 *velocityZ
);
void resolveRaceCourseSurfaceCollisionWithVelocity(
    s32 surfaceIndex,
    s32 x,
    s32 z,
    s32 radius,
    s32 *pushX,
    s32 *pushZ,
    s32 *velocityX,
    s32 *velocityZ
);
void pushRaceCourseSurfaceBoundary(s32 radius);
void resolveRaceCourseSurfaceCollision(s32 surfaceIndex, s32 x, s32 z, s32 radius, s32 *pushX, s32 *pushZ);
/* Returns 0xC0000000 when no face supplies a height. Path tools should omit
 * unsupported ground segments rather than treat this sentinel as a height. */
s32 getRaceCourseSurfaceHeight(s32 surfaceIndex, s32 x, s32 z);
s32 getRaceCourseSurfaceType(s32 surfaceIndex, s32 x, s32 z);
u32 projectRaceCourseSurfaceProgress(s32 surfaceIndex, s32 x, s32 z);
void getRaceCourseSurfaceSpawnTransform(s32 surfaceIndex, s32 *x, s32 *y, s32 *z, s16 *angle);
/* Projects ahead, traverses to the target surface, and applies a smoothed offset.
 * cpuPathIndex selects the authored route; playerSlotIndex selects racer state.
 * Updates player path-offset smoothing and shared sine/cosine scratch as well as target outputs
 * on the ordinary branch (Animal Land offsets bypass the smoothing-state write).
 * The special start-entry pathIndex returns launchRampTargetX/Z directly. */
void getRaceCourseTargetPositionAhead(
    s32 surfaceIndex,
    s32 x,
    s32 z,
    s32 *targetX,
    s32 *targetZ,
    s32 cpuPathIndex,
    s32 playerSlotIndex
);
/* Authored route station in X/Z from surface reference position/angle and lateral
 * offset; a line through these stations does not predict actual CPU steering.
 * Writes shared angle scratch on the ordinary branch. The special start-entry
 * pathIndex returns startSurfaceTargetX/Z, distinct from the steering target. */
void getRaceCourseProgressPosition(s32 surfaceIndex, s32 *x, s32 *z, s32 cpuPathIndex);
/* Returns neighborIndices[1] exactly. Negative neighbors are boundaries; do not
 * close a route from its final station to its first without an explicit link. */
s16 getRaceCourseNextSurface(s32 surfaceIndex);
void setRaceMotionAnimation(RacePlayer *player, s32 animationIndex);
void loadRaceMotionAnimationFrame(RacePlayer *player);
void loadRaceMotionJointAnimationFrame(RacePlayer *player);
void interpolateRaceMotionAnimationFrame(RacePlayer *player, s32 animIndex, s32 frameTimer, s32 frameTimerReset);
void interpolateRaceMotionJointAnimationFrame(
    RacePlayer *player,
    s32 animationIndex,
    s32 frameTimer,
    s32 frameTimerReset
);
void blendRaceMotionJointAnimation(RacePlayer *player, s32 animationIndex, s32 blendTimer, s32 blendDuration);
void stepRaceMotionLoopingAnimation(RacePlayer *player);
void stepRaceMotionLoopingJointAnimation(RacePlayer *player);
s32 stepRaceMotionAnimationUntilEnd(RacePlayer *player);
s32 stepRaceMotionJointAnimationUntilEnd(RacePlayer *player);
void initRaceMotionModelParts(RacePlayer *player);

#endif
