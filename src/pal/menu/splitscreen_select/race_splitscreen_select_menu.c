/* PAL copy: verified C and PAL assembly; consolidate after the whole file matches. */
#include "game/race/race_state.h"
#include "common.h"
#include "assets.h"
#include "game/audio/sound_manager.h"
#include "game/engine/callback_task_scheduler.h"
#include "game/engine/asset_manager.h"
#include "game/menu/character_select/character_select_course_menu.h"
#include "game/engine/game_task_scheduler.h"
#include "game/menu/main_menu/controller_main_menu_flow.h"
#include "game/menu/renderer/menu_render_utils.h"
#include "game/menu/renderer/menu_renderer.h"
#include "game/menu/splitscreen_select/race_splitscreen_select_menu.h"
#include "game/menu/splitscreen_select/race_splitscreen_select_ui.h"
#include "game/menu/race_setup/race_setup_ui.h"
#include "game/engine/viewport_manager.h"
#include "game/race/player/race_player_input.h"
#include "game/engine/system_runtime.h"
#include "game/menu/race_setup/race_setup_menu.h"

RaceSplitscreenSelectMenuState gRaceSplitscreenSelectCursorTarget;

void returnToRaceSplitscreenSelectMenu(void) {
    gCurrentGameTask->callbackData0 = 1;
    requestMusicSequenceBank(1);
    gMenuSelectionConfirmTimer = 0;
    gRacePlayers[0].menuState = 0;
    gActiveMenuTask = 0;
    gCurrentGameTask->callbackData1 = 0;
    gMenuFlowState = 0;
    gMenuExitSelection = 0;
    gCourseSelectFromRaceTypeMenu = 0;
    gMenuInputRepeatTimers[0] = 0;
    gMenuFadeAlpha = gCurrentGameTask->callbackData0;
    setCurrentGameTaskCallback(updateRaceSplitscreenSelectMenu, 0);
    gRaceSplitscreenSelectCursorTarget.state = 0;
    gRaceSplitscreenSelectCursorTarget.alphaTarget = 0;
    updateCallbackTasks();
}

// clang-format off
void initRaceSplitscreenSelectMenu(void) {
    requestMusicSequenceBank(1);
    gRaceSplitscreenSelectUnusedState = 0;
    gCourseSelectFromRaceTypeMenu = 0;
    resetAllViewports();
    configureViewport(0, 0xA0, 0x78, 0x120, 0xD0, 0x140, 0xF0, 1.333333373f);
    gFramebufferRenderInterval.value = 0;
    gCurrentGameTask->callbackData0 = 0xFF;
    LOAD_ASSET(_5A1ED0, 0x21);
    LOAD_ASSET(MENU_FONT_WIDE, 0x22);
    LOAD_ASSET(MENU_FONT_NARROW, 0x23);
    LOAD_ASSET(MENU_LOGO_BACKGROUND, 0x26);
    LOAD_ASSET(SHARED_UI_SPRITES, 0x1F);
    LOAD_ASSET(_59AAA0, 0x24);
    initCallbackTaskScheduler(0);
    createCallbackTask((CallbackTaskCallback)initScrollingMenuBackdropActor, 0, 0x5E);
    gMenuSelectionConfirmTimer = 0;
    gRacePlayers[0].menuState = 0;
    gActiveMenuTask = 0;
    gCurrentGameTask->callbackData1 = 0;
    gMenuExitSelection = 0;
    gMenuInputRepeatTimers[0] = 0;
    gMenuFadeAlpha = gCurrentGameTask->callbackData0;
    setCurrentGameTaskCallback(updateRaceSplitscreenSelectMenu, 0);
    gRaceSplitscreenSelectCursorTarget.state = 0;
    gRaceSplitscreenSelectCursorTarget.alphaTarget = 0;
    updateCallbackTasks();
}
// clang-format on

// clang-format off
void updateRaceSplitscreenSelectMenu(void) {
    s32 pressedInput;
    s32 heldUp;
    u8 oldSelection;
    u8 confirmTimer;
    GameTaskCallback callback;

    if (gCurrentGameTask->callbackData0 != 0) {
        gCurrentGameTask->callbackData0 = stepMenuFadeAlpha((s16)gCurrentGameTask->callbackData0, 0x24, 0);
        if (gCurrentGameTask->callbackData0 == 0) {
            createCallbackTask((CallbackTaskCallback)initRaceSplitscreenSelectPlayerCountIcons, 0, 0x63);
        }
    } else {
        if ((gRaceSplitscreenSelectCursorTarget.portraitAlpha == 0x100) && (gRacePlayers[0].menuState == 0)) {
            if (gMenuSelectionConfirmTimer == 0) {
                if (gRaceSplitscreenSelectCursorTarget.state == 1) {
                    heldUp = gPlayerInputHeld[0] & (STICK_UP | U_JPAD);
                    oldSelection = gRaceSplitscreenMode;
                    if ((heldUp == 0) && !(gPlayerInputHeld[0] & (STICK_DOWN | D_JPAD))) {
                        gMenuInputRepeatTimers[0] = 0;
                    }
                    pressedInput = gPlayerInputPressed[0];
                    if ((pressedInput & (STICK_UP | U_JPAD)) || ((heldUp != 0) && (gMenuInputRepeatTimers[0] >= 0xB) &&
                                                                 ((gMenuInputRepeatTimers[0] % 3) == 0))) {
                        if (!gMenuInputRepeatTimers[0]) {
                            gMenuInputRepeatTimers[0] = (gMenuInputRepeatTimers[0] = gMenuInputRepeatTimers[0] + 1);
                        }
                        if (gRaceSplitscreenMode > 0) {
                            gRaceSplitscreenMode--;
                        }
                    } else {
                        if ((pressedInput & (STICK_DOWN | D_JPAD)) ||
                            ((gPlayerInputHeld[0] & (STICK_DOWN | D_JPAD)) && (gMenuInputRepeatTimers[0] >= 0xB) &&
                             ((gMenuInputRepeatTimers[0] % 3) == 0))) {
                            if (!gMenuInputRepeatTimers[0]) {
                                gMenuInputRepeatTimers[0] = gMenuInputRepeatTimers[0] + 1;
                            }
                            if (gRaceSplitscreenMode < 4) {
                                gRaceSplitscreenMode++;
                            }
                        }
                    }
                    if (gMenuInputRepeatTimers[0]) {
                        gMenuInputRepeatTimers[0]++;
                        if (gMenuInputRepeatTimers[0] == 0xFFFF) {
                            gMenuInputRepeatTimers[0] = 0xC;
                        }
                    }
                    if (oldSelection != gRaceSplitscreenMode) {
                        enqueueSoundEffect(SFX_MENU_CURSOR, SFX_PRIORITY_NORMAL);
                        pressedInput = gPlayerInputPressed[0];
                    }
                    if ((pressedInput & START_BUTTON) || ((pressedInput & A_BUTTON) && (gMenuFlowState == 5))) {
                        if ((gRaceSplitscreenMode == 3) && (gRacePlayers[0].selectedCharacterId == 5)) {
                            enqueueSoundEffect(SFX_MENU_BACK, SFX_PRIORITY_NORMAL);
                        } else {
                            enqueueSoundEffect(SFX_CONFIRM, SFX_PRIORITY_NORMAL);
                            gMenuSelectionConfirmTimer = 1;
                            gRaceSplitscreenSelectCursorTarget.state = 2;
                            gRaceSplitscreenSelectCursorTarget.alphaTarget = 0x100;
                            gMenuExitSelection = 0;
                        }
                    }
                }
            } else {
                gMenuSelectionConfirmTimer++;
            }
        }

        confirmTimer = gMenuSelectionConfirmTimer;
        if (((gPlayerInputPressed[0] & B_BUTTON) && (gMenuFlowState == 5)) && (confirmTimer == 0)) {
            enqueueSoundEffect(SFX_MENU_ACCEPT, SFX_PRIORITY_NORMAL);
            gMenuSelectionConfirmTimer = 1;
            gRaceSplitscreenSelectCursorTarget.state = 2;
            gRaceSplitscreenSelectCursorTarget.alphaTarget = 0x100;
            gMenuExitSelection = 1;
        }

        confirmTimer = gMenuSelectionConfirmTimer;
        if (confirmTimer == 7) {
            gRacePlayers[0].menuState = 1;
            gMenuSelectionConfirmTimer = gMenuSelectionConfirmTimer + 1;
        }
        if (gRacePlayers[0].menuState == 2) {
            setCurrentGameTaskCallback(callback = handleRaceSplitscreenSelectMenuSelection, 0);
            if (gMenuExitSelection == 0) {
                requestMusicSequenceStop(4);
            }
        }
    }
    gMenuFlowState = 0;
    updateCallbackTasks();
}
// clang-format on

// clang-format off
void handleRaceSplitscreenSelectMenuSelection(void) {
    u8 v0;

    v0 = gRaceSplitscreenMode;
    if ((v0 == 0 || v0 == 2) && gMenuExitSelection == 0) {
        setCurrentGameTaskCallback(initCharacterSelectCourseMenuFromPlayerSelect, 0);
        gMenuFlowState = 0;
    } else {
        setCurrentGameTaskCallback(fadeOutRaceSplitscreenSelectMenu, 0);
    }
    updateCallbackTasks();
}
// clang-format on

// clang-format off
void fadeOutRaceSplitscreenSelectMenu(void) {
    if (gCurrentGameTask->callbackData0 != 0xFF) {
        gCurrentGameTask->callbackData0 = stepMenuFadeAlpha((s16)gCurrentGameTask->callbackData0, 0x24, 1);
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
            if (gMenuExitSelection == 1) {
                gMenuFlowState = 1;
            } else {
                gMenuFlowState = 0;
            }
            resumeGameTask(2);
            removeGameTask(4);
        }
    }
}
// clang-format on
