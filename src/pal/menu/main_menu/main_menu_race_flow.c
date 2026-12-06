/* PAL copy: verified C and PAL assembly; consolidate after the whole file matches. */
#include "game/race/race_state.h"
#include "common.h"
#include "assets.h"
#include "game/audio/sound_manager.h"
#include "game/engine/callback_task_scheduler.h"
#include "game/engine/asset_manager.h"
#include "game/race/scene/race_scene_setup.h"
#include "game/race/player/race_player_input.h"
#include "game/engine/game_task_scheduler.h"
#include "game/menu/training/training_course_ui.h"
#include "game/menu/renderer/menu_render_utils.h"
#include "game/menu/renderer/menu_screen_effects.h"
#include "game/menu/main_menu/controller_main_menu_flow.h"
#include "game/menu/main_menu/main_menu_panel_ui.h"
#include "game/race/camera/race_camera.h"
#include "game/menu/main_menu/main_menu_race_flow.h"
#include "game/race/player/race_player_update.h"
#include "game/race/ui/race_hud.h"
#include "game/engine/viewport_manager.h"
#include "game/engine/system_runtime.h"
#include "game/race/flow/race_flow.h"

#define MAIN_MENU_MODE_PREVIEW_RACE_VIEWPORT_ZOOM_FRAMES 0x10

typedef struct {
    /* 0x0 */ u8 courseIndex;
    /* 0x1 */ u8 pad1[3];
    /* 0x4 */ u8 *romStart;
    /* 0x8 */ u8 *romEnd;
} MainMenuModePreviewRaceCourseAsset;

u8 gMainMenuSelectionResult;

MainMenuModePreviewRaceCourseAsset gMainMenuModePreviewRaceCourseAssets[] = {
    { RACE_COURSE_BIG_SNOWMAN,     { RACE_COURSE_BIG_SNOWMAN, 0, 0 }, NULL,                     NULL                   },
    { RACE_COURSE_BIG_SNOWMAN,     { RACE_COURSE_BIG_SNOWMAN, 0, 0 }, (u8 *)&_258C80_ROM_START, (u8 *)&_258C80_ROM_END },
    { RACE_COURSE_BIG_SNOWMAN,     { RACE_COURSE_BIG_SNOWMAN, 0, 0 }, (u8 *)&_25B410_ROM_START, (u8 *)&_25B410_ROM_END },
    { RACE_COURSE_ROOKIE_MOUNTAIN,
     { RACE_COURSE_BIG_SNOWMAN, 0, 0 },
     (u8 *)&_25DF80_ROM_START,
     (u8 *)&_25DF80_ROM_END                                                                                            },
    { RACE_COURSE_BIG_SNOWMAN,     { RACE_COURSE_BIG_SNOWMAN, 0, 0 }, (u8 *)&_260A30_ROM_START, (u8 *)&_260A30_ROM_END },
    { RACE_COURSE_BIG_SNOWMAN,     { RACE_COURSE_BIG_SNOWMAN, 0, 0 }, (u8 *)&_263520_ROM_START, (u8 *)&_263520_ROM_END },
    { RACE_COURSE_DIZZY_LAND,      { RACE_COURSE_BIG_SNOWMAN, 0, 0 }, (u8 *)&_265D30_ROM_START, (u8 *)&_265D30_ROM_END },
    { RACE_COURSE_SUNSET_ROCK,     { RACE_COURSE_BIG_SNOWMAN, 0, 0 }, (u8 *)&_2688C0_ROM_START, (u8 *)&_2688C0_ROM_END },
    { RACE_COURSE_GRASS_VALLEY,    { RACE_COURSE_BIG_SNOWMAN, 0, 0 }, (u8 *)&_26B1D0_ROM_START, (u8 *)&_26B1D0_ROM_END },
    { RACE_COURSE_NIGHT_HIGHWAY,   { RACE_COURSE_BIG_SNOWMAN, 0, 0 }, (u8 *)&_26DE60_ROM_START, (u8 *)&_26DE60_ROM_END },
    { RACE_COURSE_ROOKIE_MOUNTAIN,
     { RACE_COURSE_BIG_SNOWMAN, 0, 0 },
     (u8 *)&_270730_ROM_START,
     (u8 *)&_270730_ROM_END                                                                                            },
    { RACE_COURSE_BIG_SNOWMAN,     { RACE_COURSE_BIG_SNOWMAN, 0, 0 }, (u8 *)&_2732E0_ROM_START, (u8 *)&_2732E0_ROM_END },
};
s16 gMainMenuModePreviewRaceDurationBySelection[] = {
    0x384, 0x287, 0x2BB, 0x33B, 0x23F, 0x2B2, 0x2C7, 0x138, 0x1AF, 0x1FD, 0x16A, 0x1E2, 0, 0, 0, 0,
};

void startMainMenuModePreviewRaceFlow(void) {
    gMainMenuModeSelection = 1;
    setCurrentGameTaskCallback(initMainMenuModePreviewRaceSelectionMenu, 0);
}

// clang-format off
void initMainMenuModePreviewRaceSelectionMenu(void) {
    LOAD_ASSET(_1F1A90, 0x28);
    LOAD_ASSET(MENU_FONT_WIDE, 0x29);
    LOAD_ASSET(_60F1A0, 0x2A);
    LOAD_ASSET(SHARED_UI_SPRITES, 0x1F);
    LOAD_RAW_ASSET(_1467B0, 8);
    LOAD_ASSET(_1DE360, 9);
    gMainMenuSelectionResult = 0;
    gFramebufferRenderInterval.value = 0;
    gMenuFadeAlpha = 0xFF;
    resetAllViewports();
    gViewportStates[0].overlayAlpha = 0x80;
    initCallbackTaskScheduler(0);
    configureMenuViewport(0, 0xA0, 0x78, 0x120, 0xD0, 0x140, 0xF0, 1.3333334f);
    resetRaceCameras();
    setRaceCameraMode(0, 0x1F);
    createCallbackTaskWithUserId((CallbackTaskCallback)&initMainMenuBoardModels, 0, 0x64, 0);
    createCallbackTask((CallbackTaskCallback)&initMainMenuModeSelectGrid, 0, 0x64);
    setCurrentGameTaskCallback(&fadeInMainMenuModePreviewRaceSelectionMenu, 0);
    requestMusicSequenceBank(7);
}
// clang-format on

// clang-format off
void fadeInMainMenuModePreviewRaceSelectionMenu(void) {
    gMenuFadeAlpha -= 0x10;
    if (gMenuFadeAlpha <= 0) {
        gMenuFadeAlpha = 0;
        setCurrentGameTaskCallback(&updateMainMenuModePreviewRaceSelectionMenu, 0);
    }
    updateRaceCamera(0);
    updateCallbackTasks();
}
// clang-format on

void updateMainMenuModePreviewRaceSelectionMenu(void) {
    if (gMainMenuSelectionResult != 0) {
        if (gMainMenuModeSelection == 0xC) {
            requestMusicSequenceStop(0x3C);
        }
        setCurrentGameTaskCallback(&fadeOutMainMenuModePreviewRaceSelectionMenu, 0);
    }
    updateRaceCamera(0);
    updateCallbackTasks();
}

void fadeOutMainMenuModePreviewRaceSelectionMenu(void) {
    gMenuFadeAlpha += 0x10;
    if (gMenuFadeAlpha >= 0xFF) {
        gMenuFadeAlpha = 0xFF;
        gFramebufferSwapHold = 1;
        setCurrentGameTaskCallback(&exitMainMenuModePreviewRaceSelectionMenu, 0);
    }
    updateRaceCamera(0);
    updateCallbackTasks();
}

void exitMainMenuModePreviewRaceSelectionMenu(void) {
    if (gPendingFramebufferSwapCount == 2) {
        releaseMenuAssetHandles();
        gFramebufferSwapHold = 0;
        gFramebufferRenderInterval.value = 0;
        if (gMainMenuModeSelection != 0xC) {
            setCurrentGameTaskCallback(&initMainMenuModePreviewRace, 0);
        } else {
            gMenuFlowState = 0;
            resumeGameTask(3);
            removeGameTask(4);
        }
    }
}

// clang-format off
void initMainMenuModePreviewRace(void) {
    MainMenuModePreviewRaceCourseAsset *temp_v0;
    s32 one0;
    s32 one1;
    s32 two0;
    s32 five0;
    unsigned long five1;
    s32 six0;
    s32 seven0;
    s32 two1;
    long long two2;
    long long three0;
    s32 seven1;
    s32 i;
    RacePlayer *player;

    gRaceCourseIndex.signedValue = (s16)gMainMenuModePreviewRaceCourseAssets[gMainMenuModeSelection].courseIndex;
    gRaceUpdatePaused = 0;
    gRaceCameraModeChangeDisabled = 0;
    gRaceResultState = 0;
    gRaceDemoPlaybackEnabled = 0;
    gTrainingCourseLesson = 0;
    gRaceSplitscreenMode = 0;
    gRaceTypeSelection = 0;
    resetGameplayRng();

    one0 = 1;
    two2 = 1;
    one1 = two2;
    two0 = 2;
    five0 = 5;
    six0 = 6;
    seven0 = 7;
    two1 = 2;
    two2 = two1;
    three0 = 3;
    seven1 = 7;
    gRacePlayers->isCpu = 0;
    gRacePlayers[1].isCpu = 0;
    gRacePlayers[2].isCpu = 0;
    gRacePlayers[3].isCpu = 0;
    gRacePlayers->characterId = 0;
    gRacePlayers[1].characterId = one0;
    gRacePlayers[2].characterId = two0;
    gRacePlayers[3].characterId = 3;
    gRacePlayers->snowboardIndex = 0;
    gRacePlayers[1].snowboardIndex = 0;
    gRacePlayers[2].snowboardIndex = 0;
    /* Shared with the five-lap setup; retain this temporary for matching. */
    five1 = RACE_PLAYER_INPUT_REPLAY;
    gRacePlayers[3].snowboardIndex = 0;
    gRacePlayers->snowboardTextureIndex = 3;
    gRacePlayers[1].snowboardTextureIndex = five0;
    player = gRacePlayers;
    gRacePlayers[2].snowboardTextureIndex = six0;
    gRacePlayers[3].snowboardTextureIndex = seven0;
    player->cpuPathIndex = 0;
    gRacePlayers[1].cpuPathIndex = one1;
    gRacePlayers[2].cpuPathIndex = two2;
    gRacePlayers[3].cpuPathIndex = three0;
    gPlayerCount = 4;
    player->isActive = one1;
    gRacePlayers[1].isActive = one1;
    gRacePlayers[2].isActive = one1;
    gRacePlayers[3].isActive = one1;
    gRacePlayerCount = 4;
    gRaceLapCount = five1;
    gRacePlayerAttackStartTimer = 0x64;
    initCallbackTaskScheduler(one1);

    for (i = 0; i < RACE_PLAYER_COUNT; i++) {
        gRacePlayers[i].unk15 = 0;
        gRacePlayers[i].soundDisabled = 0;
        gRacePlayers[i].replayInputSource = five1;
    }

    temp_v0 = &gMainMenuModePreviewRaceCourseAssets[gMainMenuModeSelection];
    loadCompressedRomAsset(temp_v0->romStart, temp_v0->romEnd, 0x2B);
    loadRaceCourseAssets();
    loadRaceCharacterAssets();
    resetRaceCameras();
    resetAllViewports();
    gFramebufferRenderInterval.value = 0;
    initRacePlayers();
    gPlayerCount = 1;
    initRaceHud();
    gPlayerCount = 4;
    configureViewport(0, 0xA0, 0x50, 0x108, 0x78, 0x140, 0x8C, 2.285714388f);
    gRacePlayerHudStatuses[0].active = one1;
    gFramebufferRenderInterval.value = 0;
    initRaceCourseSceneTasks();
    gMenuFadeAlpha = 0xFF;
    gRaceRumbleEnabled = 0;
    gMenuFlowState = one1;
    LOAD_ASSET(MENU_FONT_WIDE, 0x29);
    LOAD_ASSET(_60F1A0, 0x2A);
    gMainMenuSelectionResult = 0;
    createCallbackTask((CallbackTaskCallback)initMainMenuModeDescriptionPanel, 0, 0x64);
    createCallbackTask((CallbackTaskCallback)initRaceSetupPreviewCornerMasks, 0, 0x64);
    one1++;
    one1--;
    setCurrentGameTaskCallback(fadeInMainMenuModePreviewRace, 0);
    requestMusicSequenceBank(seven1);
}
// clang-format on

// clang-format off
void fadeInMainMenuModePreviewRace(void) {
    gMenuFadeAlpha -= 0x10;
    if (gMenuFadeAlpha < 0) {
        gMenuFadeAlpha = 0;
        setCurrentGameTaskCallback(&waitForMainMenuModePreviewRaceStart, 0);
    }
    updateRacePlayers();
    updateCallbackTasksWithMinPriority(0x63);
    updateRacePlayersPostUpdate();
    updateRemainingCallbackTasks();
    updateRaceCameras();
    gViewportStates[0].overlayAlpha = 0x80;
}
// clang-format on

// clang-format off
void waitForMainMenuModePreviewRaceStart(void) {
    updateRacePlayers();
    updateCallbackTasksWithMinPriority(0x63);
    updateRacePlayersPostUpdate();
    updateRemainingCallbackTasks();
    updateRaceCameras();
    if (gMainMenuSelectionResult != 0) {
        gCurrentGameTask->callbackData0 = 0;
        requestMusicSequenceStop(0x20);
        setCurrentGameTaskCallback(&zoomMainMenuModePreviewRaceViewport, 0);
    }
    gViewportStates[0].overlayAlpha = 0x80;
}
// clang-format on

void zoomMainMenuModePreviewRaceViewport(void) {
    s32 timer;
    s32 width;
    s32 centerY;
    s32 scaleY;
    s32 height;
    f32 aspect;

    gCurrentGameTask->callbackData0 += 1;
    timer = gCurrentGameTask->callbackData0;
    width = (s16)(((timer * 0x18) / 16) + 0x108);
    centerY = (s16)(((timer * 0x28) / 16) + 0x50);
    height = (s16)((((0, timer) * 0x58) / 16) + 0x78);
    scaleY = (s16)(((timer * 0x64) / 16) + 0x8C);
    aspect = (f32)((((f64)timer * -0.9523809523809523) / 0x10) + 2.2857142857142856);
    timer = 0x140;
    configureViewport(width * 0, 0xA0, centerY, width, height, timer, scaleY, aspect);
    if (gCurrentGameTask->callbackData0 == MAIN_MENU_MODE_PREVIEW_RACE_VIEWPORT_ZOOM_FRAMES) {
        requestMusicSequenceBank(0xF);
        configureViewport(0, 0xA0, 0x78, 0x120, 0xD0, timer, 0xF0, 1.3333334f);
        gCurrentGameTask->callbackData0 = 0;
        setCurrentGameTaskCallback(runMainMenuModePreviewRace, 0);
    }
    updateRacePlayers();
    updateCallbackTasksWithMinPriority(0x63);
    updateRacePlayersPostUpdate();
    updateRemainingCallbackTasks();
    updateRaceCameras();
}

// clang-format off
void runMainMenuModePreviewRace(void) {
    gMenuFlowState = 0;
    updateRacePlayers();
    updateCallbackTasksWithMinPriority(0x63);
    updateRacePlayersPostUpdate();
    updateRemainingCallbackTasks();
    updateRaceCameras();
    updateRaceHud();
    gCurrentGameTask->callbackData0 += 1;
    if (gCurrentGameTask->callbackData0 == gMainMenuModePreviewRaceDurationBySelection[gMainMenuModeSelection]) {
        setCurrentGameTaskCallback(fadeOutMainMenuModePreviewRace, 0);
        requestMusicSequenceStop(0x40);
    }
}
// clang-format on

void fadeOutMainMenuModePreviewRace(void) {
    updateRacePlayers();
    updateCallbackTasksWithMinPriority(0x63);
    updateRacePlayersPostUpdate();
    updateRemainingCallbackTasks();
    updateRaceCameras();
    updateRaceHud();
    gMenuFadeAlpha += 0x10;
    if (gMenuFadeAlpha >= 0xFF) {
        gFramebufferSwapHold = 1;
        {
            void (*func_ptr)(void) = returnToMainMenuModePreviewRaceSelectionMenu;
            setCurrentGameTaskCallback(func_ptr, 0);
        }
    }
}

void returnToMainMenuModePreviewRaceSelectionMenu(void) {
    if (gPendingFramebufferSwapCount == 2) {
        stopSoundEffects();
        releaseMenuAssetHandles();
        gFramebufferSwapHold = 0;
        gFramebufferRenderInterval.value = 0;
        setCurrentGameTaskCallback(&initMainMenuModePreviewRaceSelectionMenu, 0);
    }
}
