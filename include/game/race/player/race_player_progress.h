#ifndef RACE_PLAYER_PROGRESS_H
#define RACE_PLAYER_PROGRESS_H

#include "common.h"
#include "game/race/player/race_player_input.h"

typedef struct RacePlayerCheckpointEvent {
    /* 0x00 */ s16 pathFrame;
    /* 0x02 */ s16 surfaceCueMask;
} RacePlayerCheckpointEvent;

void updateRacePlayerRankDisplay(void);
/* cpuPathIndex selects the authored route; playerSlotIndex selects gRacePlayers
 * smoothing state. Ordinary offsets scale by 0x40000, with +/-0x60000 change
 * per call. Animal Land returns fixed offsets without writing smoothing state. */
s32 updateRacePlayerSmoothedPathOffset(s32 cpuPathIndex, s32 pathIndex, s32 playerSlotIndex);
/* Authored lateral offset at a surface, without smoothing or racer-state writes. */
s32 getRacePlayerPathOffset(s32 cpuPathIndex, s32 pathIndex);
void updateRacePlayerCheckpointEvents(RacePlayer *player);

#endif
