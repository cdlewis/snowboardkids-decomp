/* PAL copy: verified C and PAL assembly; consolidate after the whole file matches. */
#include "assets.h"
#include "game/ending/ending_credits_flow.h"
#include "game/engine/relocatable_heap.h"
#include "game/audio/sound_manager.h"
#include "game/engine/callback_task_scheduler.h"
#include "game/engine/asset_manager.h"
#include "game/engine/system_runtime.h"
#include "game/engine/game_task_scheduler.h"
#include "game/race/camera/race_camera.h"
#include "game/ending/ending_credits_ui.h"
#include "game/ending/ending_credits_effects.h"
#include "game/race/effects/race_start_transition.h"
#include "game/ending/ending_credits_slash.h"
#include "game/ending/ending_credits_nancy.h"
#include "game/ending/ending_credits_jam.h"
#include "game/ending/ending_credits_linda.h"
#include "game/ending/ending_credits_tommy.h"
#include "game/menu/main_menu/main_menu_scene_model.h"
#include "game/engine/viewport_manager.h"
#include "game/menu/renderer/menu_render_utils.h"
#include "game/menu/renderer/menu_renderer.h"

/* Preserve the original ending-flow BSS order for each regional layout. */
s16 gEndingCreditsUnusedValue;
u16 gEndingCreditsSequencePhase;
u8 gEndingCreditsHandshakeState;
u8 gEndingCreditsTransitionSnowboardIconSpinStep;
s16 gEndingCreditsTransitionSnowboardIconAngle;
u8 gEndingCreditsCharacterAuraDoneFlags[ENDING_CREDITS_CHARACTER_COUNT];
Vec3i gMenuCameraTargetOffset;

const f32 gEndingCreditsViewportAspectRatio[4] = { 1.333333373f, 0.0f, 0.0f, 0.0f };

// clang-format off
void initEndingCreditsFlow(void) {
    s32 sp34;
    s32 temp_v0;
    volatile GameTask *state;

    resetRaceCameras();
    gRaceCameras[0].update = updateMenuCameraObjectWithTargetOffsetCallback;
    gRaceCameras[0].distance = 0x5D24000;
    gRaceCameras[0].pitch = 0xFC0;
    resetAllViewports();
    configureViewportWithFovAndFarClip(
        0,
        0xA0,
        0x38,
        0x120,
        0x50,
        0x140,
        0xF0,
        gEndingCreditsViewportAspectRatio[0],
        0x14,
        0xAF0
    );
    gFramebufferRenderInterval.value = 0;
    gMenuCameraTargetOffset.x = 0;
    if (1) {
        gMenuCameraTargetOffset.y = 0xFFB60000;
        gMenuCameraTargetOffset.z = 0;
        gEndingCreditsUnusedValue = 0;
        gEndingCreditsSequencePhase = 0;
        temp_v0 = 0;
        gEndingCreditsHandshakeState = 0;
        gEndingCreditsTransitionSnowboardIconAngle = 0;
        if (1) {
            gEndingCreditsTransitionSnowboardIconSpinStep = 0;
            gEndingCreditsCharacterAuraDoneFlags[ENDING_CREDITS_CHARACTER_SLASH] = temp_v0;
            temp_v0++;
            gEndingCreditsCharacterAuraDoneFlags[temp_v0 + 1] = 0;
            gEndingCreditsCharacterAuraDoneFlags[temp_v0 + 2] = 0;
            gEndingCreditsCharacterAuraDoneFlags[temp_v0 + 3] = 0;
            gEndingCreditsCharacterAuraDoneFlags[temp_v0] = 0;
            LOAD_ASSET(_608560, 0x21);
            LOAD_ASSET(MENU_FONT_WIDE, 0x22);
            LOAD_ASSET(_609AA0, 0x26);
            LOAD_ASSET(_60ECB0, 0x27);
            temp_v0 = ASSET_SIZE(SNOWBOARD_MODELS);
            sp34 = temp_v0;
            gAssetHandles[0xC] = allocRelocatableHeapBlock((unsigned long)temp_v0);
            DMA_ASSET(SNOWBOARD_MODELS, getRelocatableHeapBlockBase(gAssetHandles[0xC]), sp34);
            LOAD_ASSET(SNOWBOARD_TEXTURES, 0xD);
            loadMainMenuSceneModelAssets();
            initCallbackTaskScheduler(0);
            createCallbackTask((CallbackTaskCallback)initEndingCreditsTransitionSnowboardIcon, 0, 0x64);
            createCallbackTask((CallbackTaskCallback)initEndingCreditsTransitionLogoWipe, 0, 0x64);
            createCallbackTask((CallbackTaskCallback)initEndingCreditsTransitionSnowflakeIcon, 0, 0x64);
        }
        gCurrentGameTask->callbackData0 = 0xFF;
    }
    state = gCurrentGameTask;
    gMenuFadeAlpha = state->callbackData0;
    gCurrentGameTask->callbackData1 = 5;
    setCurrentGameTaskCallback(fadeInEndingCreditsFlow, 0);
}
// clang-format on

void fadeInEndingCreditsFlow(void) {
    if (gCurrentGameTask->callbackData1 != 0) {
        gCurrentGameTask->callbackData1--;
    } else {
        if (gCurrentGameTask->callbackData0 != 0) {
            gCurrentGameTask->callbackData0 = stepMenuFadeAlpha((s16)gCurrentGameTask->callbackData0, 0x10, 0);
        } else {
            setCurrentGameTaskCallback(updateEndingCreditsFlow, 0);
            createCallbackTask((CallbackTaskCallback)initEndingCreditsPageTextActor, 0, 0x64);
            createCallbackTask((CallbackTaskCallback)initEndingCreditsSlash, 0, 0x64);
            createCallbackTask((CallbackTaskCallback)initEndingCreditsNancy, 0, 0x64);
            createCallbackTask((CallbackTaskCallback)initEndingCreditsTommy, 0, 0x64);
            createCallbackTask((CallbackTaskCallback)initEndingCreditsJam, 0, 0x64);
            createCallbackTask((CallbackTaskCallback)initEndingCreditsLinda, 0, 0x64);
            requestMusicSequenceBank(0xA);
        }
    }
    updateCallbackTasks();
}

void updateEndingCreditsFlow(void) {
    if (gEndingCreditsSequencePhase == 0x43) {
        gCurrentGameTask->callbackData1++;
        if (gCurrentGameTask->callbackData1 == 0x12C) {
            gCurrentGameTask->callbackData1 = 0;
            setCurrentGameTaskCallback(fadeOutEndingCreditsFlow, 0);
        }
    }
    updateCallbackTasks();
    gCurrentMenuCameraObject = &gRaceCameras[0];
    gCurrentMenuCameraObject->update();
}

// clang-format off
void fadeOutEndingCreditsFlow(void) {
    if (gCurrentGameTask->callbackData0 != 0xFF) {
        gCurrentGameTask->callbackData0 = stepMenuFadeAlpha((s16)gCurrentGameTask->callbackData0, 0x10, 1);
        if (gCurrentGameTask->callbackData0 == 0xFF) {
            gFramebufferSwapHold = 1;
        } else {
            updateCallbackTasks();
        }
    } else {
        if (gPendingFramebufferSwapCount == 2) {
            releaseMenuAssetHandles();
            gFramebufferSwapHold = 0;
            gFramebufferRenderInterval.value = 0;
            resumeGameTask(2);
            removeGameTask(4);
        }
    }
}
// clang-format on
