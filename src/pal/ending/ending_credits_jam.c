/* PAL copy: shared C for verified functions; assembly for remaining functions. */
#include "common.h"
#include "game/engine/callback_task_scheduler.h"
#include "game/ending/ending_credits_effects.h"
#include "game/ending/ending_credits_flow.h"
#include "game/ending/ending_credits_jam.h"
#include "game/ending/ending_credits_linda.h"
#include "game/menu/main_menu/main_menu_scene_model.h"
#include "game/menu/main_menu/main_menu_scene_model_renderer.h"

void updateEndingJamFinalPose(EndingCreditsCharacterActor *arg0) {
    stepMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
}

void updateEndingJamStartFinalPose(EndingCreditsCharacterActor *arg0) {
    stepMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    if (gEndingCreditsSequencePhase == 0x41) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamFinalPose);
        setMainMenuSceneModelAnimation(2, 0x56);
        arg0->rotation.y = 0xC00;
        setMainMenuSceneModelRotation(2, arg0->rotation.x, arg0->rotation.y, arg0->rotation.z);
    }
}

// clang-format off
void waitEndingJamPhase40(EndingCreditsCharacterActor *arg0) {
    loopMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    if (gEndingCreditsSequencePhase == 0x40) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamStartFinalPose);
        setMainMenuSceneModelAnimation(2, 0x68);
    }
}
// clang-format on

void updateEndingJamWaitBeforePhase40(EndingCreditsCharacterActor *arg0) {
    u16 *p;
    loopMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    p = &arg0->stateTimer;
    (*p)++;
    if (*p == 0x1E) {
        *p = 0;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)waitEndingJamPhase40);
        gEndingCreditsSequencePhase = 0x3F;
    }
}

// clang-format off
void updateEndingJamPhase3FAnim3(EndingCreditsCharacterActor *arg0) {
    s32 sp1C;
    s32 sp18;

    sp18 = stepMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    if (sp18 == 1) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamWaitBeforePhase40);
        setMainMenuSceneModelAnimation(2, 0x67);
    }
}
// clang-format on

void updateEndingJamPhase3FAnim2(EndingCreditsCharacterActor *arg0) {
    s32 sp1C;
    s32 sp18;

    sp18 = stepMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    if (sp18 == 1) {
        u16 *p = &arg0->stateTimer;
        (*p)++;
        if (*p == 0x1E) {
            *p = 0;
            setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamPhase3FAnim3);
            setMainMenuSceneModelAnimation(2, 0x66);
        }
    }
}

void updateEndingJamPhase3FAnim1(EndingCreditsCharacterActor *arg0) {
    s32 sp1C;
    s32 sp18;

    sp18 = stepMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    if (sp18 == 1) {
        u16 *p = &arg0->stateTimer;
        (*p)++;
        if (*p == 0x14) {
            *p = 0;
            setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamPhase3FAnim2);
            setMainMenuSceneModelAnimation(2, 0x65);
            spawnEndingCreditsPhaseAdvanceSparkle(-0x1F, -0x6B);
        }
    }
}

// clang-format off
void waitEndingJamPhase3E(EndingCreditsCharacterActor *arg0) {
    loopMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    if (gEndingCreditsSequencePhase == 0x3E) {
        arg0->stateTimer = 0;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamPhase3FAnim1);
        setMainMenuSceneModelAnimation(2, 0x64);
    }
}
// clang-format on

void updateEndingJamSetPhase3D(EndingCreditsCharacterActor *arg0) {
    u16 *p;
    loopMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    p = &arg0->stateTimer;
    (*p)++;
    if (*p == 0x32) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)waitEndingJamPhase3E);
        gEndingCreditsSequencePhase = 0x3D;
    }
}

// clang-format off
void updateEndingJamPhase3DPrep(EndingCreditsCharacterActor *arg0) {
    s32 sp1C;
    s32 sp18;

    sp18 = stepMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    if (sp18 == 1) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamSetPhase3D);
        setMainMenuSceneModelAnimation(2, 0x63);
    }
}
// clang-format on

// clang-format off
void updateEndingJamWaitBeforePhase3D(EndingCreditsCharacterActor *arg0) {
    if (stepMainMenuSceneModelAnimation(2) == 1) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamPhase3DPrep);
        setMainMenuSceneModelAnimation(2, 0x62);
    }
    addMainMenuSceneModelDrawCallback(2);
}
// clang-format on

// clang-format off
void updateEndingJamWaitBeforeIdleAnim2(EndingCreditsCharacterActor *arg0) {
    if (stepMainMenuSceneModelAnimation(2) == 1) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamWaitBeforePhase3D);
        setMainMenuSceneModelAnimation(2, 0x23);
    }
    addMainMenuSceneModelDrawCallback(2);
}
// clang-format on

void updateEndingJamWaitBeforeIdleAnim1(EndingCreditsCharacterActor *arg0) {
    if (stepMainMenuSceneModelAnimation(2) == 1) {
        u16 *p = &arg0->stateTimer;
        (*p)++;
        if (*p == 0xF) {
            *p = 0;
            setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamWaitBeforeIdleAnim2);
            setMainMenuSceneModelAnimation(2, 0x22);
        }
    }
    addMainMenuSceneModelDrawCallback(2);
}

void updateEndingJamHopRightToIdle(EndingCreditsCharacterActor *arg0) {
    s32 unused;
    s32 sp20;
    s32 var_v0;

    sp20 = stepMainMenuSceneModelAnimation(2);
    if (arg0->stateTimer < 5) {
        var_v0 = 1;
    } else {
        var_v0 = -1;
    }
    arg0->position.x += 0x5D000;
    arg0->position.y += var_v0 * 0x60000;
    arg0->stateTimer = arg0->stateTimer + 1;
    setMainMenuSceneModelPosition(2, arg0->position.x, arg0->position.y, arg0->position.z);
    addMainMenuSceneModelDrawCallback(2);
    if (sp20 == 1) {
        arg0->stateTimer = 0;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamWaitBeforeIdleAnim1);
        setMainMenuSceneModelAnimation(2, 0x21);
    }
}

void updateEndingJamSlideLeftSetPhase3B(EndingCreditsCharacterActor *arg0) {
    loopMainMenuSceneModelAnimation(2);
    arg0->position.x += 0xFFF70000;
    if (arg0->position.x < (s32)0xFFA00001) {
        arg0->position.x = 0xFFA00000;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamHopRightToIdle);
        arg0->rotation.y = 0xC00;
        setMainMenuSceneModelRotation(2, arg0->rotation.x, arg0->rotation.y, arg0->rotation.z);
        setMainMenuSceneModelAnimation(2, 0x20);
        gEndingCreditsSequencePhase = 0x3B;
        gEndingCreditsCharacterAuraDoneFlags[ENDING_CREDITS_CHARACTER_JAM] = 1;
    }
    setMainMenuSceneModelPosition(2, arg0->position.x, arg0->position.y, arg0->position.z);
    addMainMenuSceneModelDrawCallback(2);
}

// clang-format off
void waitEndingJamPhase3A(EndingCreditsCharacterActor *arg0) {
    loopMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    if (gEndingCreditsSequencePhase == 0x3A) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamSlideLeftSetPhase3B);
    }
}
// clang-format on

void updateEndingJamSlideRightToCenter(EndingCreditsCharacterActor *arg0) {
    loopMainMenuSceneModelAnimation(2);
    arg0->position.x += 0x24000;
    if (arg0->position.x >= 0x100000) {
        arg0->position.x = 0x100000;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)waitEndingJamPhase3A);
    }
    setMainMenuSceneModelPosition(2, arg0->position.x, arg0->position.y, arg0->position.z);
    addMainMenuSceneModelDrawCallback(2);
}

// clang-format off
void waitEndingJamPhase38(EndingCreditsCharacterActor *arg0) {
    loopMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    if (gEndingCreditsSequencePhase == 0x38) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamSlideRightToCenter);
    }
}
// clang-format on

// clang-format off
void updateEndingJamSlideLeftFromFarRight(EndingCreditsCharacterActor *arg0) {
    s32 var_a1;
    EndingCreditsCharacterActor *new_var;

    loopMainMenuSceneModelAnimation(2);
    new_var = arg0;
    var_a1 = (new_var->position.x += -0x48000);
    if (var_a1 < -0x7FFFFF) {
        new_var->position.x = -0x800000;
        setCallbackTaskCallback(new_var, (CallbackTaskCallback)waitEndingJamPhase38);
        var_a1 = arg0->position.x;
    } else if ((var_a1 < 0x1300001) && (gEndingCreditsSequencePhase == 0x33)) {
        gEndingCreditsSequencePhase = 0x34;
        var_a1 = arg0->position.x;
    }
    setMainMenuSceneModelPosition(2, var_a1, arg0->position.y, arg0->position.z);
    addMainMenuSceneModelDrawCallback(2);
}
// clang-format on

void waitEndingJamPhase33Aura(EndingCreditsCharacterActor *arg0) {
    if (gEndingCreditsSequencePhase == 0x33) {
        u16 *p = &arg0->stateTimer;
        (*p)++;
        if (*p == 0x14) {
            *p = 0;
            setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamSlideLeftFromFarRight);
            arg0->position.x = 0x1900000;
            arg0->position.z = 0x120000;
            gEndingCreditsCharacterAuraDoneFlags[ENDING_CREDITS_CHARACTER_JAM] = 0;
            spawnEndingCreditsCharacterAura(0x18, -0x36, 2, 1);
        }
    }
}

void updateEndingJamDashOffLeftSetPhase31(EndingCreditsCharacterActor *arg0) {
    loopMainMenuSceneModelAnimation(2);
    arg0->position.x += 0xFFFB8000;
    if (arg0->position.x < (s32)0xFE700001) {
        arg0->position.x = 0xFE700000;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)waitEndingJamPhase33Aura);
        gEndingCreditsSequencePhase = 0x31;
        gEndingCreditsCharacterAuraDoneFlags[ENDING_CREDITS_CHARACTER_JAM] = 1;
    }
    setMainMenuSceneModelPosition(2, arg0->position.x, arg0->position.y, arg0->position.z);
    addMainMenuSceneModelDrawCallback(2);
}

void updateEndingJamVanishRetreat(EndingCreditsCharacterActor *arg0) {
    s32 unused;
    s32 sp20;

    sp20 = stepMainMenuSceneModelAnimation(2);
    arg0->position.x += 0xFFF00000;
    arg0->stateTimer += 1;
    if (arg0->stateTimer < 3) {
        arg0->position.y += 0x140000;
    } else {
        arg0->position.y += 0xFFEC0000;
    }
    setMainMenuSceneModelPosition(2, arg0->position.x, arg0->position.y, arg0->position.z);
    addMainMenuSceneModelDrawCallback(2);
    if (sp20 == 1) {
        arg0->stateTimer = 0;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamDashOffLeftSetPhase31);
        arg0->position.y = 0;
        setMainMenuSceneModelPosition(2, arg0->position.x, 0, arg0->position.z);
        setMainMenuSceneModelAnimation(2, 0x1B);
        gEndingCreditsCharacterAuraDoneFlags[ENDING_CREDITS_CHARACTER_JAM] = 0;
        spawnEndingCreditsCharacterAura(0x18, -0x36, 2, 1);
    }
}

// clang-format off
void waitEndingJamPhase2F(EndingCreditsCharacterActor *arg0) {
    addMainMenuSceneModelDrawCallback(2);
    if (gEndingCreditsSequencePhase == 0x2F) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamVanishRetreat);
        setMainMenuSceneModelAnimation(2, 0x4E);
        spawnEndingCreditsCharacterVanishPoof(8, -0x40, 2, 0);
    }
}
// clang-format on

void updateEndingJamDriftAfterPhase2D(EndingCreditsCharacterActor *arg0) {
    loopMainMenuSceneModelAnimation(2);
    arg0->position.x = arg0->position.x + 0x2000;
    setMainMenuSceneModelPosition(2, arg0->position.x, arg0->position.y, arg0->position.z);
    addMainMenuSceneModelDrawCallback(2);
    if (gEndingCreditsSequencePhase == 0x2D) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)waitEndingJamPhase2F);
    }
}

void updateEndingJamWaitThenSetPhase2C(EndingCreditsCharacterActor *arg0) {
    u16 *p;
    loopMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    p = &arg0->stateTimer;
    (*p)++;
    if (*p == 0x19) {
        gEndingCreditsSequencePhase = 0x2C;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamDriftAfterPhase2D);
        *p = 0;
    }
}

void updateEndingJamRunLeftThenPhase2C(EndingCreditsCharacterActor *arg0) {
    if (stepMainMenuSceneModelAnimation(2) == 0) {
        arg0->position.x = arg0->position.x + 0xFFF60000;
    } else {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamWaitThenSetPhase2C);
        setMainMenuSceneModelAnimation(2, 0x44);
        arg0->position.z = 0xFFFF0000;
        arg0->stateTimer = 0;
    }
    setMainMenuSceneModelPosition(2, arg0->position.x, arg0->position.y, arg0->position.z);
    addMainMenuSceneModelDrawCallback(2);
}

void updateEndingJamSlideFarLeft(EndingCreditsCharacterActor *arg0) {
    loopMainMenuSceneModelAnimation(2);
    arg0->position.x += 0xFFFC8000;
    arg0->position.z += 0xFFFF0000;
    if (arg0->position.x < (s32)0xFFA80001) {
        arg0->position.x = 0xFF780000;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamRunLeftThenPhase2C);
        setMainMenuSceneModelAnimation(2, 0x43);
        arg0->stateTimer = 0;
    }
    setMainMenuSceneModelPosition(2, arg0->position.x, arg0->position.y, arg0->position.z);
    addMainMenuSceneModelDrawCallback(2);
}

// clang-format off
void waitEndingJamPhase2A(EndingCreditsCharacterActor *arg0) {
    loopMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    if (gEndingCreditsSequencePhase == 0x2A) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamSlideFarLeft);
        arg0->position.z = 0xFFFC0000;
    }
}
// clang-format on

void updateEndingJamSlideRightToPose(EndingCreditsCharacterActor *arg0) {
    loopMainMenuSceneModelAnimation(2);
    arg0->position.x += 0x2D000;
    if (arg0->position.x >= 0xF00000) {
        arg0->position.x = 0xF00000;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)waitEndingJamPhase2A);
        gEndingCreditsSequencePhase = 0x29;
        gEndingCreditsCharacterAuraDoneFlags[ENDING_CREDITS_CHARACTER_JAM] = 1;
        spawnEndingCreditsCharacterLoopingSparkle(-0x10, -0x4E, 2);
    }
    setMainMenuSceneModelPosition(2, arg0->position.x, arg0->position.y, arg0->position.z);
    addMainMenuSceneModelDrawCallback(2);
}

// clang-format off
void waitEndingJamPhase28(EndingCreditsCharacterActor *arg0) {
    loopMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    if (gEndingCreditsSequencePhase == 0x28) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamSlideRightToPose);
    }
}
// clang-format on

void updateEndingJamSlideRightToMarker(EndingCreditsCharacterActor *arg0) {
    loopMainMenuSceneModelAnimation(2);
    arg0->position.x += 0x2E000;
    if (arg0->position.x >= (s32)0xFFD00000) {
        arg0->position.x = 0xFFD00000;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)waitEndingJamPhase28);
    }
    setMainMenuSceneModelPosition(2, arg0->position.x, arg0->position.y, arg0->position.z);
    addMainMenuSceneModelDrawCallback(2);
}

void waitEndingJamBeforeMarkerSlide(EndingCreditsCharacterActor *arg0) {
    u16 *p;
    loopMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    p = &arg0->stateTimer;
    (*p)++;
    if (*p == 0xF) {
        *p = 0;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamSlideRightToMarker);
    }
}

void updateEndingJamSlideLeftToMarker(EndingCreditsCharacterActor *arg0) {
    loopMainMenuSceneModelAnimation(2);
    arg0->position.x += 0xFFFD2000;
    if (arg0->position.x < (s32)0xFF800001) {
        arg0->position.x = 0xFF800000;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)waitEndingJamBeforeMarkerSlide);
    }
    setMainMenuSceneModelPosition(2, arg0->position.x, arg0->position.y, arg0->position.z);
    addMainMenuSceneModelDrawCallback(2);
}

void updateEndingJamWaitThenSetPhase27(EndingCreditsCharacterActor *arg0) {
    u16 *p;
    loopMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    p = &arg0->stateTimer;
    (*p)++;
    if (*p == 0x19) {
        *p = 0;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamSlideLeftToMarker);
        gEndingCreditsSequencePhase = 0x27;
    }
}

void updateEndingJamSlideRightToPhase27Start(EndingCreditsCharacterActor *arg0) {
    loopMainMenuSceneModelAnimation(2);
    arg0->position.x += 0x20000;
    if (arg0->position.x >= (s32)0xFFD80000) {
        arg0->position.x = 0xFFD80000;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamWaitThenSetPhase27);
    }
    setMainMenuSceneModelPosition(2, arg0->position.x, arg0->position.y, arg0->position.z);
    addMainMenuSceneModelDrawCallback(2);
}

void startEndingJamPhase26Slide(EndingCreditsCharacterActor *arg0) {
    loopMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    gEndingCreditsSequencePhase = 0x26;
    if (gEndingCreditsSequencePhase != 0) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamSlideRightToPhase27Start);
    }
}

void updateEndingJamSlideLeftSetPhase25(EndingCreditsCharacterActor *arg0) {
    s32 *temp_a2;
    s32 var_a1;

    loopMainMenuSceneModelAnimation(2);
    var_a1 = (arg0->position.x += 0xFFFD4000);
    if (var_a1 < (s32)0xFF550001) {
        arg0->position.x = 0xFF550000;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)startEndingJamPhase26Slide);
        gEndingCreditsSequencePhase = 0x25;
        var_a1 = arg0->position.x;
    }
    temp_a2 = &arg0->position.y;
    setMainMenuSceneModelPosition(2, var_a1, *temp_a2, arg0->position.z);
    addMainMenuSceneModelDrawCallback(2);
}

void waitEndingJamBeforeDiagonalSlide(EndingCreditsCharacterActor *arg0) {
    loopMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    if (gEndingCreditsSequencePhase == 0x24) {
        u16 *p = &arg0->stateTimer;
        (*p)++;
        if (*p == 0x12) {
            *p = 0;
            setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamSlideLeftSetPhase25);
        }
    }
}

// clang-format off
void updateEndingJamDiagonalSlideSetPhase22(EndingCreditsCharacterActor *arg0) {
    s32 var_a1;

    loopMainMenuSceneModelAnimation(2);
    var_a1 = (arg0->position.x -= -0x28000);
    if (var_a1 >= (s32)0xFFD00000) {
        arg0->position.x = 0xFFD00000;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)waitEndingJamBeforeDiagonalSlide);
        var_a1 = arg0->position.x;
    }
    if ((var_a1 >= (s32)0xFFA00000) && (gEndingCreditsSequencePhase == 0x21)) {
        gEndingCreditsSequencePhase = 0x22;
        var_a1 = arg0->position.x;
    }
    setMainMenuSceneModelPosition(2, var_a1, arg0->position.y, arg0->position.z);
    addMainMenuSceneModelDrawCallback(2);
}
// clang-format on

void waitEndingJamPhase21Aura(EndingCreditsCharacterActor *arg0) {
    if (gEndingCreditsSequencePhase == 0x21) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamDiagonalSlideSetPhase22);
        gEndingCreditsCharacterAuraDoneFlags[ENDING_CREDITS_CHARACTER_JAM] = 0;
        spawnEndingCreditsCharacterAura(0x18, -0x36, 2, 1);
    }
}

void updateEndingJamExitLeftAfterPhase21(EndingCreditsCharacterActor *arg0) {
    s32 *temp_a2;
    s32 var_a1;

    loopMainMenuSceneModelAnimation(2);
    var_a1 = (arg0->position.x += 0xFFFA0000);
    if (var_a1 < (s32)0xFE700001) {
        arg0->position.x = 0xFE700000;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)waitEndingJamPhase21Aura);
        gEndingCreditsCharacterAuraDoneFlags[ENDING_CREDITS_CHARACTER_JAM] = 1;
        var_a1 = arg0->position.x;
    }
    temp_a2 = &arg0->position.y;
    setMainMenuSceneModelPosition(2, var_a1, *temp_a2, arg0->position.z);
    addMainMenuSceneModelDrawCallback(2);
}

void updateEndingJamAfterVanishWait(EndingCreditsCharacterActor *arg0) {
    s32 var_a1;

    loopMainMenuSceneModelAnimation(2);
    var_a1 = (arg0->position.x += 0xFFFB0000);
    if (var_a1 < (s32)0xFF600001) {
        arg0->position.x = 0xFF600000;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamExitLeftAfterPhase21);
        setMainMenuSceneModelAnimation(2, 0x1B);
        arg0->rotation.y = 0xC00;
        setMainMenuSceneModelRotation(2, arg0->rotation.x, arg0->rotation.y, arg0->rotation.z);
        gEndingCreditsSequencePhase = 0x20;
        gEndingCreditsCharacterAuraDoneFlags[ENDING_CREDITS_CHARACTER_JAM] = 0;
        spawnEndingCreditsCharacterAura(0x18, -0x36, 2, 1);
        var_a1 = arg0->position.x;
    }
    setMainMenuSceneModelPosition(2, var_a1, arg0->position.y, arg0->position.z);
    addMainMenuSceneModelDrawCallback(2);
}

void updateEndingJamWaitBeforeVanishReturn(EndingCreditsCharacterActor *arg0) {
    s32 sp1C;
    s32 sp18;

    sp18 = stepMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    if (sp18 == 1) {
        u16 *p = &arg0->stateTimer;
        (*p)++;
        if (*p == 0x14) {
            *p = 0;
            setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamAfterVanishWait);
            setMainMenuSceneModelAnimation(2, 0x48);
        }
    }
}

// clang-format off
void startEndingJamVanishReturn(EndingCreditsCharacterActor *arg0) {
    s32 sp1C;
    s32 sp18;

    sp18 = stepMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    if (sp18 == 1) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamWaitBeforeVanishReturn);
        setMainMenuSceneModelAnimation(2, 0x47);
        spawnEndingCreditsCharacterVanishPoof(5, -0x46, 2, 0);
    }
}
// clang-format on

void updateEndingJamSlideLeftThenVanish(EndingCreditsCharacterActor *arg0) {
    if (stepMainMenuSceneModelAnimation(2) == 0) {
        arg0->position.x += 0xFFFE0000;
        setMainMenuSceneModelPosition(2, arg0->position.x, arg0->position.y, arg0->position.z);
    } else {
        u16 *p = &arg0->stateTimer;
        (*p)++;
        if (*p == 0xF) {
            *p = 0;
            setCallbackTaskCallback(arg0, (CallbackTaskCallback)startEndingJamVanishReturn);
            setMainMenuSceneModelAnimation(2, 0x46);
        }
    }
    addMainMenuSceneModelDrawCallback(2);
}

// clang-format off
void waitEndingJamPhase1E(EndingCreditsCharacterActor *arg0) {
    addMainMenuSceneModelDrawCallback(2);
    if (gEndingCreditsSequencePhase == 0x1E) {
        arg0->stateTimer = 0;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamSlideLeftThenVanish);
        setMainMenuSceneModelAnimation(2, 0x45);
        spawnEndingCreditsSmallBurst(0x2A, -0x57);
    }
}
// clang-format on

void updateEndingJamExitLeftSetPhase1D(EndingCreditsCharacterActor *arg0) {
    s32 sp24;
    s32 sp20;

    sp20 = stepMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    if (sp20 == 1) {
        u16 *p = &arg0->stateTimer;
        (*p)++;
        if (*p == 5) {
            *p = 0;
            setCallbackTaskCallback(arg0, (CallbackTaskCallback)waitEndingJamPhase1E);
            gEndingCreditsSequencePhase = 0x1D;
        }
    } else {
        arg0->position.x += 0xFFFB8000;
        setMainMenuSceneModelPosition(2, arg0->position.x, arg0->position.y, arg0->position.z);
    }
}

void updateEndingJamRepeatAnimThenVanish(EndingCreditsCharacterActor *arg0) {
    s32 sp1C;
    s32 sp18;

    sp18 = stepMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    if (sp18 == 1) {
        u16 *p = &arg0->stateTimer;
        (*p)++;
        if (*p == 0x14) {
            *p = 0;
            setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamExitLeftSetPhase1D);
            setMainMenuSceneModelAnimation(2, 0x35);
            spawnEndingCreditsCharacterVanishPoof(8, -0x40, 2, 0);
        }
    }
}

// clang-format off
void waitEndingJamPhase1C(EndingCreditsCharacterActor *arg0) {
    stepMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    if (gEndingCreditsSequencePhase == 0x1C) {
        arg0->stateTimer = 0;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamRepeatAnimThenVanish);
        setMainMenuSceneModelAnimation(2, 0x34);
    }
}
// clang-format on

void updateEndingJamWaitBeforePhase1C(EndingCreditsCharacterActor *arg0) {
    u16 *p;
    addMainMenuSceneModelDrawCallback(2);
    p = &arg0->stateTimer;
    (*p)++;
    if (*p == 0x1E) {
        *p = 0;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)waitEndingJamPhase1C);
        setMainMenuSceneModelAnimation(2, 0x33);
        arg0->position.z = 0xFFFF0000;
        setMainMenuSceneModelPosition(2, arg0->position.x, arg0->position.y, 0xFFFF0000);
    }
}

void updateEndingJamStepBackAfterHandshake(EndingCreditsCharacterActor *arg0) {
    if (stepMainMenuSceneModelAnimation(2) == 1) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamWaitBeforePhase1C);
    } else {
        arg0->position.z = arg0->position.z + 0xFFFC0000;
        setMainMenuSceneModelPosition(2, arg0->position.x, arg0->position.y, arg0->position.z);
    }
    addMainMenuSceneModelDrawCallback(2);
}

void waitEndingJamHandshakeExit(EndingCreditsCharacterActor *arg0) {
    addMainMenuSceneModelDrawCallback(2);
    if (gEndingCreditsHandshakeState == 5) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamStepBackAfterHandshake);
        setMainMenuSceneModelAnimation(2, 0x32);
        arg0->rotation.y = 0x400;
        setMainMenuSceneModelRotation(2, arg0->rotation.x, arg0->rotation.y, arg0->rotation.z);
    }
}

void updateEndingJamHandshakeLoopThird(EndingCreditsCharacterActor *arg0) {
    if (gEndingCreditsHandshakeState == 2) {
        stepMainMenuSceneModelAnimation(2);
        if (stepMainMenuSceneModelAnimation(2) == 1) {
            u16 *p;
            gEndingCreditsHandshakeState++;
            setMainMenuSceneModelAnimation(2, 0x2B);
            p = &arg0->stateTimer;
            (*p)++;
            if (*p == 0x4) {
                setCallbackTaskCallback(arg0, (CallbackTaskCallback)waitEndingJamHandshakeExit);
                *p = 0;
            }
        }
    }
    addMainMenuSceneModelDrawCallback(2);
}

void updateEndingJamHandshakeLoopSecond(EndingCreditsCharacterActor *arg0) {
    if (gEndingCreditsHandshakeState == 2) {
        stepMainMenuSceneModelAnimation(2);
        if (stepMainMenuSceneModelAnimation(2) == 1) {
            u16 *p;
            gEndingCreditsHandshakeState++;
            setMainMenuSceneModelAnimation(2, 0x2B);
            p = &arg0->stateTimer;
            (*p)++;
            if (*p == 0x5) {
                setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamHandshakeLoopThird);
                *p = 0;
            }
        }
    }
    addMainMenuSceneModelDrawCallback(2);
}

// clang-format off
void updateEndingJamHandshakeLoopFirst(EndingCreditsCharacterActor *arg0) {
    if (gEndingCreditsHandshakeState == 2) {
        if (arg0->rotation.y == 0xC01) {
            arg0->rotation.y = 0xC00;
            setMainMenuSceneModelRotation(2, arg0->rotation.x, arg0->rotation.y, arg0->rotation.z);
        }
        if (stepMainMenuSceneModelAnimation(2) == 1) {
            u16 *p;
            gEndingCreditsHandshakeState++;
            setMainMenuSceneModelAnimation(2, 0x2B);
            p = &arg0->stateTimer;
            (*p)++;
            if (*p == 0x3) {
                setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamHandshakeLoopSecond);
                *p = 0;
            }
        }
    }
    addMainMenuSceneModelDrawCallback(2);
}
// clang-format on

void startEndingJamHandshakeLoop(EndingCreditsCharacterActor *arg0) {
    if (gEndingCreditsHandshakeState == 2) {
        if (stepMainMenuSceneModelAnimation(2) == 1) {
            gEndingCreditsHandshakeState++;
            setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamHandshakeLoopFirst);
            setMainMenuSceneModelAnimation(2, 0x2B);
            arg0->rotation.y = 0xC01;
            arg0->stateTimer = 0;
        }
    }
    addMainMenuSceneModelDrawCallback(2);
}

void updateEndingJamSlideRightUntilPhase18(EndingCreditsCharacterActor *arg0) {
    stepMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    arg0->position.x = arg0->position.x + 0x30000;
    if (gEndingCreditsSequencePhase == 0x18) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)startEndingJamHandshakeLoop);
        setMainMenuSceneModelAnimation(2, 0x31);
        arg0->rotation.y = 0x400;
        setMainMenuSceneModelRotation(2, arg0->rotation.x, arg0->rotation.y, arg0->rotation.z);
    }
    setMainMenuSceneModelPosition(2, arg0->position.x, arg0->position.y, arg0->position.z);
}

// clang-format off
void waitEndingJamPhase17(EndingCreditsCharacterActor *arg0) {
    u16 val;
    loopMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    val = arg0->stateTimer;
    if (val < 0x2D) {
        arg0->stateTimer = val + 1;
        if (arg0->stateTimer == 0x2D) {
            gEndingCreditsSequencePhase = 0x16;
        }
    } else if (gEndingCreditsSequencePhase == 0x17) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamSlideRightUntilPhase18);
        setMainMenuSceneModelAnimation(2, 0x30);
        arg0->rotation.y = 0x400;
        setMainMenuSceneModelRotation(2, arg0->rotation.x, arg0->rotation.y, arg0->rotation.z);
    }
}
// clang-format on

void updateEndingJamSlideLeftToIdle(EndingCreditsCharacterActor *arg0) {
    loopMainMenuSceneModelAnimation(2);
    arg0->position.x = arg0->position.x + 0xFFFD0000;
    if (arg0->position.x < 0x4E0001) {
        arg0->position.x = 0x4E0000;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)waitEndingJamPhase17);
        setMainMenuSceneModelAnimation(2, 0x26);
    }
    setMainMenuSceneModelPosition(2, arg0->position.x, arg0->position.y, arg0->position.z);
    addMainMenuSceneModelDrawCallback(2);
}

// clang-format off
void startEndingJamIdleAfterAnim(EndingCreditsCharacterActor *arg0) {
    if (stepMainMenuSceneModelAnimation(2) == 1) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamSlideLeftToIdle);
        setMainMenuSceneModelAnimation(2, 0);
    }
    addMainMenuSceneModelDrawCallback(2);
}
// clang-format on

void updateEndingJamWaitBeforeIdleAnimB(EndingCreditsCharacterActor *arg0) {
    if (stepMainMenuSceneModelAnimation(2) == 1) {
        u16 *p = &arg0->stateTimer;
        (*p)++;
        if (*p == 0xF) {
            *p = 0;
            setCallbackTaskCallback(arg0, (CallbackTaskCallback)startEndingJamIdleAfterAnim);
            setMainMenuSceneModelAnimation(2, 0x23);
        }
    }
    addMainMenuSceneModelDrawCallback(2);
}

void updateEndingJamWaitBeforeIdleAnimA(EndingCreditsCharacterActor *arg0) {
    if (stepMainMenuSceneModelAnimation(2) == 1) {
        u16 *p = &arg0->stateTimer;
        (*p)++;
        if (*p == 0xF) {
            *p = 0;
            setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamWaitBeforeIdleAnimB);
            setMainMenuSceneModelAnimation(2, 0x22);
        }
    }
    addMainMenuSceneModelDrawCallback(2);
}

void updateEndingJamHopRightToPose(EndingCreditsCharacterActor *arg0) {
    s32 unused;
    s32 sp20;
    s32 var_v0;

    sp20 = stepMainMenuSceneModelAnimation(2);
    if (arg0->stateTimer < 5) {
        var_v0 = 1;
    } else {
        var_v0 = -1;
    }
    arg0->position.x += 0x50000;
    arg0->position.y += var_v0 * 0x60000;
    arg0->stateTimer = arg0->stateTimer + 1;
    setMainMenuSceneModelPosition(2, arg0->position.x, arg0->position.y, arg0->position.z);
    addMainMenuSceneModelDrawCallback(2);
    if (sp20 == 1) {
        arg0->stateTimer = 0;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamWaitBeforeIdleAnimA);
        setMainMenuSceneModelAnimation(2, 0x21);
    }
}

void waitEndingJamPhase15(EndingCreditsCharacterActor *arg0) {
    loopMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
    if (gEndingCreditsSequencePhase == 0x15) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamHopRightToPose);
        arg0->rotation.y = 0xC00;
        setMainMenuSceneModelRotation(2, arg0->rotation.x, arg0->rotation.y, arg0->rotation.z);
        setMainMenuSceneModelAnimation(2, 0x20);
    }
}

void updateEndingJamSlideLeftToPhase15Wait(EndingCreditsCharacterActor *arg0) {
    arg0->position.x = arg0->position.x + 0xFFFB8000;
    if (arg0->position.x < 0x500001) {
        arg0->position.x = 0x500000;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)waitEndingJamPhase15);
    }
    setMainMenuSceneModelPosition(2, arg0->position.x, arg0->position.y, arg0->position.z);
    loopMainMenuSceneModelAnimation(2);
    addMainMenuSceneModelDrawCallback(2);
}

void waitEndingJamPhase13(EndingCreditsCharacterActor *arg0) {
    if (gEndingCreditsSequencePhase == 0x13) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingJamSlideLeftToPhase15Wait);
        spawnEndingCreditsTumblingSnowboard(arg0->position.x + 0x48000, 0x480000, 0xFFF30000, 2, 2, 1);
    }
}

void initEndingCreditsJam(EndingCreditsCharacterActor *arg0) {
    arg0->position.x = 0x3248000;
    arg0->position.y = 0;
    arg0->position.z = 0;
    arg0->rotation.x = 0;
    arg0->rotation.y = 0x400;
    arg0->rotation.z = 0;
    initMainMenuSceneModel(2, 2);
    setMainMenuSceneModelAnimation(2, 0x25);
    setMainMenuSceneModelPosition(2, arg0->position.x, arg0->position.y, arg0->position.z);
    setMainMenuSceneModelRotation(2, arg0->rotation.x, arg0->rotation.y, arg0->rotation.z);
    setCallbackTaskCallback(arg0, (CallbackTaskCallback)waitEndingJamPhase13);
}
