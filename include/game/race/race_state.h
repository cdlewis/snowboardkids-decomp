#ifndef RACE_STATE_H
#define RACE_STATE_H

#include "common.h"

typedef enum {
#include "generated/course_ids.inc"
} RaceCourseId;

typedef union {
    s16 signedValue;
    u16 unsignedValue;
} RaceCourseIndexValue;

typedef struct RaceCourseStartEntry {
    /* 0x00 */ s16 pathIndex;
    /* 0x02 */ s16 lapCount;
    /* 0x04 */ s16 liftExitSurfaceIndex;
    /* 0x06 */ u8 padding06[2];
    /* 0x08 */ Vec3i liftExitOrigin;
    /* 0x14 */ s16 liftExitObjectAngle;
    /* 0x16 */ s16 launchRampCourseObjectAngle;
    /* 0x18 */ s32 launchRampTargetX;
    /* 0x1C */ s32 launchRampTargetZ;
    /* 0x20 */ Vec3i launchRampOrigin;
    /* 0x2C */ Vec3i courseStartCameraPosition;
    /* 0x38 */ s16 positiveLookaheadSurfaceStartIndex;
    /* 0x3A */ s16 positiveLookaheadSurfaceEndIndex;
    /* 0x3C */ s16 finishLinePathIndex;
    /* 0x3E */ s16 maxSurfaceIndex; /* Inclusive maximum surface index, not a count. */
    /* 0x40 */ s32 startSurfaceTargetX;
    /* 0x44 */ s32 startSurfaceTargetZ;
} RaceCourseStartEntry;

typedef struct {
    /* 0x00 */ s8 active;
    /* 0x01 */ u8 pad1[0xB0 - 0x01];
} RacePlayerHudStatus;

typedef char RaceCourseStartEntrySizeCheck[(sizeof(RaceCourseStartEntry) == 0x48) ? 1 : -1];
typedef char RacePlayerHudStatusSizeCheck[(sizeof(RacePlayerHudStatus) == 0xB0) ? 1 : -1];

extern RaceCourseIndexValue gRaceCourseIndex;
extern RaceCourseStartEntry gRaceCourseStartEntries[RACE_COURSE_COUNT];
extern RacePlayerHudStatus gRacePlayerHudStatuses[];
extern u8 gRaceDemoPlaybackEnabled;
extern u8 gRaceResultState;
extern u8 gRaceRumbleEnabled;
extern u8 gRaceSplitscreenMode;
extern u8 gRaceTypeSelection;

#endif
