#ifndef SOUND_MANAGER_H
#define SOUND_MANAGER_H

#include "common.h"
#include "game/audio/sound_ids.h"

/* Thirteen 16-byte slots, managed by the active list and free stack. */
typedef struct SoundHandleNode {
    struct SoundHandleNode *prev;
    struct SoundHandleNode *next;
    s32 handle;
    u16 priority;
    u8 stopRequested;
    u8 volume;
} SoundHandleNode;

typedef struct PositionalSoundRequest {
    struct PositionalSoundRequest *next;
    Vec3i pos;
    s16 soundId;
    s16 volume;
    s16 minVolume;
    s16 priority;
    s16 mode;
    f32 pitch;
} PositionalSoundRequest;

typedef struct SoundQueueEntry {
    u8 type;
    u8 soundId;
    u8 volume;
    u8 pan;
    u8 priority;
    u8 unk5;
} SoundQueueEntry;

typedef struct SoundRomRange {
    u32 romStart;
    u32 romEnd;
} SoundRomRange;

extern s32 gPlayerPositionalSoundHandle1;
extern s32 gPlayerPositionalSoundHandle2;
extern s32 gPlayerPositionalSoundHandle3;

extern u8 gSoundBankWaveTuning[];
extern f32 gSoundBankWavePitchOffsets[];
/* Original command streams are individually named in sound_manager.c and
 * total 2148 bytes in US. The 108-entry pointer and priority tables are separate
 * inputs to PlayerCommandInit; effect IDs also occur inside command streams.
 * PlayerCommandBank is SK1's signature/count/inline-offset bank format, not
 * the flags and separate pointer tables used by SK2's modified engine. */
extern u8 *gSoundEffectCommandPointers[];
extern s32 gSoundEffectDefaultPriorities[];
extern SoundHandleNode *gActiveSoundHandleListHead;
extern SoundHandleNode *gActiveSoundHandleListTail;
extern u16 gCourseMusicSequenceBanks[];
extern s32 gCurrentMusicSequenceBank;
extern s32 gCurrentMusicSequenceHandle;
extern u8 gCurrentQueuedSoundAux;
extern u8 gCurrentQueuedSoundId;
extern u8 gCurrentQueuedSoundPan;
extern u8 gCurrentQueuedSoundPriority;
extern u8 gCurrentQueuedSoundType;
extern u8 gCurrentQueuedSoundVolume;
extern s32 gFreeSoundHandleCount;
extern SoundHandleNode *gFreeSoundHandleStack[];
extern SoundRomRange gMusicSequenceRomRanges[];
extern s32 gMusicSequenceStopped;
extern s32 gPendingMusicCommand;
extern s32 gPendingMusicCommandArg;
extern PositionalSoundRequest *gPendingPositionalSoundRequests;
extern s32 gPlayerLoopingSoundHandle0;
extern s32 gPlayerLoopingSoundHandle1;
extern s32 gPlayerLoopingSoundHandle2;
extern s32 gPlayerLoopingSoundHandle3;
extern s16 gPlayerLoopingSoundId0;
extern s16 gPlayerLoopingSoundId1;
extern s16 gPlayerLoopingSoundId2;
extern s16 gPlayerLoopingSoundId3;
extern s32 gPlayerPositionalSoundHandle0[];
extern SoundRomRange gRaceMusicSequenceRomRanges[];
extern s32 gSharedLoopingPositionalSoundHandle;
extern SoundHandleNode gSoundHandleNodes[];
extern SoundQueueEntry gSoundQueue[];
extern s32 gSoundQueueReadIndex;
extern s32 gSoundQueueWriteIndex;

extern u32 gRaceReplayCourseGridEntries[];

s32 calculatePositionalSoundVolume(Vec3i *pos, s32 volume);
s32 reserveSoundEffectQueueWriteIndex(void);
void stopCurrentMusicSequence(s32 arg0);

void initSoundManager(void);
void updateSoundManager(void);
void fadeOutAllMusicSequences(void);
void requestMusicSequenceBank(s32 arg0);
void requestMusicSequenceStop(s32 arg0);
s32 enqueueSoundEffect(s16 soundId, s16 priority);
void stopSoundEffects(void);
void requestCourseMusicSequence(void);
s32 countActiveMusicSequences(void);
void clearPendingPositionalSoundRequests(void);
void enqueuePositionalSoundRequest(
    s32 soundId,
    Vec3i *pos,
    s32 volume,
    s32 priority,
    f32 pitch,
    s32 mode,
    s32 minVolume
);
void enqueuePlayerLoopingPositionalSoundRequest(s32 soundId, Vec3i *pos, s32 volume, s32 priority, f32 pitch, s16 mode);
void playPendingPositionalSoundRequests(void);
void enqueuePositionalSoundEffect(s16 soundId, Vec3i *pos, s16 volume, s16 priority);
void enqueuePlayerPositionalSoundEffect(
    s16 soundId,
    Vec3i *pos,
    s16 volume,
    s16 priority,
    s16 playerIndex,
    s16 minVolume
);

#endif
