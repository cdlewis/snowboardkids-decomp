#include "game/race/race_state.h"
#include "game/engine/game_task_scheduler.h"
#include "common.h"
#include "game/math/fixed_point_math.h"
#include "game/race/motion/race_motion.h"
#include "game/race/player/race_player_progress.h"
#include "game/race/ui/race_hud.h"

#if defined(VERSION_US)
#define RANK_ARROW_DISTANCE 0x03800000
#define RANK_ARROW_NEGATIVE_LIMIT ((s32)0xFC800001)
#else
#define RANK_ARROW_DISTANCE 0x04000000
#define RANK_ARROW_NEGATIVE_LIMIT ((s32)0xFC000001)
#endif

#if defined(VERSION_JP)
#define SINGLE_PLAYER_RANK_INDEX(order, index) (index)
#else
#define SINGLE_PLAYER_RANK_INDEX(order, index) ((order)[index])
#endif

char gRacePlayerProgressUnusedData[4] = "\t\t\t";

/* Indexed by course, authored route, then surface. Routes 0 and 1 share
 * a table in each course; four selectors need not describe four distinct lines. */
s8 *gRaceCoursePlayerPathOffsetTables[40] = {
    (s8 *)&gRaceCoursePlayerPathOffsetData[0x002], (s8 *)&gRaceCoursePlayerPathOffsetData[0x002], (s8 *)&gRaceCoursePlayerPathOffsetData[0x030], (s8 *)&gRaceCoursePlayerPathOffsetData[0x05E],
    (s8 *)&gRaceCoursePlayerPathOffsetData[0x08C], (s8 *)&gRaceCoursePlayerPathOffsetData[0x08C], (s8 *)&gRaceCoursePlayerPathOffsetData[0x0B4], (s8 *)&gRaceCoursePlayerPathOffsetData[0x0DC],
    (s8 *)&gRaceCoursePlayerPathOffsetData[0x104], (s8 *)&gRaceCoursePlayerPathOffsetData[0x104], (s8 *)&gRaceCoursePlayerPathOffsetData[0x136], (s8 *)&gRaceCoursePlayerPathOffsetData[0x168],
    (s8 *)&gRaceCoursePlayerPathOffsetData[0x19A], (s8 *)&gRaceCoursePlayerPathOffsetData[0x19A], (s8 *)&gRaceCoursePlayerPathOffsetData[0x1E4], (s8 *)&gRaceCoursePlayerPathOffsetData[0x22E],
    (s8 *)&gRaceCoursePlayerPathOffsetData[0x278], (s8 *)&gRaceCoursePlayerPathOffsetData[0x278], (s8 *)&gRaceCoursePlayerPathOffsetData[0x2AD], (s8 *)&gRaceCoursePlayerPathOffsetData[0x2E2],
    (s8 *)&gRaceCoursePlayerPathOffsetData[0x317], (s8 *)&gRaceCoursePlayerPathOffsetData[0x317], (s8 *)&gRaceCoursePlayerPathOffsetData[0x369], (s8 *)&gRaceCoursePlayerPathOffsetData[0x3BB],
    (s8 *)&gRaceCoursePlayerPathOffsetData[0x40D], (s8 *)&gRaceCoursePlayerPathOffsetData[0x40D], (s8 *)&gRaceCoursePlayerPathOffsetData[0x44D], (s8 *)&gRaceCoursePlayerPathOffsetData[0x48D],
    (s8 *)&gRaceCoursePlayerPathOffsetData[0x002], (s8 *)&gRaceCoursePlayerPathOffsetData[0x002], (s8 *)&gRaceCoursePlayerPathOffsetData[0x030], (s8 *)&gRaceCoursePlayerPathOffsetData[0x05E],
    (s8 *)&gRaceCoursePlayerPathOffsetData[0x4CD], (s8 *)&gRaceCoursePlayerPathOffsetData[0x4CD], (s8 *)&gRaceCoursePlayerPathOffsetData[0x4DE], (s8 *)&gRaceCoursePlayerPathOffsetData[0x4EF],
    (s8 *)&gRaceCoursePlayerPathOffsetData[0x500], (s8 *)&gRaceCoursePlayerPathOffsetData[0x500], (s8 *)&gRaceCoursePlayerPathOffsetData[0x511], (s8 *)&gRaceCoursePlayerPathOffsetData[0x522],
};

RacePlayerCheckpointEvent gBigSnowmanCheckpointEvents[8] = {
    { 0x31, 7 },
    { 0x52, 7 },
    { 0x66, 3 },
    { 0x8B, 1 },
    { 0x8E, 7 },
    { 0x99, 7 },
    { 0xA6, 7 },
    { -1,   0 },
};

RacePlayerCheckpointEvent gSunsetRockCheckpointEvents[4] = {
    { 0x27, 7 },
    { 0x34, 7 },
    { 0x67, 7 },
    { -1,   0 },
};

RacePlayerCheckpointEvent gNightHighwayCheckpointEvents[10] = {
    { 0x06, 7 },
    { 0x21, 1 },
    { 0x2C, 1 },
    { 0x42, 1 },
    { 0x4F, 1 },
    { 0x6A, 1 },
    { 0x79, 1 },
    { 0x88, 1 },
    { 0x8C, 1 },
    { -1,   0 },
};

RacePlayerCheckpointEvent gGrassValleyCheckpointEvents[14] = {
    { 0x10,  7 },
    { 0x13,  7 },
    { 0x22,  3 },
    { 0x48,  1 },
    { 0x81,  3 },
    { 0x8C,  1 },
    { 0x9D,  1 },
    { 0xB7,  3 },
    { 0x110, 0 },
    { 0x101, 0 },
    { 0xF6,  1 },
    { 0xEA,  1 },
    { 0xE2,  0 },
    { -1,    7 },
};

RacePlayerCheckpointEvent gDizzyLandCheckpointEvents[9] = {
    { 0x22, 1 },
    { 0x46, 1 },
    { 0x56, 2 },
    { 0x69, 2 },
    { 0x89, 3 },
    { 0x96, 0 },
    { 0x9C, 3 },
    { 0xBA, 3 },
    { -1,   7 },
};

RacePlayerCheckpointEvent gQuicksandValleyCheckpointEvents[10] = {
    { 0x1E,  3 },
    { 0x2E,  3 },
    { 0x77,  0 },
    { 0x91,  0 },
    { 0xB4,  3 },
    { 0xB7,  3 },
    { 0x105, 3 },
    { 0x126, 3 },
    { 0x12F, 3 },
    { -1,    7 },
};

RacePlayerCheckpointEvent gSilverMountainCheckpointEvents[8] = {
    { 0x1A, 3 },
    { 0x29, 0 },
    { 0x4C, 3 },
    { 0x61, 7 },
    { 0x84, 3 },
    { 0xAF, 3 },
    { 0xE0, 3 },
    { -1,   7 },
};

RacePlayerCheckpointEvent gNinjaLandCheckpointEvents[4] = {
    { 0x15, 7 },
    { 0x1F, 7 },
    { 0x32, 0 },
    { -1,   7 },
};

RacePlayerCheckpointEvent gRookieMountainCheckpointEvents[3] = {
    { 0x17, 7 },
    { 0x38, 7 },
    { -1,   7 },
};

RacePlayerCheckpointEvent gAnimalLandCheckpointEvents[1] = {
    { -1, 7 }
};

RacePlayerCheckpointEvent *gRaceCourseCheckpointEventLists[10] = {
    gBigSnowmanCheckpointEvents,     gSunsetRockCheckpointEvents, gNightHighwayCheckpointEvents,
    gGrassValleyCheckpointEvents,    gDizzyLandCheckpointEvents,  gQuicksandValleyCheckpointEvents,
    gSilverMountainCheckpointEvents, gAnimalLandCheckpointEvents, gNinjaLandCheckpointEvents,
    gRookieMountainCheckpointEvents,
};

u8 gSinglePlayerRankDisplayPatternFirst[4] = { 1, 0, 2, 0 };
u8 gSinglePlayerRankDisplayPatternSecond[4] = { 0, 1, 2, 0 };
u8 gSinglePlayerRankDisplayPatternThird[4] = { 0, 1, 2, 0 };
u8 gSinglePlayerRankDisplayPatternFourth[12] = { 0, 2, 1, 0 };

/* Selects CPU pace policy from opponent roles, rank and X/Z separation
 * from rankTargetPlayer. Clearing cpuPaceMode does not disable rank bonuses. */
void updateRacePlayerRankDisplay(void) {
    s32 deltaX;
    s32 deltaZ;
    s32 i;
    s32 order[RACE_PLAYER_COUNT];
    s32 j;
    s32 temp;

    if (gRaceSplitscreenMode != 0) {
        return;
    }

    order[0] = 0;
    order[1] = 1;
    order[2] = 2;
    order[3] = 3;

    for (i = 0; i < 3; i++) {
        for (j = i; j < RACE_PLAYER_COUNT; j++) {
            if (gRacePlayers[order[j]].state.rankIndex < gRacePlayers[order[i]].state.rankIndex) {
                temp = order[i];
                order[i] = order[j];
                order[j] = temp;
            }
        }
    }

    switch (gPlayerCount) {
        case 1:
            i = 0;
            if (gRacePlayers[0].state.rankIndex == 0) {
                for (j = 0; j < RACE_PLAYER_COUNT; j++) {
                    if (gRacePlayers[SINGLE_PLAYER_RANK_INDEX(order, j)].isCpu) {
                        gRacePlayers[SINGLE_PLAYER_RANK_INDEX(order, j)].state.displayRank = gSinglePlayerRankDisplayPatternFirst[i];
                        gRacePlayers[SINGLE_PLAYER_RANK_INDEX(order, j)].state.rankTargetPlayer = 0;
                        i++;
                    }
                }
            }

            i = 0;
            if (gRacePlayers[0].state.rankIndex == 1) {
                for (j = 0; j < RACE_PLAYER_COUNT; j++) {
                    if (gRacePlayers[SINGLE_PLAYER_RANK_INDEX(order, j)].isCpu) {
                        gRacePlayers[SINGLE_PLAYER_RANK_INDEX(order, j)].state.displayRank = gSinglePlayerRankDisplayPatternSecond[i];
                        gRacePlayers[SINGLE_PLAYER_RANK_INDEX(order, j)].state.rankTargetPlayer = 0;
                        i++;
                    }
                }
            }

            i = 0;
            if (gRacePlayers[0].state.rankIndex == 2) {
                for (j = 0; j < RACE_PLAYER_COUNT; j++) {
                    if (gRacePlayers[SINGLE_PLAYER_RANK_INDEX(order, j)].isCpu) {
                        gRacePlayers[SINGLE_PLAYER_RANK_INDEX(order, j)].state.displayRank = gSinglePlayerRankDisplayPatternThird[i];
                        gRacePlayers[SINGLE_PLAYER_RANK_INDEX(order, j)].state.rankTargetPlayer = 0;
                        i++;
                    }
                }
            }

            i = 0;
            if (gRacePlayers[0].state.rankIndex == 3) {
                for (j = 0; j < RACE_PLAYER_COUNT; j++) {
                    if (gRacePlayers[SINGLE_PLAYER_RANK_INDEX(order, j)].isCpu) {
                        gRacePlayers[SINGLE_PLAYER_RANK_INDEX(order, j)].state.displayRank = gSinglePlayerRankDisplayPatternFourth[i];
                        gRacePlayers[SINGLE_PLAYER_RANK_INDEX(order, j)].state.rankTargetPlayer = 0;
                        i++;
                    }
                }
            }
            break;

        case 2:
            if (gRacePlayers[1].state.rankIndex >= gRacePlayers[0].state.rankIndex) {
                if (gRacePlayers[1].state.rankIndex == 3) {
                    if (gRacePlayers[3].state.rankIndex >= gRacePlayers[2].state.rankIndex) {
                        gRacePlayers[2].state.displayRank = 2;
                        gRacePlayers[3].state.displayRank = 1;
                    } else {
                        gRacePlayers[2].state.displayRank = 1;
                        gRacePlayers[3].state.displayRank = 2;
                    }
                } else if (gRacePlayers[3].state.rankIndex >= gRacePlayers[2].state.rankIndex) {
                    gRacePlayers[2].state.displayRank = 1;
                    gRacePlayers[3].state.displayRank = 2;
                } else {
                    gRacePlayers[2].state.displayRank = 2;
                    gRacePlayers[3].state.displayRank = 1;
                }
                gRacePlayers[2].state.rankTargetPlayer = 1;
                gRacePlayers[3].state.rankTargetPlayer = 1;
            } else {
                if (gRacePlayers[0].state.rankIndex == 3) {
                    if (gRacePlayers[3].state.rankIndex >= gRacePlayers[2].state.rankIndex) {
                        gRacePlayers[2].state.displayRank = 2;
                        gRacePlayers[3].state.displayRank = 1;
                    } else {
                        gRacePlayers[2].state.displayRank = 1;
                        gRacePlayers[3].state.displayRank = 2;
                    }
                } else if (gRacePlayers[3].state.rankIndex >= gRacePlayers[2].state.rankIndex) {
                    gRacePlayers[2].state.displayRank = 1;
                    gRacePlayers[3].state.displayRank = 2;
                } else {
                    gRacePlayers[2].state.displayRank = 2;
                    gRacePlayers[3].state.displayRank = 1;
                }
                gRacePlayers[2].state.rankTargetPlayer = 0;
                gRacePlayers[3].state.rankTargetPlayer = 0;
            }
            break;

        case 3:
            gRacePlayers[3].state.rankTargetPlayer = 0;
            gRacePlayers[3].state.displayRank = 1;
            if (gRacePlayers[gRacePlayers[3].state.rankTargetPlayer].state.rankIndex < gRacePlayers[1].state.rankIndex) {
                gRacePlayers[3].state.rankTargetPlayer = 1;
            }
            if (gRacePlayers[gRacePlayers[3].state.rankTargetPlayer].state.rankIndex < gRacePlayers[2].state.rankIndex) {
                gRacePlayers[3].state.rankTargetPlayer = 2;
            }
            break;
    }

    for (i = 0; i < RACE_PLAYER_COUNT; i++) {
        if (gRacePlayers[i].isCpu) {
            switch (gRacePlayers[i].state.displayRank) {
                case 0:
                    gRacePlayers[i].state.cpuPaceMode = RACE_CPU_PACE_RANK_BONUS;
                    break;

                case 1:
                    gRacePlayers[i].state.cpuPaceMode = RACE_CPU_PACE_RANK_BONUS;
                    deltaX = gRacePlayers[gRacePlayers[i].state.rankTargetPlayer].state.pos.x - gRacePlayers[i].state.pos.x;
                    deltaZ = gRacePlayers[gRacePlayers[i].state.rankTargetPlayer].state.pos.z - gRacePlayers[i].state.pos.z;
                    if ((deltaX >= RANK_ARROW_DISTANCE) || (deltaX < RANK_ARROW_NEGATIVE_LIMIT) ||
                        (deltaZ >= RANK_ARROW_DISTANCE) || (deltaZ < RANK_ARROW_NEGATIVE_LIMIT)) {
                        if (gRacePlayers[gRacePlayers[i].state.rankTargetPlayer].state.rankIndex < gRacePlayers[i].state.rankIndex) {
                            gRacePlayers[i].state.cpuPaceMode = RACE_CPU_PACE_CATCH_UP;
                        } else {
                            gRacePlayers[i].state.cpuPaceMode = RACE_CPU_PACE_SLOW_DOWN;
                        }
                    }
                    break;

                case 2:
#if !defined(VERSION_JP)
#if defined(VERSION_PAL)
#else
                    if (gPlayerCount == 1) {
                        if (gRacePlayers[0].state.rankIndex < gRacePlayers[i].state.rankIndex) {
                            gRacePlayers[i].state.cpuPaceMode = RACE_CPU_PACE_RANK_BONUS;
                        } else {
#endif
                            gRacePlayers[i].state.cpuPaceMode = RACE_CPU_PACE_YIELD;
#if defined(VERSION_PAL)
#else
                        }
                    } else {
                        gRacePlayers[i].state.cpuPaceMode = RACE_CPU_PACE_YIELD;
                    }
#endif
#else
                    gRacePlayers[i].state.cpuPaceMode = RACE_CPU_PACE_YIELD;
#endif
                    break;
            }
            if (gRacePlayers[i].characterId == 5) {
                gRacePlayers[i].state.cpuPaceMode = RACE_CPU_PACE_RANK_BONUS;
            }
        }
    }
}

void updateRacePlayerCheckpointEvents(RacePlayer *player) {
    RacePlayerCheckpointEvent *eventList;
    RacePlayerCheckpointEvent *event;
    s32 x;
    s32 y;
    s32 z;
    s32 eventIndex;
    s32 eventMask;
    s16 angle;
    s16 pathFrame;
    s32 sine;
    s32 cosine;

    if (player->state.stateFlags & 0x1000) {
        player->state.checkpointEventMask = 0;
    }

    player->state.checkpointHit = 0;
    eventList = gRaceCourseCheckpointEventLists[gRaceCourseIndex.signedValue];
    event = eventList;
    eventIndex = 0;

    for (;;) {
        pathFrame = event->pathFrame;
        if (pathFrame == -(u32)1) {
            break;
        }

        eventMask = 1 << eventIndex;

        if (!(player->state.checkpointEventMask & eventMask) && (player->state.coursePathIndex <= pathFrame) &&
            (player->state.coursePathIndex > pathFrame - 3)) {
            getRaceCourseSurfaceSpawnTransform(pathFrame, &x, &y, &z, &angle);

            x = player->state.pos.x - x;
            y = player->state.pos.y - y;
            z = player->state.pos.z - z;

            sine = fixedSine(-angle);
            cosine = fixedCosine(-angle);
            {
                s64 innerProduct;

                innerProduct = -(s64)sine * x;
                z = (innerProduct + (s64)cosine * z) / 0x1000;
            }

            if (z < 0x600000 && z > 0) {
                player->state.checkpointEventMask |= eventMask;
                player->state.checkpointHit = 1;
                player->state.surfaceCueOverrideMask = event->surfaceCueMask;
                break;
            }
        }

        eventIndex++;
        event++;
    }
}

/* Ordinary signed-byte offsets scale by 0x40000 (four world units in 16.16).
 * Limit each call to +/-0x60000 before updating the selected racer.
 * Animal Land routes 0-3 return -0xC0000, +0xC0000, -0x240000, +0x240000
 * directly, bypassing both ordinary table calculation and the smoothing-state write. */
s32 updateRacePlayerSmoothedPathOffset(s32 cpuPathIndex, s32 pathIndex, s32 playerSlotIndex) {
    s32 courseIndex;
    s32 pathIndexCopy;
    s8 *entry;

    courseIndex = gRaceCourseIndex.signedValue;
    entry = gRaceCoursePlayerPathOffsetTables[(courseIndex * RACE_PLAYER_COUNT) + cpuPathIndex];
    pathIndexCopy = pathIndex;
    if (courseIndex == RACE_COURSE_ANIMAL_LAND) {
        if (cpuPathIndex == 0) {
            return 0xFFF40000;
        }
        if (cpuPathIndex == 1) {
            return 0xC0000;
        }
        if (cpuPathIndex == 2) {
            return 0xFFDC0000;
        }
        if (cpuPathIndex == 3) {
            return 0x240000;
        }
    }

    entry = gRaceCoursePlayerPathOffsetTables[(courseIndex * RACE_PLAYER_COUNT) + cpuPathIndex];
    pathIndex = entry[pathIndexCopy] << 0x12;
    pathIndex -= gRacePlayers[playerSlotIndex].state.smoothedPathOffset;

    if (pathIndex > 0x60000) {
        pathIndex = 0x60000;
    }
    if (pathIndex < -0x60000) {
        pathIndex = -0x60000;
    }

    gRacePlayers[playerSlotIndex].state.smoothedPathOffset += pathIndex;
    return gRacePlayers[playerSlotIndex].state.smoothedPathOffset;
}

/* Same offset scale and Animal Land constants as the smoother, without racer state. */
s32 getRacePlayerPathOffset(s32 cpuPathIndex, s32 pathIndex) {
    s8 *entry;

    if (gRaceCourseIndex.signedValue == RACE_COURSE_ANIMAL_LAND) {
        if (cpuPathIndex == 0) {
            return 0xFFF40000;
        }
        if (cpuPathIndex == 1) {
            return 0xC0000;
        }
        if (cpuPathIndex == 2) {
            return 0xFFDC0000;
        }
        if (cpuPathIndex == 3) {
            return 0x240000;
        }
    }

    entry = gRaceCoursePlayerPathOffsetTables[(gRaceCourseIndex.signedValue * RACE_PLAYER_COUNT) + cpuPathIndex];
    return entry[pathIndex] << 0x12;
}
