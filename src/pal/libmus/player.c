/* PAL copy: verified C and PAL assembly; consolidate after the whole file matches. */
#include <PR/gu.h>
#include "game/audio/audio_engine_internal.h"

#define FIRST_DRUM_NOTE 12
#define U8_TO_FLOAT(c) ((c) & 128) ? -(256 - (c)) : (c)
#define COMMAND_HANDLER(func) (PlayerCommandHandler)(void *)(func)

typedef u8 *(*PlayerCommandHandler)(PlayerCommandState *, u8 *);

/* Retained diagnostic string precedes the compiler's floating-point constants. */
const char gSoundPlayerNoChannelMessage[16] = "NG Channel\n";

PlayerCommandHandler jumptable[] = {
    COMMAND_HANDLER(Fstop),       COMMAND_HANDLER(Fwave),    COMMAND_HANDLER(Fport),         COMMAND_HANDLER(Fportoff),
    COMMAND_HANDLER(Fdefa),       COMMAND_HANDLER(Ftempo),   COMMAND_HANDLER(Fcutoff),       COMMAND_HANDLER(Fendit),
    COMMAND_HANDLER(Fvibup),      COMMAND_HANDLER(Fvibdown), COMMAND_HANDLER(Fviboff),       COMMAND_HANDLER(Flength),
    COMMAND_HANDLER(Fignore),     COMMAND_HANDLER(Ftrans),   COMMAND_HANDLER(Fignore_trans), COMMAND_HANDLER(Fdistort),
    COMMAND_HANDLER(Fenvelope),   COMMAND_HANDLER(Fenvoff),  COMMAND_HANDLER(Fenvon),        COMMAND_HANDLER(Ftroff),
    COMMAND_HANDLER(Ftron),       COMMAND_HANDLER(Ffor),     COMMAND_HANDLER(Fnext),         COMMAND_HANDLER(Fwobble),
    COMMAND_HANDLER(Fwobbleoff),  COMMAND_HANDLER(Fvelon),   COMMAND_HANDLER(Fveloff),       COMMAND_HANDLER(Fvelocity),
    COMMAND_HANDLER(Fpan),        COMMAND_HANDLER(Fstereo),  COMMAND_HANDLER(Fdrums),        COMMAND_HANDLER(Fdrumsoff),
    COMMAND_HANDLER(Fprint),      COMMAND_HANDLER(Fgoto),    COMMAND_HANDLER(Freverb),       COMMAND_HANDLER(FrandNote),
    COMMAND_HANDLER(FrandVolume), COMMAND_HANDLER(FrandPan), COMMAND_HANDLER(Fvolume),       COMMAND_HANDLER(Fstartfx),
    COMMAND_HANDLER(Fbendrange),
};

u8 mus_default_velocities[] = {
    0x1E, 0x1E, 0x1E, 0x1E, 0x1E, 0x1E, 0x1E, 0x1E, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0x28, 0x28,
    0x28, 0x28, 0x28, 0x28, 0x28, 0x28, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x2D, 0x32, 0x32, 0x32, 0x32,
    0x32, 0x32, 0x32, 0x32, 0x37, 0x37, 0x37, 0x37, 0x37, 0x37, 0x37, 0x37, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C,
    0x3C, 0x3C, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x46, 0x46, 0x46, 0x46, 0x46, 0x46, 0x46, 0x46,
    0x4B, 0x4B, 0x4B, 0x4B, 0x4B, 0x4B, 0x4B, 0x4B, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x5A, 0x5A,
    0x5A, 0x5A, 0x5A, 0x5A, 0x5A, 0x5A, 0x5F, 0x5F, 0x5F, 0x5F, 0x5F, 0x5F, 0x5F, 0x5F, 0x64, 0x64, 0x64, 0x64,
    0x69, 0x69, 0x69, 0x69, 0x6E, 0x6E, 0x6E, 0x6E, 0x73, 0x73, 0x73, 0x73, 0x73, 0x73, 0x73, 0x73, 0x78, 0x78,
    0x7C, 0x7F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

ALPlayer plr_player;
ALHeap gSoundPlayerHeap;
s32 max_channels;
ALVoice *mus_voices;
PlayerCommandState *mus_channels;
u8 *gSoundPlayerTuningTable;
f32 *gSoundPlayerPitchOffsets;
u8 **libmus_fxheader_current;
s32 *gSoundPriorityTable;
ALWaveTable **gSoundWaveTable;
s32 mus_vsyncs_per_second;
u16 mus_master_volume_effects;
u16 mus_master_volume_songs;
s32 mus_current_handle;
s32 mus_random_seed;
s32 gSoundBankEntryCount;
s32 mus_next_frame_time;
PlayerCommandBank *gCurrentSoundBank;

#pragma weak __MusIntRandomWithContext = __MusIntRandom

u8 *Fstop(PlayerCommandState *arg0, u8 *arg1) {
    arg0->unk60 = 0;
    arg0->unk68 = 0;
    arg0->song_addr = 0;
    arg0->soundId = 0;
    arg0->id = 0;
    return 0;
}

void *Fwave(PlayerCommandState *arg0, u8 *arg1) {
    u16 v;
    u8 *new_var;

    v = *arg1;
    arg1++;
    if (v & 0x80) {
        v = ((v & 0x7F) << 1) << 7;
        v |= *(new_var = arg1);
        arg1++;
    }
    arg0->wave = v;
    return arg1;
}

s32 Fport(PlayerCommandState *arg0, u8 *arg1) {
    arg0->portamentoTime = *arg1;
    return (s32)(arg1 + 1);
}

s32 Fportoff(PlayerCommandState *arg0, s32 arg1) {
    arg0->portamentoTime = 0;
    return arg1;
}

s32 Fdefa(PlayerCommandState *arg0, u8 *arg1) {
    u32 value;

    value = *arg1++;
    if (value == 0) {
        value = 1;
    }
    arg0->unkF4 = value;
    arg0->env_init_vol = arg1[0];
    value = arg1[1];
    arg1 += 2;
    if (value == 0) {
        value = 1;
    }
    arg0->unkFB = value;
    arg0->unk30 = (f32)(1.0 / (f64)(f32)value);

    arg1 += 2;
    arg0->unkF6 = arg1[-2];
    value = arg1[-1];
    if (value == 0) {
        value = 1;
    }
    arg0->unkFC = value;
    arg0->unk34 = (f32)(1.0 / (f64)(f32)value);

    arg1 += 2;
    arg0->unkF7 = arg1[-2];
    value = arg1[-1];
    if (value == 0) {
        value = 1;
    }
    arg0->unkFD = value;
    arg0->unk38 = (f32)(1.0 / (f64)(f32)value);

    return (s32)arg1;
}

// clang-format off
s32 Ftempo(PlayerCommandState *arg0, u8 *arg1) {
    s32 i;
    PlayerCommandState *entry;
    s32 value;
    s32 scaled;

    value = (*arg1 * 0x6000) / 120 / mus_vsyncs_per_second;
    scaled = 7;
    scaled = (arg0->unkB4 * value) >> scaled;
    arg1++;
    if (arg0->soundId != 0) {
        do {
            arg0->unkB8 = value;
        } while (0);
    } else {
        i = 0;
        entry = mus_channels;
        if (max_channels > 0) {
            do {
                i++;
                if (entry->song_addr == arg0->song_addr) {
                    entry->unkBA = value;
                    entry->unkB8 = scaled;
                }
                entry++;
            } while (i < max_channels);
        }
    }
    return (s32)arg1;
}
// clang-format on

s32 Fendit(PlayerCommandState *arg0, u8 *arg1) {
    u8 *ret;
    u8 *temp;

    arg0->unkC4 = *arg1;
    ;
    ret = (temp = arg1) + 1;
    arg0->unkC2 = 0;
    arg1++;
    arg1--;
    return (s32)ret;
}

s32 Fcutoff(PlayerCommandState *arg0, u8 *arg1) {
    u8 *ret;
    u8 *temp;
    u32 v;
    short new_var;

    new_var = arg1[0] << 8;
    new_var = arg1[1] | ((0, new_var));
    v = new_var;
    ret = (temp = arg1) + 2;
    arg0->unkC2 = v;
    arg0->unkC4 = 0;
    arg1 += 2;
    arg1 -= 2;
    return (s32)ret;
}

s32 Fvibup(PlayerCommandState *arg0, u8 *arg1) {
    u32 temp_t8;
    f32 var_ft1;

    arg0->unk105 = arg1[0];
    arg0->unkE9 = arg1[1];
    arg1 += 2;
    temp_t8 = arg1[0];
    var_ft1 = (f32)(temp_t8 & 0xFFFF);
    arg0->vibratoDepth = (f32)(((double)var_ft1) / 50.0);
    return (s32)(arg1 + 1);
}

s32 Fvibdown(PlayerCommandState *arg0, u8 *arg1) {
    u32 temp_t8;
    f32 var_ft1;

    arg0->unk105 = arg1[0];
    arg0->unkE9 = arg1[1];
    arg1 += 2;
    temp_t8 = arg1[0];
    var_ft1 = (f32)(temp_t8 & 0xFFFF);
    arg0->vibratoDepth = (f32)(((double)-var_ft1) / 50.0);
    return (s32)(arg1 + 1);
}

s32 Fviboff(PlayerCommandState *arg0, s32 arg1) {
    arg0->unkE9 = 0;
    arg0->vibratoPitchOffset = 0.0f;
    return arg1;
}

s32 Flength(PlayerCommandState *arg0, u8 *arg1) {
    u8 b;
    unsigned int new_var;
    s16 value;

    b = arg1[0];
    arg1++;
    if (b < 0x80) {
        arg0->fixed_length = b;
    } else {
        value = ((b & 0x7F) << 6) << 2;
        arg0->fixed_length = value;
        new_var = arg1[0];
        b = new_var;
        arg0->fixed_length = value + b;
        arg1++;
    }
    return (s32)arg1;
}

s32 Fignore(PlayerCommandState *arg0, s32 arg1) {
    arg0->ignore = 1;
    return arg1;
}

s32 Ftrans(PlayerCommandState *arg0, u8 *arg1) {
    arg0->pitchOffset = *arg1;
    return (s32)(arg1 + 1);
}

s32 Fignore_trans(PlayerCommandState *arg0, s32 arg1) {
    arg0->skipPitchOffsetOnce = 1;
    return arg1;
}

s32 Fdistort(PlayerCommandState *arg0, u8 *arg1) {
    s32 b;
    f32 f;
    b = *arg1;
    arg1++;
    if (b & 0x80) {
        b |= 0xFFFFFF00;
    }
    f = (f32)b;
    arg0->finePitchOffset = f / 100.0;
    return (s32)arg1;
}

s32 Fenvelope(PlayerCommandState *arg0, u8 *arg1) {
    s32 var_v0;

    var_v0 = arg1[0];
    arg1 += 1;
    if (var_v0 & 0x80) {
        var_v0 = arg1[0] | ((0, (var_v0 & 0x7F) << 8));
        arg1 += 1;
    }
    Fdefa(arg0, arg0->song_addr->commands + (var_v0 * 7));
    return (s32)arg1;
}

s32 Fenvoff(PlayerCommandState *arg0, s32 arg1) {
    arg0->env_trigger_off = 1;
    return arg1;
}

s32 Fenvon(PlayerCommandState *arg0, s32 arg1) {
    arg0->env_trigger_off = 0;
    return arg1;
}

s32 Ftroff(PlayerCommandState *arg0, s32 arg1) {
    arg0->trigger_off = 1;
    return arg1;
}

s32 Ftron(PlayerCommandState *arg0, s32 arg1) {
    arg0->trigger_off = 0;
    return arg1;
}

s32 Ffor(PlayerCommandState *arg0, u8 *arg1) {
    u8 depth;

    depth = arg0->returnDepth;
    arg0->returnUnk109[depth] = *arg1++;
    arg0->returnScripts[depth] = arg1;
    arg0->returnUnk60[depth] = arg0->unk60;
    arg0->returnUnk68[depth] = arg0->unk68;
    arg0->returnUnk10E[depth] = arg0->unkEF;
    arg0->returnUnk113[depth] = arg0->pitchBendValue;
    arg0->returnUnkC8[depth] = arg0->unkC8;
    arg0->returnUnkCA[depth] = arg0->unkCA;
    arg0->returnDepth++;
    return (s32)arg1;
}

s32 Fnext(PlayerCommandState *arg0, s32 arg1) {
    s32 depth;
    u8 *countPtr;
    u8 count;
    u8 nextCount;

    depth = arg0->returnDepth - 1;
    countPtr = &arg0->returnUnk109[depth];
    count = *countPtr;
    nextCount = count - 1;
    if (count != 0xFF) {
        *countPtr = nextCount;
        if ((nextCount & 0xFF) == 0) {
            arg0->returnDepth = depth;
            depth = -1;
        }
    }
    if (depth >= 0) {
        arg1 = (s32)arg0->returnScripts[depth];
        arg0->unk60 = arg0->returnUnk60[depth];
        arg0->unk68 = arg0->returnUnk68[depth];
        arg0->unkEF = arg0->returnUnk10E[depth];
        arg0->pitchBendValue = arg0->returnUnk113[depth];
        arg0->unkC8 = arg0->returnUnkC8[depth];
        arg0->unkCA = arg0->returnUnkCA[depth];
    }
    return arg1;
}

s32 Fwobble(PlayerCommandState *arg0, u8 *arg1) {
    arg0->unk119 = arg1[0];
    arg0->unkEB = arg1[1];
    arg0->wobble_off_speed = arg1[2];
    return (s32)(arg1 + 3);
}

s32 Fwobbleoff(PlayerCommandState *arg0, s32 arg1) {
    arg0->unkEB = 0;
    return arg1;
}

s32 Fvelon(PlayerCommandState *arg0, s32 arg1) {
    arg0->velocity_on = 1;
    return arg1;
}

s32 Fveloff(PlayerCommandState *arg0, s32 arg1) {
    arg0->velocity_on = 0;
    return arg1;
}

s32 Fvelocity(PlayerCommandState *arg0, u8 *arg1) {
    s32 ret;

    ret = (s32)(arg1 + 1);
    arg0->default_velocity = arg1[0];
    if (ret) {}
    arg0->velocity_on = 0;
    return ret;
}

s32 Fpan(PlayerCommandState *arg0, u8 *arg1) {
    arg0->pan = (s32)(u8)*arg1 / 2;
    return (s32)(arg1 + 1);
}

s32 Fstereo(s32 arg0, s32 arg1) {
    return arg1 + 2;
}

void *Fdrums(void *arg0, u8 *arg1) {
    u8 *temp_a2;
    s32 phi;

    temp_a2 = *(u8 **)((s32)arg0 + 0x54);
    phi = (s32)temp_a2 + (*(s32 **)((s32)(*(u8 **)((s32)arg0 + 0x54)) + 0x14))[*arg1];
    *(s32 *)((s32)arg0 + 0x70) = phi;
    return arg1 + 1;
}

s32 Fdrumsoff(PlayerCommandState *arg0, s32 arg1) {
    arg0->pdrums = 0;
    return arg1;
}

s32 Fprint(s32 arg0, s32 arg1) {
    return arg1;
}

u8 *Fgoto(PlayerCommandState *arg0, u8 *arg1) {
    s32 offset;
    s32 sequenceOffset;

    sequenceOffset = *arg1++ << 8;
    sequenceOffset += *arg1++;

    offset = *arg1++ << 8;
    offset += *arg1++;
    arg0->unk60 = arg0->unk64 + offset;
    arg0->unkC8 = 1;

    offset = *arg1++ << 8;
    offset += *arg1++;
    arg0->unk68 = arg0->unk6C + offset;
    arg0->unkCA = 1;

    return arg0->restartPos + sequenceOffset;
}

s32 Freverb(PlayerCommandState *arg0, u8 *arg1) {
    arg0->reverb = *arg1;
    return (s32)(arg1 + 1);
}

s32 FrandNote(PlayerCommandState *arg0, u8 *arg1) {
    u8 range;

    range = *arg1;
    arg1++;
    arg0->pitchOffset = __MusIntRandom(range);
    arg0->pitchOffset += *arg1;
    return (s32)(arg1 + 1);
}

u8 *FrandVolume(PlayerCommandState *arg0, u8 *arg1) {
    u8 randomRange;
    s32 randomValue;

    randomRange = *arg1;
    arg1++;
    randomValue = __MusIntRandomWithContext(randomRange, arg1, arg0);
    arg0->unkEF = randomValue;
    arg0->unkEF = *arg1 + (randomRange = randomValue);
    return arg1 + 1;
}

u8 *FrandPan(PlayerCommandState *arg0, u8 *arg1) {
    u8 randomRange;
    s8 randomValue;

    randomRange = *arg1;
    arg1++;
    randomValue = __MusIntRandomWithContext(randomRange, arg1, arg0);
    arg0->pan = randomValue;
    arg0->pan = *arg1 + (randomRange = randomValue);
    return arg1 + 1;
}

s32 Fvolume(PlayerCommandState *arg0, u8 *arg1) {
    arg0->unkEF = *arg1;
    return (s32)(arg1 + 1);
}

// clang-format off
s32 Fstartfx(PlayerCommandState *arg0, u8 *arg1) {
    PlayerCommandState *entry;
    s32 i;
    s32 newId;
    s32 soundId;

    soundId = *arg1;
    arg1++;
    if (soundId >= 0x80) {
        soundId = *arg1 + ((soundId & 0x7F) << 8);
        arg1++;
    }

    newId = MusStartEffect2(soundId, arg0->unkEF, (u8)arg0->pan, 0, arg0->unk20++);
    arg0->unk20--;
    if (newId == 0) {
        return (s32)arg1;
    }

    i = 0;
    entry = mus_channels;
    if (max_channels > 0) {
        do {
            i++;
            if (newId == entry->id) {
                entry->id = arg0->id;
            }
            entry++;
        } while (i < max_channels);
    }
    return (s32)arg1;
}
// clang-format on

s32 Fbendrange(PlayerCommandState *arg0, u8 *arg1) {
    arg0->pitchBendDepth = *arg1;
    return (s32)(arg1 + 1);
}

// clang-format off
s32 MusInitialize(PlayerCommandInit *arg0) {
    ALVoiceConfig vc;
    ALSynConfig synConfig;
    AudioSynthInitConfig synthConfig;
    s32 i;

    max_channels = arg0->count;
    gSoundPlayerTuningTable = arg0->tuningTable;
    gSoundPlayerPitchOffsets = arg0->pitchOffsetTable;
    libmus_fxheader_current = arg0->fxHeader;
    gSoundPriorityTable = arg0->unk28;

    if (osTvType == 0) {
        mus_vsyncs_per_second = 50;
    } else {
        mus_vsyncs_per_second = 60;
    }

    __MusIntMemSet(arg0->heapBase, 0, arg0->heapLen);
    alHeapInit(&gSoundPlayerHeap, arg0->heapBase, arg0->heapLen);

    mus_voices = alHeapDBAlloc(0, 0, &gSoundPlayerHeap, 1, max_channels * sizeof(ALVoice));
    mus_channels = alHeapDBAlloc(0, 0, &gSoundPlayerHeap, 1, max_channels * sizeof(PlayerCommandState));

    __MusIntMemSet((u8 *)mus_voices, 0, max_channels * sizeof(ALVoice));
    __MusIntMemSet(mus_channels, 0, max_channels * sizeof(PlayerCommandState));

    synConfig.maxVVoices = max_channels;
    synConfig.maxPVoices = max_channels;
    synConfig.maxUpdates = arg0->maxUpdates;
    synConfig.dmaproc = 0;
    synConfig.fxType = 2;
    synConfig.outputRate = 0;
    synConfig.heap = &gSoundPlayerHeap;

    synthConfig.outputRate = arg0->outputRate;
    synthConfig.frameRate = arg0->frameRateMultiplier;
    synthConfig.commandListSize = arg0->commandListCapacity;

    initAudioSynthesizer(
        arg0->unk4,
        &synConfig,
        arg0->threadPriority,
        &synthConfig,
        arg0->dmaBufferCount,
        arg0->dmaBufferSize,
        mus_vsyncs_per_second
    );
    __MusIntRemapPtrBank(arg0->soundBank, arg0->sampleBaseOffset);
    MusSetMasterVolume(3, 0x7FFF);

    mus_next_frame_time = 0;
    mus_current_handle = 1;
    mus_random_seed = 0x12345678;

    plr_player.next = 0;
    plr_player.handler = __MusIntMain;
    plr_player.clientData = &plr_player;
    alSynAddPlayer(&gAudioSynthesizer, &plr_player);

    for (i = 0; i < max_channels; i++) {
        mus_channels[i].playing = 0;
        __MusIntInitialiseChannel(&mus_channels[i]);
        vc.unityPitch = 0;
        vc.priority = arg0->threadPriority;
        vc.fxBus = 0;
        alSynAllocVoice(&gAudioSynthesizer, &mus_voices[i], &vc);
    }

    return gSoundPlayerHeapEnd - gSoundPlayerHeap.base;
}
// clang-format on

// clang-format off
void MusSetMasterVolume(s32 arg0, s32 arg1) {
    s32 temp_t7 = arg0 & 2;

    if (arg0 & 1) {
        mus_master_volume_effects = arg1;
    }
    if (temp_t7) {
        mus_master_volume_songs = arg1;
    }
}
// clang-format on

// clang-format off
s32 MusStartSong(PlayerCommandData *arg0) {
    s32 i;
    int handle;
    s32 needed;
    s32 value;
    s32 index;
    s32 *ptr;
    PlayerCommandState *state;
    u8 *position;
    s32 free;
    s32 trackCount;

    ptr = (s32 *)arg0++;
    arg0 = (PlayerCommandData *)ptr;
    trackCount = arg0->trackCount;
    if ((u32)arg0->sequenceOffsets < 0x400U) {
        ptr = (s32 *)&arg0->sequenceOffsets;
        for (i = 0; i < (trackCount * 3) + 5; i++) {
            value = ptr[i];
            if (value != 0) {
                ptr[i] = value;
                ptr[i] = ptr[i] + (s32)arg0;
            }
        }
    }

    needed = 0;
    for (i = 0; i < trackCount; i++) {
        if (arg0->sequenceOffsets[i] != 0) {
            needed++;
        }
    }

    free = 0;
    state = mus_channels;
    for (i = 0; i < max_channels; i++) {
        if (state->pdata == 0) {
            free++;
        }
        state++;
    }

    if (free < needed) {
        return 0;
    }

    value = mus_current_handle;
    handle = value;
    mus_current_handle = handle + 1;
    for (i = 0; i < trackCount; i++) {
        value = (s32)arg0;
        if (arg0->sequenceOffsets[i] != 0) {
            index = __MusIntFindChannel(value, i);
            if (index == -1) {
                rmonPrintf(gSoundPlayerNoChannelMessage);
            }
            state = &mus_channels[index];
            __MusIntInitialiseChannel(state);
            state->song_addr = arg0;
            position = arg0->unk8[i];
            state->unk64 = position;
            state->unk60 = position;
            position = arg0->unkC[i];
            state->unk6C = position;
            state->unk68 = position;
            position = arg0->sequenceOffsets[i];
            state->restartPos = position;
            state->pdata = position;
            state->id = handle;
        }
    }

    return handle;
}
// clang-format on

s32 MusStartEffect(s32 soundId) {
    s32 i;
    PlayerCommandState *entry;
    s32 value;

    value = gSoundPriorityTable[soundId];
    entry = mus_channels;
    i = 0;
    if (max_channels > 0) {
        do {
            i++;
            if (entry->pdata == 0) {
                return __MusIntStartEffect(entry, soundId, 0x80, 0x80, value);
            }
            entry++;
        } while (i < max_channels);
    }
    return 0;
}

// clang-format off
s32 MusStartEffect2(s32 soundId, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 i;
    PlayerCommandState *entry;

    if (arg4 == -1) {
        arg4 = gSoundPriorityTable[soundId];
    }

    if (arg3 != 0) {
        entry = mus_channels;
        i = 0;
        if (max_channels > 0) {
            do {
                i++;
                if (soundId == entry->soundId) {
                    return __MusIntStartEffect(entry, soundId, arg1, arg2, arg4);
                }
                entry++;
            } while (i < max_channels);
        }
    }

    entry = mus_channels;
    i = 0;
    if (max_channels > 0) {
        do {
            i++;
            if (entry->pdata == 0) {
                return __MusIntStartEffect(entry, soundId, arg1, arg2, arg4);
            }
            entry++;
        } while (i < max_channels);
    }
    return 0;
}
// clang-format on

void MusStop(s32 arg0, s32 arg1) {
    s32 i;
    s32 value;
    PlayerCommandState *entry;

    if (arg1 != 0) {
        value = arg1;
    } else {
        value = 1;
    }
    entry = mus_channels;
    i = 0;
    entry = mus_channels;
    if (max_channels > 0) {
        do {
            ;
            i++;
            if (((entry->soundId != 0) && (arg0 & 1)) || ((entry->soundId == 0) && (arg0 & 2))) {
                entry->fadeTarget = arg1;
                entry->fadeTime = value;
            }
            entry++;
        } while (i < max_channels);
    }
}

s32 MusAsk(s32 arg0) {
    s32 i;
    s32 matches;
    PlayerCommandState *entry;
    volatile char flags;
    u16 temp_a0;

    i = 0;
    entry = mus_channels;
    ;
    matches = 0;
    if (max_channels > 0) {
        do {
            i++;
            if (entry->pdata != 0) {
                temp_a0 = entry->soundId;
                if (((temp_a0 != 0) && (arg0 & 1)) || ((((unsigned long)temp_a0) == 0) && (arg0 & 2))) {
                    matches++;
                }
            }
            entry++;
        } while (i < max_channels);
    }
    return matches;
}

// clang-format off
s32 MusHandleStop(s32 arg0, s32 arg1) {
    s32 count;
    s32 i;
    s32 value;
    PlayerCommandState *entry;

    value = arg0 == 0;
    i = 0;
    if (value) {
        return 0;
    }
    if (arg1 != 0) {
        value = arg1;
    } else {
        value = 1;
    }
    entry = mus_channels;
    count = 0;
    if (max_channels > 0) {
        do {
            i++;
            if (arg0 == entry->id) {
                entry->fadeTarget = arg1;
                entry->fadeTime = value;
                count++;
            }
            entry++;
        } while (i < max_channels);
    }
    return count;
}
// clang-format on

s32 MusHandleAsk(s32 arg0) {
    s32 i = 0;
    s32 matches;
    PlayerCommandState *entry;

    if (arg0 == 0) {
        return 0;
    }

    entry = mus_channels;
    matches = 0;
    if (max_channels > 0) {
        do {
            i++;
            if (arg0 == entry->id) {
                matches++;
            }
            entry++;
        } while (i < max_channels);
    }
    return matches;
}

s32 MusHandleSetVolume(s32 arg0, s32 arg1) {
    s32 i;
    s32 matches;
    PlayerCommandState *entry;

    if (arg0 == 0) {
        return 0;
    }

    i = 0;
    entry = mus_channels;
    matches = 0;
    if (max_channels > 0) {
        do {
            i++;
            if (arg0 == entry->id) {
                entry->unkB0 = arg1;
                matches++;
            }
            entry++;
        } while (i < max_channels);
    }
    return matches;
}

s32 MusHandleSetPan(s32 arg0, s32 arg1) {
    s32 i;
    s32 matches;
    PlayerCommandState *entry;

    if (arg0 == 0) {
        return 0;
    }

    i = 0;
    entry = mus_channels;
    matches = 0;
    if (max_channels > 0) {
        do {
            i++;
            if (arg0 == entry->id) {
                entry->unkB2 = arg1;
                matches++;
            }
            entry++;
        } while (i < max_channels);
    }
    return matches;
}

s32 MusHandleSetFreqOffset(s32 arg0, f32 arg1) {
    s32 i = 0;
    s32 matches;
    PlayerCommandState *entry;

    if (arg0 == 0) {
        return 0;
    }

    entry = mus_channels;
    matches = 0;
    if (max_channels > 0) {
        do {
            i++;
            if (arg0 == entry->id) {
                entry->handlePitchOffset = arg1;
                matches++;
            }
            entry++;
        } while (i < max_channels);
    }
    return matches;
}

// clang-format off
s32 MusHandleSetTempo(s32 arg0, s32 arg1) {
    s32 i = 0;
    s32 matches;
    PlayerCommandState *entry;

    if (arg0 == 0) {
        return 0;
    }

    if (arg1 <= 0) {
        arg1 = 1;
    } else if (arg1 >= 0x101) {
        arg1 = 0x100;
    }

    entry = mus_channels;
    matches = 0;
    if (max_channels > 0) {
        do {
            i++;
            if (arg0 == entry->id) {
                entry->unkB4 = arg1;
                matches++;
                entry->unkB8 = (s32)(entry->unkBA * arg1) >> 7;
            }
            entry++;
        } while (i < max_channels);
    }
    return matches;
}
// clang-format on

// clang-format off
ALMicroTime __MusIntMain(void *arg0) {
    s32 i;
    PlayerCommandState *channel;

    for (i = 0, channel = mus_channels; i < max_channels; i++, channel++) {
        if (channel->pdata == 0) {
            continue;
        }

        channel->channel_frame += (u16)channel->unkB8;
        if (channel->length != 0x7FFF) {
            while ((u32)channel->note_end_frame < (u32)channel->channel_frame && channel->pdata != 0) {
                __MusIntGetNewNote(channel, i);
            }
        }
        if (channel->pdata == 0) {
            continue;
        }

        if (channel->unk60 != 0) {
            __MusIntProcessContinuousVolume(channel);
        }
        if (channel->unk68 != 0) {
            __MusIntProcessContinuousPitchBend(channel);
        }

        if (channel->fadeTarget != -1) {
            channel->fadeTarget--;
            if (channel->fadeTarget == -1) {
                channel->pdata = Fstop(channel, 0);
                if (channel->playing != 0) {
                    channel->playing = 0;
                    alSynStopVoice(&gAudioSynthesizer, &mus_voices[i]);
                }
            }
        }

        if (channel->playing != 0) {
            __MusIntProcessEnvelope(channel);
            __MusIntProcessVibrato(channel);
            __MusIntProcessWobble(channel);
            __MusIntSetPitch(channel, i);
            __MusIntSetVolumeAndPan(channel, i);
        }

        channel->count = (u32)(channel->channel_frame - channel->note_start_frame) >> 8;
        channel->count_float = channel->count;
    }

    mus_next_frame_time++;
    return 1000000 / mus_vsyncs_per_second;
}
// clang-format on

// clang-format off
void __MusIntGetNewNote(PlayerCommandState *cp, s32 x) {
    u8 *seq;
    u8 *durationPos;
    u8 cmd;
    u8 fxMix;
    u32 durationValue;
    u16 baseDuration;
    int zero;
    u32 value;
    int instrumentIndex;
    s32 soundIndex;

    seq = cp->pdata;
    if (seq != NULL) {
        cmd = seq[0];
        while (cmd >= 0x80) {
            seq = jumptable[cmd & 0x7F](cp, seq + 1);
            if (seq == NULL) {
                if (1) {}
                break;
            }
            cmd = seq[0];
        }
    }
    cp->pdata = seq;

    if (seq != NULL) {
        cp->last_note = cp->port_base;
        cmd = (*seq) ^ 0;
        cp->pdata = seq + 1;
        cp->note = cmd;

        if (cp->velocity_on != 0) {
            cp->velocity = mus_default_velocities[*cp->pdata++];
        } else {
            cp->velocity = mus_default_velocities[cp->default_velocity];
        }

        baseDuration = cp->fixed_length;
        if (baseDuration != 0) {
            durationValue = baseDuration;
            durationValue = durationValue & 0xFFFF;
            cp->length = durationValue;
            cp->length_float = (f32)durationValue;
        }

        zero = 0;
        if ((cp->ignore != zero) || (baseDuration == 0)) {
            cp->ignore = 0;
            cmd = *cp->pdata++;
            if (cmd < 0x80) {
                cp->length = cmd;
                cp->length_float = (f32)cmd;
            } else {
                durationPos = cp->pdata;
                cp->length = (cmd & 0x7F) << 8;
                cp->length += *durationPos;
                cp->length_float = cp->length;
                cp->pdata = durationPos + 1;
            }
        }

        value = cp->note_end_frame;
        cp->note_end_frame += cp->length << 8;
        cp->count = 0;
        cp->wobble_current = 0;
        cp->note_start_frame = value;
        cp->count_float = 0.f;
        cp->wobble_count = cp->wobble_off_speed;

        value = cp->note;
        if (value != 0) {
            if (cp->pdrums != NULL) {
                // Fdrums stores a table pointer biased to FIRST_DRUM_NOTE.
                DrumEntry *drum = &cp->pdrums[value];

                cp->wave = drum[-FIRST_DRUM_NOTE].wave;
                cp->pan = drum[-FIRST_DRUM_NOTE].pan / 2;
                Fdefa(cp, cp->song_addr->commands + (drum[-FIRST_DRUM_NOTE].envelope * 7));
                cp->note = (&cp->pdrums[cp->note])[-FIRST_DRUM_NOTE].pitch;
            }

            if (gSoundBankEntryCount <= (instrumentIndex = cp->wave)) {
                soundIndex = 0;
            } else {
                soundIndex = instrumentIndex;
            }

            if (cp->trigger_off == 0) {
                if (cp->playing != 0) {
                    alSynStopVoice(&gAudioSynthesizer, &mus_voices[x]);
                }
                cp->playing = 1;
                cp->old_volume = 0xFFFF;
                cp->old_pan = 0xFF;
                alSynStartVoice(&gAudioSynthesizer, &mus_voices[x], gSoundWaveTable[soundIndex]);
            }

            cp->base_note = gSoundPlayerTuningTable[soundIndex] + cp->note - 5;
            if (cp->env_trigger_off == 0) {
                cp->env_phase = 0;
                cp->env_current = cp->env_init_vol;
                __MusIntInitEnvelope(cp);
            }
            __MusIntSetPitch(cp, x);
            __MusIntSetVolumeAndPan(cp, x);
            fxMix = cp->reverb;
            if (fxMix != cp->old_reverb) {
                cp->old_reverb = fxMix;
                alSynSetFXMix(&gAudioSynthesizer, &mus_voices[x], fxMix);
            }
        } else if (cp->env_phase < 4) {
            cp->env_phase = 4;
            cp->release_frame = cp->channel_frame;
            cp->env_count = 1;
            cp->release_start_vol = cp->env_current;
        }
    } else if (cp->playing != 0) {
        cp->playing = 0;
        alSynStopVoice(&gAudioSynthesizer, &mus_voices[x]);
    }
}
// clang-format on

// clang-format off
void __MusIntSetVolumeAndPan(PlayerCommandState *arg0, s32 arg1) {
    u32 volume;
    s32 stopping;
    int pan;
    u8 oldPan;

    volume = (u32)(arg0->env_current * (*arg0).unkEF * arg0->velocity * arg0->unkB0) >> 13;
    if (volume >= 0x8000U) {
        volume = 0x7FFF;
    }

    if (arg0->soundId == 0) {
        volume *= mus_master_volume_songs;
    } else {
        volume *= mus_master_volume_effects;
    }

    stopping = arg0->fadeTarget;
    volume >>= 15;

    if (stopping != -1) {
        volume = (stopping * volume) / arg0->fadeTime;
    }

    if (volume != arg0->old_volume) {
        arg0->old_volume = volume;
        alSynSetVol(&gAudioSynthesizer, &mus_voices[arg1], (s16)volume, 0xF4240 / mus_vsyncs_per_second);
    }

    stopping = arg0->old_pan;
    oldPan = stopping;
    pan = (((*(u8 *)&arg0->pan) * arg0->unkB2) >> 7) & 0x7F;
    if (pan != oldPan) {
        arg0->old_pan = pan;
        alSynSetPan(&gAudioSynthesizer, &mus_voices[arg1], pan);
    }
}
// clang-format on

// clang-format off
void __MusIntSetPitch(PlayerCommandState *arg0, s32 arg1) {
    f32 frequency;
    f32 temp;

    frequency = U8_TO_FLOAT(arg0->base_note);
    if (arg0->portamentoTime != 0) {
        if (arg0->count <= arg0->portamentoTime) {
            temp = (frequency - arg0->last_note) / (f32)arg0->portamentoTime;
            temp *= arg0->count_float;
            frequency = arg0->last_note + temp;
        }
    }
    arg0->port_base = frequency;
    frequency += arg0->vibratoPitchOffset + (((f32)arg0->pitchOffset) * (1 - arg0->skipPitchOffsetOnce)) +
                 arg0->finePitchOffset + ((f32)arg0->wobble_current);
    arg0->skipPitchOffsetOnce = 0;
    frequency += gSoundPlayerPitchOffsets[arg0->wave];
    frequency += (f32)arg0->pitchBendDepth * (1.0 / 64.0) * ((f32)arg0->pitchBendValue - 64.0);
    frequency += arg0->handlePitchOffset;
    if (frequency == arg0->cachedPitch) {
        return;
    }
    arg0->cachedPitch = frequency;
    frequency = __MusIntPowerOf2(frequency * (1.0 / 12.0));
    if (frequency < 0) {
        frequency = 0;
    }
    if (frequency > 2.0) {
        frequency = 2.0;
        arg0->velocity = 0;
    }
    alSynSetPitch(&gAudioSynthesizer, &mus_voices[arg1], frequency);
}
// clang-format on

void __MusIntInitEnvelope(PlayerCommandState *arg0) {
    u16 temp_v0;

    if (arg0->length != 0x7FFF) {
        temp_v0 = arg0->unkC2;
        if (temp_v0 != 0) {
            arg0->release_frame = arg0->note_start_frame + (temp_v0 << 8);
        } else {
            arg0->release_frame = arg0->note_end_frame - (arg0->unkC4 << 8);
        }
    } else {
        arg0->release_frame = 0x7FFFFFFF;
    }

    arg0->env_current = arg0->env_init_vol;
    arg0->env_count = arg0->unkF4;
    arg0->env_phase = 1;
}

void __MusIntProcessEnvelope(PlayerCommandState *arg0) {
    u32 env_phase_count;
    u8 phase;
    f32 initial_level;
    u8 rate;
    f32 envelope_value;
    u8 start_level;
    f32 release_amount;

    if (!arg0->env_phase) {
        return;
    }

    if ((arg0->channel_frame >= arg0->release_frame) && (arg0->env_phase < 4)) {
        arg0->env_phase = 4;
        arg0->env_count = 1;
        arg0->release_start_vol = arg0->env_current;
    }

    arg0->env_count--;
    if (!arg0->env_count) {
        rate = arg0->unkF4;
        phase = arg0->env_phase;
        arg0->env_count = rate;
        switch (arg0->env_phase) {
            case 1:
                env_phase_count = (u32)(arg0->channel_frame - arg0->note_start_frame) >> 8;
                env_phase_count = env_phase_count / rate;
                if (env_phase_count < arg0->unkFB) {
                    start_level = arg0->env_init_vol;
                    envelope_value = arg0->unkF6 - start_level;
                    envelope_value *= arg0->unk30;
                    envelope_value *= (f32)env_phase_count;
                    initial_level = (f32)start_level;
                    arg0->env_current = (s32)(initial_level + envelope_value);
                    return;
                } else {
                    arg0->env_phase = arg0->env_phase + 1;
                    arg0->env_current = arg0->unkF6;
                    return;
                }
            case 2:
                env_phase_count = ((u32)(arg0->channel_frame - arg0->note_start_frame) >> 8) - arg0->unkFB;
                env_phase_count = env_phase_count / rate;
                if (env_phase_count < arg0->unkFC) {
                    envelope_value = arg0->unkF7 - arg0->unkF6;
                    envelope_value *= arg0->unk34;
                    envelope_value *= (f32)env_phase_count;
                    arg0->env_current = (s32)((f32)arg0->unkF6 + envelope_value);
                    return;
                } else {
                    arg0->env_phase = arg0->env_phase + 1;
                    arg0->env_current = arg0->unkF7;
                    return;
                }
            case 3:
                return;
            case 4:
                env_phase_count = (u32)(arg0->channel_frame - arg0->release_frame) >> 8;
                env_phase_count = env_phase_count / rate;
                if (env_phase_count < arg0->unkFD) {
                    release_amount = arg0->release_start_vol;
                    release_amount *= arg0->unk38;
                    release_amount *= (f32)env_phase_count;
                    arg0->env_current = (s32)((f32)arg0->release_start_vol - release_amount);
                    return;
                } else {
                    arg0->env_phase = arg0->env_phase + 1;
                    arg0->env_current = 0;
                    return;
                }
        }
    }
}

void __MusIntProcessWobble(PlayerCommandState *arg0) {
    u8 temp_t7;
    u8 temp_v0;

    if (1) {
        temp_t7 = (arg0->wobble_count & 0xFFFFU) - 1;
    }
    arg0->wobble_count = temp_t7;
    if ((temp_t7 & 0xFF) == 0) {
        temp_v0 = arg0->unkEB;
        if (temp_v0 != 0) {
            if (arg0->wobble_current == 0) {
                arg0->wobble_count = temp_v0;
                arg0->wobble_current = arg0->unk119;
                return;
            }
            arg0->wobble_current = 0;
            arg0->wobble_count = arg0->wobble_off_speed;
        }
    }
}

void __MusIntProcessVibrato(PlayerCommandState *arg0) {
    s32 temp_v1;
    f32 temp_fv1;
    u8 temp_v0;

    temp_v0 = arg0->unkE9;
    if (temp_v0 != 0) {
        temp_v1 = arg0->count - arg0->unk105;
        if (temp_v1 > 0) {
            temp_fv1 =
                sinf((f32)((f64)((temp_v1 / (f32)temp_v0) * ((float)2.0)) * 3.1415926000000001)) * arg0->vibratoDepth;
            arg0->vibratoPitchOffset = temp_fv1;
        }
    }
}

void __MusIntProcessContinuousVolume(PlayerCommandState *arg0) {
    u16 temp_c8;
    s32 one = 1;
    s32 new_var;
    u8 temp_v0;
    u8 temp_t2;
    u8 temp_t4;
    s16 temp_s16;
    u16 temp_t6;
    s32 temp_t9;
    u16 temp_t0;

    if ((u32)arg0->unk4 < (u32)arg0->channel_frame) {
        do {
            temp_t9 = (s16)(temp_c8 = arg0->unkC8) - one;
            arg0->unk4 = arg0->unk4 + 0x100;
            arg0->unkC8 = temp_t9;
            temp_t0 = (temp_t9 ^ (temp_v0 = 0)) & 0xFFFF;
            if (!temp_t0) {
                temp_v0 = *arg0->unk60++;
                if ((s32)temp_v0 >= 0x80) {
                    temp_t2 = temp_v0 & 0x7F;
                    arg0->unkEF = temp_t2;
                    temp_v0 = *arg0->unk60++;
                    temp_t0 = one;
                    if ((s32)temp_v0 >= 0x80) {
                        temp_t4 = temp_v0 & 0x7F;
                        temp_s16 = temp_t4 << 8;
                        temp_t6 = temp_s16;
                        arg0->unkC8 = (s16)temp_t6;
                        arg0->unkC8 = temp_t6 + *arg0->unk60++ + (new_var = 2);
                    } else {
                        arg0->unkC8 = temp_v0 + 2;
                    }
                } else {
                    arg0->unkEF = temp_v0;
                    arg0->unkC8 = one;
                }
            }
        } while ((u32)arg0->unk4 < (u32)arg0->channel_frame);
    }
}

void __MusIntProcessContinuousPitchBend(PlayerCommandState *arg0) {
    u16 temp_ca;
    s32 one = 1;
    s32 new_var;
    u8 temp_v0;
    u8 temp_t2;
    u8 temp_t4;
    s16 temp_s16;
    u16 temp_t6;
    s32 temp_t9;
    u16 temp_t0;

    if ((u32)arg0->unk8 < (u32)arg0->channel_frame) {
        do {
            temp_t9 = (s16)(temp_ca = arg0->unkCA) - one;
            arg0->unk8 = arg0->unk8 + 0x100;
            arg0->unkCA = temp_t9;
            temp_t0 = (temp_t9 ^ (temp_v0 = 0)) & 0xFFFF;
            if (!temp_t0) {
                temp_v0 = *arg0->unk68++;
                if ((s32)temp_v0 >= 0x80) {
                    temp_t2 = temp_v0 & 0x7F;
                    arg0->pitchBendValue = temp_t2;
                    temp_v0 = *arg0->unk68++;
                    temp_t0 = one;
                    if ((s32)temp_v0 >= 0x80) {
                        temp_t4 = temp_v0 & 0x7F;
                        temp_s16 = temp_t4 << 8;
                        temp_t6 = temp_s16;
                        arg0->unkCA = (s16)temp_t6;
                        arg0->unkCA = temp_t6 + *arg0->unk68++ + (new_var = 2);
                    } else {
                        arg0->unkCA = temp_v0 + 2;
                    }
                } else {
                    arg0->pitchBendValue = temp_v0;
                    arg0->unkCA = one;
                }
            }
        } while ((u32)arg0->unk8 < (u32)arg0->channel_frame);
    }
}

f32 __MusIntPowerOf2(f32 arg0) {
    f32 square;
    f32 fourth;

    if (arg0 == 0.0f) {
        return 1.0f;
    }

    if (arg0 > 0.0f) {
        square = arg0 * arg0;
        fourth = square * square;
        return (f32)(((f64)arg0 * 0.69314718055994495) + 1.0 + ((f64)square * 0.240226506959101) +
                     ((f64)(square * arg0) * 0.055504108664821597) + ((f64)fourth * 0.0096181291076284803) +
                     ((f64)(fourth * arg0) * 0.00133335581464284) + ((f64)(fourth * square) * 0.00015403530393381601));
    }

    arg0 = -arg0;
    square = arg0 * arg0;
    fourth = square * square;
    return (f32)(1.0 /
                 (((f64)arg0 * 0.69314718055994495) + 1.0 + ((f64)square * 0.240226506959101) +
                  ((f64)(square * arg0) * 0.055504108664821597) + ((f64)fourth * 0.0096181291076284803) +
                  ((f64)(fourth * arg0) * 0.00133335581464284) + ((f64)(fourth * square) * 0.00015403530393381601)));
}

void __MusIntRemapPtrBank(PlayerCommandBank *bank, s32 sampleBaseOffset) {
    s32 i;
    ALWaveTable *wave;

    gSoundBankEntryCount = (gCurrentSoundBank = bank)->waveCount;
    gSoundWaveTable = alHeapDBAlloc(0, 0, &gSoundPlayerHeap, 1, gSoundBankEntryCount * sizeof(*gSoundWaveTable));

    i = 0;
    if (gSoundBankEntryCount > 0) {
        do {
            gSoundWaveTable[i] = (ALWaveTable *)(gCurrentSoundBank->waveTableOffsets[i] + (s32)gCurrentSoundBank);
            wave = gSoundWaveTable[i];
            if (wave->flags == 0) {
                wave->base += sampleBaseOffset;
                gSoundWaveTable[i]->flags = 1;
                wave = gSoundWaveTable[i];
                if (wave->waveInfo.adpcmWave.loop != 0) {
                    wave->waveInfo.adpcmWave.loop =
                        (ALADPCMloop *)((s32)wave->waveInfo.adpcmWave.loop + (s32)gCurrentSoundBank);
                    wave = gSoundWaveTable[i];
                }
                if (wave->type == AL_ADPCM_WAVE) {
                    wave->waveInfo.adpcmWave.book = (ALADPCMBook *)((s32)wave->waveInfo.adpcmWave.book + (s32)bank);
                }
            }
            i++;
        } while (i < gSoundBankEntryCount);
    }
    osWritebackDCacheAll();
}

s32 __MusIntRandom(s32 arg0) {
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_v0;
    f32 temp_f0;
    f32 temp_f10;

    for (var_v0 = 0; var_v0 != 8;) {
        var_v0 += 4;
        temp_v1 = mus_random_seed & 0x48000000;
        mus_random_seed *= 2;
        if ((temp_v1 == 0x48000000) || (temp_v1 == 0x08000000)) {
            mus_random_seed |= 1;
        }
        temp_v1_2 = mus_random_seed & 0x48000000;
        mus_random_seed *= 2;
        if ((temp_v1_2 == 0x48000000) || (temp_v1_2 == 0x08000000)) {
            mus_random_seed |= 1;
        }
        temp_v1_3 = mus_random_seed & 0x48000000;
        mus_random_seed *= 2;
        if ((temp_v1_3 == 0x48000000) || (temp_v1_3 == 0x08000000)) {
            mus_random_seed |= 1;
        }
        temp_v1_4 = mus_random_seed & 0x48000000;
        mus_random_seed *= 2;
        if ((temp_v1_4 == 0x48000000) || (temp_v1_4 == 0x08000000)) {
            mus_random_seed |= 1;
        }
    }

    temp_f0 = (f32)mus_random_seed / 65536.0f;
    temp_f10 = (f32)arg0;
    temp_f0 = temp_f0 / 65536.0f;
    return (s32)(temp_f10 * temp_f0);
}

void __MusIntInitialiseChannel(PlayerCommandState *arg0) {
    u8 temp_v0;
    PlayerCommandClearBlock *var_v1;
    s32 var_a1;
    u16 temp_t9;

    temp_v0 = arg0->playing;
    arg0->pdata = 0;

    var_v1 = (PlayerCommandClearBlock *)arg0;
    var_a1 = 0;
loop:
    var_a1 += 4;
    var_v1->unk1 = 0;
    var_v1->unk2 = 0;
    var_v1->unk3 = 0;
    var_v1++;
    var_v1[-1].unk0 = 0;
    if (var_a1 != sizeof(PlayerCommandState)) {
        goto loop;
    }

    arg0->old_volume = 0xFFFF;
    arg0->old_reverb = 0xFF;
    arg0->old_pan = 0xFF;
    arg0->cachedPitch = 99.9f;
    temp_t9 = 0x6000 / mus_vsyncs_per_second;
    arg0->length = 1;
    arg0->velocity_on = 0;
    arg0->default_velocity = 0x7F;
    arg0->unkEF = 0x7F;
    arg0->pitchBendValue = 0x40;
    arg0->pitchBendDepth = 2;
    *(u8 *)&arg0->pan = 0x40;
    arg0->unkC8 = 1;
    arg0->unkCA = 1;
    arg0->fadeTarget = -1;
    arg0->unkB0 = 0x80;
    arg0->unkBA = temp_t9;
    arg0->unkB8 = temp_t9;
    arg0->unkB2 = 0x80;
    arg0->unkB4 = 0x80;
    arg0->playing = temp_v0;
    arg0->soundId = 0;
}

s32 __MusIntFindChannel(s32 arg0, s32 arg1) {
    s32 i;
    PlayerCommandState *entry;

    entry = mus_channels;
    i = 0;
    if (max_channels > 0) {
        do {
            if (entry->pdata == 0) {
                return i;
            }
            i++;
            entry++;
        } while (i < max_channels);
    }
    return -1;
}

void __MusIntMemSet(void *p, unsigned char c, s32 n) {
    u8 *q = p;

    while (n--) {
        *(q++) = c;
    }
}

s32 __MusIntStartEffect(PlayerCommandState *arg0, s32 soundId, s32 arg2, s32 arg3, s32 arg4) {
    u8 *temp_v1;

    __MusIntInitialiseChannel(arg0);
    arg0->soundId = soundId;
    arg0->unkB0 = arg2;
    arg0->unkB2 = arg3;
    arg0->id = mus_current_handle;
    mus_current_handle += 1;
    arg0->unk20 = arg4;
    temp_v1 = libmus_fxheader_current[soundId];
    arg0->restartPos = temp_v1;
    arg0->pdata = temp_v1;
    return arg0->id;
}
