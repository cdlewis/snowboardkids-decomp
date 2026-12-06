/* PAL copy: shared C for verified functions; assembly for remaining functions. */
#include "game/menu/menu_scratch.h"
#include "common.h"
#include "game/engine/render_callback.h"
#include "game/engine/callback_task_scheduler.h"
#include "game/ending/ending_credits_effects.h"
#include "game/ending/ending_credits_flow.h"
#include "game/ending/ending_credits_linda.h"
#include "game/math/fixed_point_math.h"
#include "game/menu/main_menu/main_menu_scene_model.h"
#include "game/menu/main_menu/main_menu_scene_model_renderer.h"
#include "game/menu/renderer/menu_render_utils.h"
#include "game/race/player/race_player_model_renderer.h"
#include "game/math/fixed_matrix_multiply.h"

void updateEndingLindaFinalPose(EndingCreditsLindaActor *arg0) {
    stepMainMenuSceneModelAnimation(3);
    addMainMenuSceneModelDrawCallback(3);
}

void updateEndingLindaStartFinalPose(EndingCreditsLindaActor *arg0) {
    stepMainMenuSceneModelAnimation(3);
    addMainMenuSceneModelDrawCallback(3);
    if (gEndingCreditsSequencePhase == 0x41) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaFinalPose);
        setMainMenuSceneModelAnimation(3, 0x5B);
        arg0->character.rotation.y = 0xC00;
        setMainMenuSceneModelRotation(
            3,
            arg0->character.rotation.x,
            arg0->character.rotation.y,
            arg0->character.rotation.z
        );
    }
}

void updateEndingLindaPhase40Prep(EndingCreditsLindaActor *arg0) {
    u16 *timerPtr;
    s32 sp18;
    int unused;
    u16 temp_t8;

    sp18 = stepMainMenuSceneModelAnimation(3);
    addMainMenuSceneModelDrawCallback(3);
    if (sp18 == 1) {
        timerPtr = &arg0->character.stateTimer;
        arg0->character.stateTimer = temp_t8 = (*timerPtr & 0xFFFF) + 1;
        if ((temp_t8 & 0xFFFF) == 0x14) {
            timerPtr = &arg0->character.stateTimer;
            *timerPtr = 0;
            setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaStartFinalPose);
            setMainMenuSceneModelAnimation(3, 0x5A);
            gEndingCreditsSequencePhase = 0x40;
        }
    }
}

void updateEndingLindaWaitBeforePhase40Prep(EndingCreditsLindaActor *arg0) {
    u16 *timerPtr;
    s32 sp18;
    int unused;
    u16 temp_t8;

    sp18 = stepMainMenuSceneModelAnimation(3);
    addMainMenuSceneModelDrawCallback(3);
    if (sp18 == 1) {
        timerPtr = &arg0->character.stateTimer;
        arg0->character.stateTimer = temp_t8 = (*timerPtr & 0xFFFF) + 1;
        if ((temp_t8 & 0xFFFF) == 0x1B) {
            timerPtr = &arg0->character.stateTimer;
            *timerPtr = 0;
            setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaPhase40Prep);
            setMainMenuSceneModelAnimation(3, 0x59);
            spawnEndingCreditsPhaseAdvanceSparkle(0x30, -0x5B);
        }
    }
}

void updateEndingLindaWaitPhase3FAnim(EndingCreditsLindaActor *arg0) {
    u16 temp_t7;

    if (stepMainMenuSceneModelAnimation(3) == 1) {
        temp_t7 = (arg0->character.stateTimer & 0xFFFF) + 1;
        arg0->character.stateTimer = temp_t7;
        if ((temp_t7 & 0xFFFF) == 0x14) {
            arg0->character.stateTimer = 0;
            setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaWaitBeforePhase40Prep);
            setMainMenuSceneModelAnimation(3, 0x58);
        }
    } else {
        arg0->character.position.z += 0x80000;
    }
    setMainMenuSceneModelPosition(
        3,
        arg0->character.position.x,
        arg0->character.position.y,
        arg0->character.position.z
    );
    addMainMenuSceneModelDrawCallback(3);
}

void updateEndingLindaSpinUntilPhase3F(EndingCreditsLindaActor *arg0) {
    if (stepMainMenuSceneModelAnimation(3) == 0) {
        arg0->character.position.x = arg0->character.position.x + 0x18000;
        setMainMenuSceneModelPosition(
            3,
            arg0->character.position.x,
            arg0->character.position.y,
            arg0->character.position.z
        );
    }
    if (gEndingCreditsSequencePhase == 0x3F) {
        arg0->character.stateTimer = 0;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaWaitPhase3FAnim);
        setMainMenuSceneModelAnimation(3, 0x57);
    }
    addMainMenuSceneModelDrawCallback(3);
}

void updateEndingLindaTumbleToPhase3C(EndingCreditsLindaActor *arg0) {
    s32 unused;
    s32 sp20;
    s32 var_v0;

    sp20 = stepMainMenuSceneModelAnimation(3);
    if (arg0->character.stateTimer < 5) {
        var_v0 = 1;
    } else {
        var_v0 = -1;
    }
    arg0->character.position.x += 0x76000;
    arg0->character.position.y += var_v0 << 19;
    arg0->character.position.z += 0xFFFA0000;
    arg0->character.stateTimer = arg0->character.stateTimer + 1;
    setMainMenuSceneModelPosition(
        3,
        arg0->character.position.x,
        arg0->character.position.y,
        arg0->character.position.z
    );
    addMainMenuSceneModelDrawCallback(3);
    if (sp20 == 1) {
        arg0->character.stateTimer = 0;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaSpinUntilPhase3F);
        setMainMenuSceneModelAnimation(3, 0x5D);
    }
}

void updateEndingLindaExitUntilPhase3C(EndingCreditsLindaActor *arg0) {
    loopMainMenuSceneModelAnimation(3);
    arg0->character.position.x += 0xFFF58000;
    if (gEndingCreditsSequencePhase == 0x3C) {
        arg0->character.stateTimer = 0;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaTumbleToPhase3C);
        setMainMenuSceneModelAnimation(3, 0x5C);
        arg0->character.rotation.y = 0xC00;
        setMainMenuSceneModelRotation(
            3,
            arg0->character.rotation.x,
            arg0->character.rotation.y,
            arg0->character.rotation.z
        );
    }
    setMainMenuSceneModelPosition(
        3,
        arg0->character.position.x,
        arg0->character.position.y,
        arg0->character.position.z
    );
    addMainMenuSceneModelTexturedDrawCallbackWithUnusedArg(3, arg0->textureId, arg0->paletteId, 0xB);
}

// clang-format off
void waitEndingLindaPhase3A(EndingCreditsLindaActor *arg0) {
    loopMainMenuSceneModelAnimation(3);
    addMainMenuSceneModelTexturedDrawCallbackWithUnusedArg(3, arg0->textureId, arg0->paletteId, 0xB);
    if (gEndingCreditsSequencePhase == 0x3A) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaExitUntilPhase3C);
    }
}
// clang-format on

void updateEndingLindaSlideToCenter(EndingCreditsLindaActor *arg0) {
    s32 var_a1;

    loopMainMenuSceneModelAnimation(3);
    var_a1 = (arg0->character.position.x & 0xFFFFFFFFFFFFFFFFu) + 0x24000;
    arg0->character.position.x = var_a1;
    if (var_a1 >= 0xE00000) {
        arg0->character.position.x = 0xE00000;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)waitEndingLindaPhase3A);
        var_a1 = arg0->character.position.x;
    }
    setMainMenuSceneModelPosition(3, var_a1, arg0->character.position.y, arg0->character.position.z);
    addMainMenuSceneModelTexturedDrawCallbackWithUnusedArg(3, arg0->textureId, arg0->paletteId, 0xB);
}

// clang-format off
void waitEndingLindaPhase38(EndingCreditsLindaActor *arg0) {
    loopMainMenuSceneModelAnimation(3);
    addMainMenuSceneModelTexturedDrawCallbackWithUnusedArg(3, arg0->textureId, arg0->paletteId, 0xB);
    if (gEndingCreditsSequencePhase == 0x38) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaSlideToCenter);
    }
}
// clang-format on

// clang-format off
void updateEndingLindaSlideLeftSetPhase36(EndingCreditsLindaActor *arg0) {
    s32 var_a1;
    EndingCreditsLindaActor *new_var;

    loopMainMenuSceneModelAnimation(3);
    new_var = arg0;
    var_a1 = (new_var->character.position.x += 0xFFFB8000);
    if (var_a1 < 0xA00001) {
        new_var->character.position.x = 0xA00000;
        setCallbackTaskCallback(new_var, (CallbackTaskCallback)waitEndingLindaPhase38);
        var_a1 = arg0->character.position.x;
    } else if ((var_a1 < 0x1300001) && (gEndingCreditsSequencePhase == 0x35)) {
        gEndingCreditsSequencePhase = 0x36;
        var_a1 = arg0->character.position.x;
    }
    setMainMenuSceneModelPosition(3, var_a1, arg0->character.position.y, arg0->character.position.z);
    addMainMenuSceneModelTexturedDrawCallbackWithUnusedArg(3, arg0->textureId, arg0->paletteId, 0xB);
}
// clang-format on

void waitEndingLindaPhase35(EndingCreditsLindaActor *arg0) {
    if (gEndingCreditsSequencePhase == 0x35) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaSlideLeftSetPhase36);
        arg0->character.position.x = 0x01900000;
        arg0->character.position.z = 0xFFF80000;
    }
}

// clang-format off
void updateEndingLindaSlideLeftFromFarRight(EndingCreditsLindaActor *arg0) {
    loopMainMenuSceneModelAnimation(3);
    arg0->character.position.x += -0x48000;
    if (arg0->character.position.x >= -0x400000) {
        arg0->character.position.z += -0x48000;
    } else if (arg0->character.position.z < 0) {
        arg0->character.position.z += 0x70000;
    }

    if (arg0->character.position.x <= -0x1900000) {
        arg0->character.position.x = -0x1900000;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)waitEndingLindaPhase35);
    }

    if (arg0->character.position.x <= -0xF00000 && gEndingCreditsSequencePhase == 0x31) {
        gEndingCreditsSequencePhase = 0x32;
    }

    setMainMenuSceneModelPosition(
        3,
        arg0->character.position.x,
        arg0->character.position.y,
        arg0->character.position.z
    );
    addMainMenuSceneModelTexturedDrawCallbackWithUnusedArg(3, arg0->textureId, arg0->paletteId, 0xB);
}
// clang-format on

// clang-format off
void waitEndingLindaPhase31(EndingCreditsLindaActor *arg0) {
    stepMainMenuSceneModelAnimation(3);
    addMainMenuSceneModelTexturedDrawCallbackWithUnusedArg(3, arg0->textureId, arg0->paletteId, 0xB);
    if (gEndingCreditsSequencePhase == 0x31) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaSlideLeftFromFarRight);
        setMainMenuSceneModelAnimation(3, 0x4B);
    }
}
// clang-format on

// clang-format off
void updateEndingLindaSlideLeftSetPhase2E(EndingCreditsLindaActor *arg0) {
    s32 sp;
    s32 temp;

    sp = stepMainMenuSceneModelAnimation(3);
    if (sp == 0) {
        arg0->character.position.x += 0xFFFF6000;
    } else {
        temp = (arg0->character.stateTimer += 1);
        if ((temp % 28) == 0) {
            if ((temp / 28) == 3) {
                setCallbackTaskCallback(arg0, (CallbackTaskCallback)waitEndingLindaPhase31);
                gEndingCreditsSequencePhase = 0x2E;
            } else {
                setMainMenuSceneModelAnimation(3, 0x4A);
            }
        }
    }
    setMainMenuSceneModelPosition(
        3,
        arg0->character.position.x,
        arg0->character.position.y,
        arg0->character.position.z
    );
    addMainMenuSceneModelTexturedDrawCallbackWithUnusedArg(3, arg0->textureId, arg0->paletteId, 0xB);
}
// clang-format on

void updateEndingLindaWaitBeforePhase2E(EndingCreditsLindaActor *arg0) {
    arg0->character.stateTimer++;
    if (arg0->character.stateTimer == 0xF) {
        arg0->character.stateTimer = 0;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaSlideLeftSetPhase2E);
        setMainMenuSceneModelAnimation(3, 0x4A);
    }
    addMainMenuSceneModelDrawCallback(3);
}

void updateEndingLindaRunLeftSetPhase2D(EndingCreditsLindaActor *arg0) {
    s32 sp;

    sp = stepMainMenuSceneModelAnimation(3);
    arg0->character.position.x += 0xFFFD8000;
    if ((sp == 1) && (arg0->character.position.x < 0x800001)) {
        arg0->character.stateTimer = 0;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaWaitBeforePhase2E);
        gEndingCreditsSequencePhase = 0x2D;
    } else if ((sp == 1) && (arg0->character.position.x >= 0x800001)) {
        setMainMenuSceneModelAnimation(3, 0x4B);
    }
    setMainMenuSceneModelPosition(
        3,
        arg0->character.position.x,
        arg0->character.position.y,
        arg0->character.position.z
    );
    addMainMenuSceneModelTexturedDrawCallbackWithUnusedArg(3, arg0->textureId, arg0->paletteId, 0xB);
}

void waitEndingLindaPhase2C(EndingCreditsLindaActor *arg0) {
    if (gEndingCreditsSequencePhase == 0x2C) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaRunLeftSetPhase2D);
        setMainMenuSceneModelAnimation(3, 0x4B);
        arg0->character.stateTimer = 0;
    }
}

void updateEndingLindaSlideRightSetPhase28(EndingCreditsLindaActor *arg0) {
    s32 var_a1;

    loopMainMenuSceneModelAnimation(3);
    var_a1 = arg0->character.position.x += 0x28000;
    if (var_a1 >= 0x1900000) {
        arg0->character.position.x = 0x1900000;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)waitEndingLindaPhase2C);
        gEndingCreditsSequencePhase = 0x28;
        var_a1 = arg0->character.position.x;
    }
    setMainMenuSceneModelPosition(3, var_a1, arg0->character.position.y, arg0->character.position.z);
    addMainMenuSceneModelTexturedDrawCallbackWithUnusedArg(3, arg0->textureId, arg0->paletteId, 0xB);
}

void updateEndingLindaWaitBeforeSlideRight(EndingCreditsLindaActor *arg0) {
    loopMainMenuSceneModelAnimation(3);
    addMainMenuSceneModelTexturedDrawCallbackWithUnusedArg(3, arg0->textureId, arg0->paletteId, 0xB);
    arg0->character.stateTimer++;
    if (arg0->character.stateTimer == 0x41) {
        arg0->character.stateTimer = 0;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaSlideRightSetPhase28);
    }
}

void updateEndingLindaSlideLeftToPose(EndingCreditsLindaActor *arg0) {
    s32 var_a1;

    loopMainMenuSceneModelAnimation(3);
    var_a1 = arg0->character.position.x += 0xFFFD8000;
    if (var_a1 < 0x800001) {
        arg0->character.position.x = 0x800000;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaWaitBeforeSlideRight);
        var_a1 = arg0->character.position.x;
    }
    setMainMenuSceneModelPosition(3, var_a1, arg0->character.position.y, arg0->character.position.z);
    addMainMenuSceneModelTexturedDrawCallbackWithUnusedArg(3, arg0->textureId, arg0->paletteId, 0xB);
}

void updateEndingLindaSlideRightAfterPause(EndingCreditsLindaActor *arg0) {
    s32 temp_a1;
    u16 temp_t9;

    loopMainMenuSceneModelAnimation(3);
    temp_a1 = arg0->character.position.x += 0x20000;
    setMainMenuSceneModelPosition(3, temp_a1, arg0->character.position.y, arg0->character.position.z);
    temp_t9 = (arg0->character.stateTimer & 0xFFFF) + 1;
    arg0->character.stateTimer = temp_t9;
    if ((temp_t9 & 0xFFFF) == 0x28) {
        arg0->character.stateTimer = 0;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaSlideLeftToPose);
    }
    addMainMenuSceneModelTexturedDrawCallbackWithUnusedArg(3, arg0->textureId, arg0->paletteId, 0xB);
}

void updateEndingLindaSlideLeftAfterPause(EndingCreditsLindaActor *arg0) {
    s32 temp_a1;
    u16 temp_t9;

    loopMainMenuSceneModelAnimation(3);
    temp_a1 = arg0->character.position.x += 0xFFFD8000;
    setMainMenuSceneModelPosition(3, temp_a1, arg0->character.position.y, arg0->character.position.z);
    temp_t9 = (arg0->character.stateTimer & 0xFFFF) + 1;
    arg0->character.stateTimer = temp_t9;
    if ((temp_t9 & 0xFFFF) == 0x2D) {
        arg0->character.stateTimer = 0;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaSlideRightAfterPause);
    }
    addMainMenuSceneModelTexturedDrawCallbackWithUnusedArg(3, arg0->textureId, arg0->paletteId, 0xB);
}

void updateEndingLindaSlideRightToPhase23Wait(EndingCreditsLindaActor *arg0) {
    s32 temp_a1;
    u16 temp_t9;

    loopMainMenuSceneModelAnimation(3);
    temp_a1 = arg0->character.position.x += 0x28000;
    setMainMenuSceneModelPosition(3, temp_a1, arg0->character.position.y, arg0->character.position.z);
    temp_t9 = (arg0->character.stateTimer & 0xFFFF) + 1;
    arg0->character.stateTimer = temp_t9;
    if ((temp_t9 & 0xFFFF) == 0x1E) {
        arg0->character.stateTimer = 0;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaSlideLeftAfterPause);
    }
    addMainMenuSceneModelTexturedDrawCallbackWithUnusedArg(3, arg0->textureId, arg0->paletteId, 0xB);
}

void waitEndingLindaPhase23(EndingCreditsLindaActor *arg0) {
    loopMainMenuSceneModelAnimation(3);
    addMainMenuSceneModelTexturedDrawCallbackWithUnusedArg(3, arg0->textureId, arg0->paletteId, 0xB);
    if (gEndingCreditsSequencePhase == 0x23) {
        arg0->character.stateTimer++;
        if (arg0->character.stateTimer == 0x2D) {
            arg0->character.stateTimer = 0;
            setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaSlideRightToPhase23Wait);
        }
    }
}

// clang-format off
void updateEndingLindaSlideRightSetPhase21(EndingCreditsLindaActor *arg0) {
    s32 var_a1;

    loopMainMenuSceneModelAnimation(3);
    var_a1 = arg0->character.position.x += 0x28000;
    if (var_a1 >= 0x800000) {
        arg0->character.stateTimer = 0;
        arg0->character.position.x = 0x800000;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)waitEndingLindaPhase23);
        var_a1 = arg0->character.position.x;
    }
    if ((var_a1 >= 0x200000) && (gEndingCreditsSequencePhase == 0x20)) {
        gEndingCreditsSequencePhase = 0x21;
        var_a1 = arg0->character.position.x;
    }
    setMainMenuSceneModelPosition(3, var_a1, arg0->character.position.y, arg0->character.position.z);
    addMainMenuSceneModelTexturedDrawCallbackWithUnusedArg(3, arg0->textureId, arg0->paletteId, 0xB);
}
// clang-format on

void updateEndingLindaSlideLeftToFarLeft(EndingCreditsLindaActor *arg0) {
    s32 var_a1;

    loopMainMenuSceneModelAnimation(3);
    var_a1 = arg0->character.position.x += 0xFFFA0000;
    if (var_a1 < -0x9FFFFF) {
        arg0->character.position.x = 0xFF600000;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaSlideRightSetPhase21);
        var_a1 = arg0->character.position.x;
    }
    setMainMenuSceneModelPosition(3, var_a1, arg0->character.position.y, arg0->character.position.z);
    addMainMenuSceneModelTexturedDrawCallbackWithUnusedArg(3, arg0->textureId, arg0->paletteId, 0xB);
}

// clang-format off
void updateEndingLindaRepeatAnimUntilPhase20(EndingCreditsLindaActor *arg0) {
    u16 temp_t8;
    s32 sp20;

    sp20 = stepMainMenuSceneModelAnimation(3);
    addMainMenuSceneModelTexturedDrawCallbackWithUnusedArg(3, arg0->textureId, arg0->paletteId, 0xB);
    if (sp20 == 0) {
        if (gEndingCreditsSequencePhase == 0x1D) {
            temp_t8 = (arg0->character.stateTimer & 0xFFFF) + 1;
            arg0->character.stateTimer = temp_t8;
            if ((temp_t8 & 0xFFFF) == 3) {
                gEndingCreditsSequencePhase = 0x1E;
                arg0->character.stateTimer = 0;
            }
        }
    }
    if (sp20 == 1) {
        setMainMenuSceneModelAnimation(3, 0x4A);
    }
    if (gEndingCreditsSequencePhase == 0x20) {
        arg0->character.stateTimer = 0;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaSlideLeftToFarLeft);
        setMainMenuSceneModelAnimation(3, 0x4B);
    }
}
// clang-format on

// clang-format off
void waitEndingLindaPhase1D(EndingCreditsLindaActor *arg0) {
    addMainMenuSceneModelTexturedDrawCallbackWithUnusedArg(3, arg0->textureId, arg0->paletteId, 0xB);
    if (gEndingCreditsSequencePhase == 0x1D) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaRepeatAnimUntilPhase20);
        setMainMenuSceneModelAnimation(3, 0x4A);
    }
}
// clang-format on

void updateEndingLindaSlideLeftSetPhase1C(EndingCreditsLindaActor *arg0) {
    s32 var_a1;

    loopMainMenuSceneModelAnimation(3);
    var_a1 = arg0->character.position.x += 0xFFFE8000;
    if (var_a1 < 0xC80001) {
        arg0->character.position.x = 0xC80000;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)waitEndingLindaPhase1D);
        gEndingCreditsSequencePhase = 0x1C;
        var_a1 = arg0->character.position.x;
    }
    setMainMenuSceneModelPosition(3, var_a1, arg0->character.position.y, arg0->character.position.z);
    addMainMenuSceneModelTexturedDrawCallbackWithUnusedArg(3, arg0->textureId, arg0->paletteId, 0xB);
}

void updateEndingLindaAfterIntroAnim2(EndingCreditsLindaActor *arg0) {
    s32 pad;
    s32 sp20;

    sp20 = stepMainMenuSceneModelAnimation(3);
    addMainMenuSceneModelTexturedDrawCallback(3, arg0->textureId, arg0->paletteId);
    if (sp20 == 1) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaSlideLeftSetPhase1C);
        setMainMenuSceneModelAnimation(3, 0x49);
        arg0->character.position.x += 0xFFEC0000;
    }
}

// clang-format off
void updateEndingLindaAfterIntroAnim1(EndingCreditsLindaActor *arg0) {
    s32 pad;
    s32 sp18;

    sp18 = stepMainMenuSceneModelAnimation(3);
    addMainMenuSceneModelTexturedDrawCallback(3, arg0->textureId, arg0->paletteId);
    if (sp18 == 1) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaAfterIntroAnim2);
        setMainMenuSceneModelAnimation(3, 0x42);
    }
}
// clang-format on

void updateEndingLindaWaitBeforePhase1B(EndingCreditsLindaActor *arg0) {
    addMainMenuSceneModelDrawCallback(3);
    arg0->character.stateTimer++;
    if (arg0->character.stateTimer == 0x1E) {
        arg0->character.stateTimer = 0;
        gEndingCreditsSequencePhase = 0x1B;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaAfterIntroAnim1);
        setMainMenuSceneModelAnimation(3, 0x41);
    }
}

void updateEndingLindaHopRightToIdle(EndingCreditsLindaActor *arg0) {
    if (stepMainMenuSceneModelAnimation(3) == 1) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaWaitBeforePhase1B);
    } else {
        arg0->character.position.x = arg0->character.position.x + 0x40000;
        setMainMenuSceneModelPosition(
            3,
            arg0->character.position.x,
            arg0->character.position.y,
            arg0->character.position.z
        );
    }
    addMainMenuSceneModelDrawCallback(3);
}

void updateEndingLindaHopRightToPose(EndingCreditsLindaActor *arg0) {
    s32 temp_v0;
    u16 temp_t7;

    temp_v0 = stepMainMenuSceneModelAnimation(3);
    temp_t7 = (arg0->character.stateTimer & 0xFFFF) + 1;
    arg0->character.stateTimer = temp_t7;
    arg0->character.position.x += 0x70000;
    if ((temp_t7 & 0xFFFF) < 5) {
        arg0->character.position.y += 0x50000;
    } else {
        arg0->character.position.y += 0xFFFB0000;
    }
    if (temp_v0 == 1) {
        arg0->character.stateTimer = 0;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaHopRightToIdle);
        setMainMenuSceneModelAnimation(3, 0x40);
    }
    setMainMenuSceneModelPosition(
        3,
        arg0->character.position.x,
        arg0->character.position.y,
        arg0->character.position.z
    );
    addMainMenuSceneModelDrawCallback(3);
}

void updateEndingLindaSlideRightSetPhase1A(EndingCreditsLindaActor *arg0) {
    s32 pad;
    s32 sp20;

    arg0->character.position.x += 0x100000;
    setMainMenuSceneModelPosition(
        3,
        arg0->character.position.x,
        arg0->character.position.y,
        arg0->character.position.z
    );
    sp20 = stepMainMenuSceneModelAnimation(3);
    addMainMenuSceneModelDrawCallback(3);
    arg0->character.position.y += 0x50000;
    if (sp20 == 1) {
        arg0->character.stateTimer = 0;
        gEndingCreditsSequencePhase = 0x1A;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaHopRightToPose);
        setMainMenuSceneModelAnimation(3, 0x3F);
    }
}

// clang-format off
void updateEndingLindaHandshakeAnimComplete(EndingCreditsLindaActor *arg0) {
    s32 pad;
    s32 sp20;
    s32 i;
    s32 count;

    if (arg0->animationTimer >= 3) {
        count = 2;
    } else {
        count = 1;
    }
    for (i = 0; i < count; i++) {
        sp20 = stepMainMenuSceneModelAnimation(3);
    }

    addMainMenuSceneModelDrawCallback(3);
    if (sp20 == 1) {
        gEndingCreditsHandshakeState++;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)startEndingLindaHandshakeLoop);
    }
}
// clang-format on

// clang-format off
void updateEndingLindaHandshakeLoop(EndingCreditsLindaActor *arg0) {
    s32 var_s1;
    s32 var_s4;
    u16 temp_t8;

    if (arg0->animationTimer >= 3) {
        var_s4 = 2;
    } else {
        var_s4 = 1;
    }
    var_s1 = 0;
    if (var_s4 > 0) {
        do {
            stepMainMenuSceneModelAnimation(3);
            addMainMenuSceneModelDrawCallback(3);
            temp_t8 = (arg0->character.stateTimer & 0xFFFF) + 1;
            arg0->character.stateTimer = temp_t8;
            if ((temp_t8 & 0xFFFF) < 5) {
                if ((gEndingCreditsHandshakeState == 1) || (gEndingCreditsHandshakeState == 5)) {
                    arg0->character.position.x = (s32)(arg0->character.position.x + 0x100000);
                } else {
                    arg0->character.position.x = (s32)(arg0->character.position.x + 0xFFF00000);
                }
                if ((s32)arg0->character.stateTimer < 3) {
                    arg0->character.position.y = (s32)(arg0->character.position.y + 0x90000);
                } else {
                    arg0->character.position.y = (s32)(arg0->character.position.y + 0xFFF70000);
                }
                setMainMenuSceneModelPosition(
                    3,
                    arg0->character.position.x,
                    arg0->character.position.y,
                    arg0->character.position.z
                );
                var_s1 += 1;
                if ((arg0->animationTimer == 0xD) && (gEndingCreditsHandshakeState == 1) &&
                    (arg0->character.stateTimer == 3)) {
                    gEndingCreditsHandshakeState = 5;
                }
                continue;
            } else {
                arg0->character.stateTimer = 0U;
                arg0->character.position.y = 0;
                setMainMenuSceneModelPosition(3, arg0->character.position.x, 0, arg0->character.position.z);
                setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaHandshakeAnimComplete);
                if ((gEndingCreditsHandshakeState == 1) || (gEndingCreditsHandshakeState == 5)) {
                    setMainMenuSceneModelAnimation(3, 0x3A);
                } else {
                    setMainMenuSceneModelAnimation(3, 0x3C);
                    arg0->animationTimer = (u16)(arg0->animationTimer + 1);
                }
                if (arg0->animationTimer == 0xD) {
                    if (gEndingCreditsHandshakeState == 5) {
                        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaSlideRightSetPhase1A);
                        setMainMenuSceneModelAnimation(3, 0x3E);
                        arg0->animationTimer = 0U;
                    }
                }
                return;
            }
        } while (var_s1 != var_s4);
    }
}
// clang-format on

// clang-format off
void startEndingLindaHandshakeLoop(EndingCreditsLindaActor *arg0) {
    addMainMenuSceneModelDrawCallback(3);
    if ((gEndingCreditsHandshakeState == 1) || (gEndingCreditsHandshakeState == 3)) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaHandshakeLoop);
        if (gEndingCreditsHandshakeState == 1) {
            arg0->character.rotation.y = 0x400;
            if (arg0->character.stateTimer == 0xF) {
                setMainMenuSceneModelAnimation(3, 0x39);
                arg0->character.stateTimer = 2;
                arg0->character.position.y = 0x120000;
            } else {
                setMainMenuSceneModelAnimation(3, 0x3D);
            }
        } else {
            arg0->character.rotation.y = 0x400;
            setMainMenuSceneModelAnimation(3, 0x3B);
        }
        setMainMenuSceneModelRotation(
            3,
            arg0->character.rotation.x,
            arg0->character.rotation.y,
            arg0->character.rotation.z
        );
    }
}
// clang-format on

void waitEndingLindaPhase19(EndingCreditsLindaActor *arg0) {
    addMainMenuSceneModelDrawCallback(3);
    arg0->character.stateTimer++;
    if (arg0->character.stateTimer == 0xF) {
        gEndingCreditsSequencePhase = 0x19;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)startEndingLindaHandshakeLoop);
        setMainMenuSceneModelPosition(
            3,
            arg0->character.position.x,
            arg0->character.position.y,
            arg0->character.position.z
        );
    }
}

void updateEndingLindaWaitThenSetPhase18(EndingCreditsLindaActor *arg0) {
    void (*new_var)(EndingCreditsLindaActor *);
    s32 sp18;
    u16 temp_t8;

    sp18 = stepMainMenuSceneModelAnimation(3);
    addMainMenuSceneModelDrawCallback(3);
    if (sp18 == 1) {
        temp_t8 = (arg0->character.stateTimer & 0xFFFF) + 1;
        arg0->character.stateTimer = temp_t8;
        if ((temp_t8 & 0xFFFF) == 0xA) {
            arg0->character.stateTimer = 0;
            new_var = waitEndingLindaPhase19;
            gEndingCreditsSequencePhase = 0x18;
            setCallbackTaskCallback(arg0, (CallbackTaskCallback)new_var);
        }
    }
}

void updateEndingLindaSlideLeftUntilPhase17(EndingCreditsLindaActor *arg0) {
    s32 var_a1;

    loopMainMenuSceneModelAnimation(3);
    addMainMenuSceneModelDrawCallback(3);
    var_a1 = arg0->character.position.x += (s32)0xFFFD0000;
    arg0->character.position.z = arg0->character.position.z + (s32)0xFFFF0000;
    if (var_a1 < 0x2D0001) {
        arg0->character.position.x = 0x2D0000;
        arg0->character.position.z = (s32)0xFFFE0000;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaWaitThenSetPhase18);
        setMainMenuSceneModelAnimation(3, 0x38);
        gEndingCreditsSequencePhase = 0x17;
        arg0->character.rotation.y = 0x400;
        setMainMenuSceneModelRotation(
            3,
            arg0->character.rotation.x,
            arg0->character.rotation.y,
            arg0->character.rotation.z
        );
        var_a1 = arg0->character.position.x;
    }
    setMainMenuSceneModelPosition(3, var_a1, arg0->character.position.y, arg0->character.position.z);
}

void updateEndingLindaBlinkThenSlideLeft(EndingCreditsLindaActor *arg0) {
    u16 temp;
    s32 sp20;

    sp20 = stepMainMenuSceneModelAnimation(3);
    if (arg0->animationTimer == 0) {
        addMainMenuSceneModelDrawCallback(3);
    } else {
        addMainMenuSceneModelDrawCallbackForViewport0(3);
    }
    temp = (arg0->animationTimer & 0xFFFF) + 1;
    arg0->animationTimer = temp;
    if (sp20 == 1) {
        arg0->animationTimer = 0;
        temp = (arg0->character.stateTimer & 0xFFFF) + 1;
        arg0->character.stateTimer = temp;
        if ((temp & 0xFFFF) < 2) {
            setMainMenuSceneModelAnimation(3, 0x37);
        } else {
            arg0->character.stateTimer = 0;
            setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaSlideLeftUntilPhase17);
            setMainMenuSceneModelAnimation(3, 0xF);
            arg0->character.rotation.y = 0xC00;
            setMainMenuSceneModelRotation(
                3,
                arg0->character.rotation.x,
                arg0->character.rotation.y,
                arg0->character.rotation.z
            );
        }
    }
}

// clang-format off
void updateEndingLindaStartBlinkLoop(EndingCreditsLindaActor *arg0) {
    if (stepMainMenuSceneModelAnimation(3) == 1) {
        arg0->animationTimer = 0;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaBlinkThenSlideLeft);
        setMainMenuSceneModelAnimation(3, 0x37);
    }
    addMainMenuSceneModelDrawCallback(3);
}
// clang-format on

void updateEndingLindaSlideRightUntilPhase16(EndingCreditsLindaActor *arg0) {
    u16 temp_t9;

    if (stepMainMenuSceneModelAnimation(3) == 0) {
        arg0->character.position.x = arg0->character.position.x + 0x48000;
        setMainMenuSceneModelPosition(
            3,
            arg0->character.position.x,
            arg0->character.position.y,
            arg0->character.position.z
        );
        temp_t9 = (arg0->character.stateTimer & 0xFFFF) + 1;
        arg0->character.stateTimer = temp_t9;
        if ((temp_t9 & 0xFFFF) == 2) {
            spawnEndingCreditsCharacterVanishPoof(-0x14, -0x40, 3, 1);
        }
    }
    if (gEndingCreditsSequencePhase == 0x16) {
        arg0->character.stateTimer = 0;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaStartBlinkLoop);
        setMainMenuSceneModelAnimation(3, 0x36);
    }
    addMainMenuSceneModelDrawCallback(3);
}

void waitEndingLindaPhase15(EndingCreditsLindaActor *arg0) {
    u16 temp_t0;
    s32 sp20;

    sp20 = stepMainMenuSceneModelAnimation(3);
    addMainMenuSceneModelDrawCallback(3);
    if (gEndingCreditsSequencePhase == 0x15) {
        arg0->character.stateTimer = 0;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaSlideRightUntilPhase16);
        arg0->character.rotation.y = 0x400;
        setMainMenuSceneModelRotation(
            3,
            arg0->character.rotation.x,
            arg0->character.rotation.y,
            arg0->character.rotation.z
        );
        setMainMenuSceneModelAnimation(3, 0x28);
    } else if (sp20 == 1) {
        temp_t0 = (arg0->character.stateTimer & 0xFFFF) + 1;
        arg0->character.stateTimer = temp_t0;
        if ((temp_t0 & 0xFFFF) == 0x10) {
            arg0->character.stateTimer = 0;
            setMainMenuSceneModelAnimation(3, 0x27);
        }
    }
}

void updateEndingLindaSlideLeftSetPhase14(EndingCreditsLindaActor *arg0) {
    s32 temp_v0;
    u16 temp_t2;

    temp_v0 = stepMainMenuSceneModelAnimation(3);
    arg0->character.position.x += 0xFFFB8000;
    if (arg0->character.position.x < 0xE00001) {
        arg0->character.position.x = 0xE00000;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)waitEndingLindaPhase15);
        gEndingCreditsSequencePhase = 0x14;
    } else if (temp_v0 == 1) {
        temp_t2 = (arg0->character.stateTimer & 0xFFFF) + 1;
        arg0->character.stateTimer = temp_t2;
        if ((temp_t2 & 0xFFFF) == 0x10) {
            arg0->character.stateTimer = 0;
            setMainMenuSceneModelAnimation(3, 0x27);
        }
    }
    setMainMenuSceneModelPosition(
        3,
        arg0->character.position.x,
        arg0->character.position.y,
        arg0->character.position.z
    );
    addMainMenuSceneModelDrawCallback(3);
}

void waitEndingLindaPhase13(EndingCreditsLindaActor *arg0) {
    if (gEndingCreditsSequencePhase == 0x13) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingLindaSlideLeftSetPhase14);
        spawnEndingCreditsTumblingSnowboard(
            arg0->character.position.x + 0x48000,
            0x480000,
            0xFFF70000,
            arg0->textureId,
            arg0->paletteId,
            2
        );
    }
}

void initEndingCreditsLinda(EndingCreditsLindaActor *arg0) {
    arg0->character.position.x = 0x03B48000;
    arg0->character.position.y = 0;
    arg0->character.position.z = 0;
    arg0->character.rotation.x = 0;
    arg0->character.rotation.y = 0;
    arg0->character.rotation.z = 0;
    arg0->character.stateTimer = 0;
    arg0->animationTimer = 0;
    arg0->textureId = 0;
    arg0->paletteId = 3;
    initMainMenuSceneModel(3, 3);
    setMainMenuSceneModelAnimation(3, 0x27);
    setMainMenuSceneModelPosition(
        3,
        arg0->character.position.x,
        arg0->character.position.y,
        arg0->character.position.z
    );
    setMainMenuSceneModelRotation(
        3,
        arg0->character.rotation.x,
        arg0->character.rotation.y,
        arg0->character.rotation.z
    );
    setCallbackTaskCallback(arg0, (CallbackTaskCallback)waitEndingLindaPhase13);
}

void spawnEndingCreditsTumblingSnowboard(s32 arg0, s32 arg1, s32 arg2, u16 arg3, u16 arg4, u8 arg5) {
    EndingCreditsTumblingSnowboard *sp1C;
    EndingCreditsTumblingSnowboard *temp_v0;

    temp_v0 =
        createCallbackTaskWithUserId((void (*)(void *))updateEndingCreditsTumblingSnowboardSlideIn, 0, 0x64, arg5);
    sp1C = gMenuScratch0.endingSnowboard = temp_v0;
    temp_v0->transform.translation.x = arg0;
    temp_v0->transform.translation.y = arg1;
    temp_v0->transform.translation.z = arg2;
    makeFixedRotationYX(temp_v0->transform.rotation, 0x400, 0x400);
    sp1C->textureId = arg3;
    sp1C->paletteId = arg4;
}

void drawEndingCreditsTumblingSnowboard(EndingCreditsTumblingSnowboard *arg0) {
    Mtx *temp = allocFixedTransformMatrix(&arg0->transform);
    if (temp != 0) {
        drawSnowboardModel(temp, arg0->textureId, arg0->paletteId);
    }
}

void updateEndingCreditsTumblingSnowboardWaitForRemove(EndingCreditsTumblingSnowboard *arg0) {
    if (gEndingCreditsSequencePhase == 0x1B) {
        removeCallbackTask(arg0);
    } else {
        addRenderCallback(&gModelRenderCallbackList, (RenderCallback)drawEndingCreditsTumblingSnowboard, arg0);
    }
}

void updateEndingCreditsTumblingSnowboardBounce(EndingCreditsTumblingSnowboard *arg0) {
    volatile s32 pad[2];
    Transform3D sp48;
    Transform3D sp28;
    Transform3D *sp24[1];
    s32 timer;

    arg0->timer += 1;
    if (arg0->mode == 1) {
        timer = arg0->timer;
        if (timer < 6) {
            arg0->transform.translation.y = (arg0->transform.translation.y - (timer * 0x15000)) + 0x80000;
        } else {
            arg0->transform.translation.y = (arg0->transform.translation.y - (timer * 0x15000)) + 0x124000;
        }
        arg0->transform.translation.x += 0xC0000;
    } else {
        timer = arg0->timer;
        if (timer < 5) {
            arg0->transform.translation.y = (arg0->transform.translation.y - (timer << 0xF)) + 0x40000;
        } else {
            arg0->transform.translation.y = (arg0->transform.translation.y - (timer * 0x3800)) + 0xFFFE8800;
        }
        arg0->transform.translation.x += 0x1D000;
    }

    makeFixedRotationYX(sp48.rotation, 0x400, 0x400);
    if (arg0->mode == 1) {
        makeFixedRotationZ(sp28.rotation, 0x1000 - (arg0->timer << 6));
    } else {
        makeFixedRotationZ(sp28.rotation, 0x1000 - (arg0->timer * 0x28));
    }

    sp24[0] = &arg0->transform;
    multiplyFixedMatrix3s(sp48.rotation, sp28.rotation, sp24[0]->rotation);

    if (arg0->mode == 1) {
        if (arg0->transform.translation.x >= 0x1900000) {
            arg0->timer = 0;
            setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingCreditsTumblingSnowboardWaitForRemove);
        }
    } else if (arg0->timer == 0x14) {
        arg0->timer = 0;
        arg0->transform.translation.y = 0x8BD1E;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingCreditsTumblingSnowboardWaitForRemove);
        makeFixedRotationYX(sp48.rotation, 0x400, 0x400);
        makeFixedRotationZ(sp28.rotation, 0xC00);
        multiplyFixedMatrix3s(sp48.rotation, sp28.rotation, sp24[0]->rotation);
        makeFixedRotationX(sp48.rotation, 0x300);
        sp28 = *sp24[0];
        multiplyFixedMatrix3s(sp28.rotation, sp48.rotation, sp24[0]->rotation);
    }

    addRenderCallback(&gModelRenderCallbackList, (RenderCallback)drawEndingCreditsTumblingSnowboard, arg0);
}

void waitEndingCreditsTumblingSnowboardPhase15(EndingCreditsTumblingSnowboard *arg0) {
    if (gEndingCreditsSequencePhase == 0x15) {
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)updateEndingCreditsTumblingSnowboardBounce);
    }
    addRenderCallback(&gModelRenderCallbackList, (RenderCallback)drawEndingCreditsTumblingSnowboard, arg0);
}

void updateEndingCreditsTumblingSnowboardSlideIn(EndingCreditsTumblingSnowboard *arg0) {
    arg0->transform.translation.x = arg0->transform.translation.x + 0xFFFB8000;
    arg0->timer++;
    if (arg0->timer == 0xA2) {
        arg0->timer = 0;
        setCallbackTaskCallback(arg0, (CallbackTaskCallback)waitEndingCreditsTumblingSnowboardPhase15);
    }
    addRenderCallback(&gModelRenderCallbackList, (RenderCallback)drawEndingCreditsTumblingSnowboard, arg0);
}
