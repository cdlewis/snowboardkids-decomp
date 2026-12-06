/* PAL copy: verified C and PAL assembly; consolidate after the whole file matches. */
#include "game/menu/menu_scratch.h"
#include "game/race/race_state.h"
#include "common.h"
#include "game/save_data.h"
#include "assets.h"
#include "game/audio/sound_manager.h"
#include "game/engine/callback_task_scheduler.h"
#include "game/engine/asset_manager.h"
#include "game/menu/character_select/character_select_course_menu.h"
#include "game/menu/character_select/character_select_course_ui.h"
#include "game/menu/main_menu/controller_main_menu_flow.h"
#include "game/engine/game_task_scheduler.h"
#include "game/menu/renderer/menu_render_utils.h"
#include "game/menu/renderer/menu_renderer.h"
#include "game/menu/race_type_select/race_type_select_menu.h"
#include "game/menu/splitscreen_select/race_splitscreen_select_menu.h"
#include "game/menu/race_setup/race_setup_ui.h"
#include "game/engine/viewport_manager.h"
#include "game/race/player/race_player_input.h"
#include "game/engine/system_runtime.h"
#include "game/menu/race_setup/race_setup_menu.h"

CharacterSelectCourseMenuData gCharacterSelectCourseMenuData = {
    {
     { RACE_COURSE_ROOKIE_MOUNTAIN,
          RACE_COURSE_BIG_SNOWMAN,
          RACE_COURSE_SUNSET_ROCK,
          RACE_COURSE_NIGHT_HIGHWAY,
          RACE_COURSE_GRASS_VALLEY,
          RACE_COURSE_DIZZY_LAND,
          -1,
          0,
          0,
          0,
          0 },
     { RACE_COURSE_ROOKIE_MOUNTAIN,
          RACE_COURSE_BIG_SNOWMAN,
          RACE_COURSE_SUNSET_ROCK,
          RACE_COURSE_NIGHT_HIGHWAY,
          RACE_COURSE_GRASS_VALLEY,
          RACE_COURSE_DIZZY_LAND,
          RACE_COURSE_QUICKSAND_VALLEY,
          -1,
          0,
          0,
          0 },
     { RACE_COURSE_ROOKIE_MOUNTAIN,
          RACE_COURSE_BIG_SNOWMAN,
          RACE_COURSE_SUNSET_ROCK,
          RACE_COURSE_NIGHT_HIGHWAY,
          RACE_COURSE_GRASS_VALLEY,
          RACE_COURSE_DIZZY_LAND,
          RACE_COURSE_QUICKSAND_VALLEY,
          RACE_COURSE_SILVER_MOUNTAIN,
          -1,
          0,
          0 },
     },
    { RACE_COURSE_ROOKIE_MOUNTAIN,
     RACE_COURSE_BIG_SNOWMAN, RACE_COURSE_SUNSET_ROCK,
     RACE_COURSE_NIGHT_HIGHWAY, RACE_COURSE_GRASS_VALLEY,
     RACE_COURSE_DIZZY_LAND, RACE_COURSE_QUICKSAND_VALLEY,
     RACE_COURSE_SILVER_MOUNTAIN, RACE_COURSE_NINJA_LAND,
     -1,
     0 },
    { RACE_COURSE_ROOKIE_MOUNTAIN, RACE_COURSE_BIG_SNOWMAN, RACE_COURSE_SUNSET_ROCK, -1 },
    { RACE_COURSE_ANIMAL_LAND, -1, 0, 0, 0, 0, 0, 0 },
};

u16 gCharacterSelectCourseExitOptionIndex;
CharacterSelectCourseCursorState gCharacterSelectCourseCursorState;
/* During this menu, gRaceCourseIndex is a list cursor, resolved through this
 * table to a course ID on confirmation (e.g. index 0 -> Rookie 9, 1 -> Big Snowman 0). */
CharacterSelectOptionList *gCharacterSelectActiveCourseOptions;

// IDO code generation for this function is sensitive to source line layout.
// clang-format off

// clang-format on

// IDO code generation for this function is sensitive to source line layout.
// clang-format off

// clang-format on

// IDO code generation for this function is sensitive to source line layout.
// clang-format off

// clang-format on

// clang-format off
void initCharacterSelectCourseMenuFromRaceTypeSelect(void) {
    s32 var_v1;
    s32 var_v0_3;
    u8 temp_v1;
    GameSaveData *var_v0;

    gCurrentGameTask->callbackData0 = 0;
    requestMusicSequenceBank(2);
    createCallbackTask((CallbackTaskCallback) initCharacterSelectLimitedCourseList, 0, 0x63);
    gCurrentGameTask->callbackData1 = 0;
    gMenuSelectionConfirmTimer = 0;
    gMenuExitSelection = 0;
    gRacePlayers[0].menuState = 0;
    gMenuInputRepeatTimers[0] = 0;
    gMenuChoicePromptState[0] = 0;
    gMenuFadeAlpha = gCurrentGameTask->callbackData0;
    var_v1 = 0;
    if (gPlayerCount > var_v1) {
        var_v0 = &gGameSaveDataBuffer[0]; do {
            temp_v1 = var_v0->progressionLevel;
            var_v0 += 1;
            if (gHighestUnlockedCourse < temp_v1) {
                gHighestUnlockedCourse = temp_v1;
            }
        } while (var_v0 < &gGameSaveDataBuffer[0] + gPlayerCount);
        var_v1++;
        var_v1--;
    }

    var_v1 = 0;
    gActiveMenuTask = NULL;
    gMenuScratch0.value = 0;
    gMenuScratch1.value = 0;
    setCurrentGameTaskCallback(updateCharacterSelectCourseMenu, 0);
    updateCallbackTasks();

    {
    s16 *activeOptions;
    CharacterSelectCourseUnlockList *courseOptionsByUnlock;

    courseOptionsByUnlock = gCharacterSelectCourseMenuData.courseOptionsByUnlock;
    if (gCourseSelectFromRaceTypeMenu == 1) {
        if (gRaceTypeSelection < 2) {
            gCharacterSelectActiveCourseOptions = (CharacterSelectOptionList *) gCharacterSelectCourseMenuData.shortCourseOptions;
            if ((gRaceCourseIndex.signedValue != RACE_COURSE_ROOKIE_MOUNTAIN) && (gRaceCourseIndex.signedValue != RACE_COURSE_BIG_SNOWMAN) && (gRaceCourseIndex.signedValue != RACE_COURSE_SUNSET_ROCK)) {
                gRaceCourseIndex.signedValue = RACE_COURSE_ROOKIE_MOUNTAIN;
            }
        } else {
            gCharacterSelectActiveCourseOptions = (CharacterSelectOptionList *) gCharacterSelectCourseMenuData.singleCourseOption;
            gRaceCourseIndex.signedValue = RACE_COURSE_ANIMAL_LAND;
        }
    } else {
        gCharacterSelectActiveCourseOptions = (CharacterSelectOptionList *) courseOptionsByUnlock[gHighestUnlockedCourse];
        if (gRaceCourseIndex.signedValue == -1) {
            gRaceCourseIndex.signedValue = RACE_COURSE_ROOKIE_MOUNTAIN;
        }
    }

    activeOptions = *gCharacterSelectActiveCourseOptions;
    {
    s16 *var_v0_2;

    var_v0_2 = activeOptions;
loop_20:
    if (gRaceCourseIndex.signedValue == *var_v0_2) {
        gRaceCourseIndex.signedValue = var_v1;
    } else {
        var_v1 += 1;
        var_v0_2 += 1;
        if (var_v1 != 0xA) {
            goto loop_20;
        }
    }
    }

    gCharacterSelectCourseExitOptionIndex = 0;
    var_v0_3 = 0;
    {
    s16 *var_v1_2;

    var_v1_2 = activeOptions;
loop_24:
    var_v0_3 += 2;
    if (*var_v1_2 != -1) {
        var_v1_2 += 1;
        gCharacterSelectCourseExitOptionIndex += 1;
        if (var_v0_3 != 0x14) {
            goto loop_24;
        }
    }
    }

    gCharacterSelectCourseCursorState.listCursorState = 0;
    gCharacterSelectCourseCursorState.submenuState = 0;
    gCharacterSelectCourseCursorState.previewFrameState = 0;
    gCharacterSelectCourseCursorState.listCursorSpriteIndex = 0;
    gCharacterSelectCourseCursorState.listCursorTimer = 0;
    gCharacterSelectCourseCursorState.submenuTimer = 0;
    }
}
// clang-format on

// clang-format off
// clang-format off
void initCharacterSelectCourseMenuFromRace(void)
{
  s32 sp2C;
  s16 *var_v0_2;
  s16 *var_v1_2;
  s16 *activeOptions;
  s32 var_v1;
  s32 var_v0_3;
  CharacterSelectCourseUnlockList *courseOptionsByUnlock;
  u8 temp_v1;
  GameSaveData *var_v0;
  requestMusicSequenceBank(2);
  resetAllViewports();
  configureViewport(0, 0xA0, 0x78, 0x120, 0xD0, 0x140, 0xF0, 1.333333373f);
  gFramebufferRenderInterval.value = 0;
  LOAD_ASSET(_5A1ED0, 0x21);
  LOAD_ASSET(MENU_FONT_WIDE, 0x22);
  LOAD_ASSET(MENU_FONT_NARROW, 0x23);
  LOAD_ASSET(_59AAA0, 0x24);
  LOAD_ASSET(MENU_LOGO_BACKGROUND, 0x26);
  LOAD_ASSET(SHARED_UI_SPRITES, 0x1F);
  initCallbackTaskScheduler(0);
  createCallbackTask((CallbackTaskCallback) initScrollingMenuBackdropActor, 0, 0x5E);
  if (gRaceSplitscreenMode == 1)
  {
      LOAD_ASSET(_5CCD40, 0x25); \
      createCallbackTask((CallbackTaskCallback)initCharacterSelectLimitedCourseList, 0, 0x63); \
      gCurrentGameTask->callbackData0 = 0; \
  } else { \
      gCurrentGameTask->callbackData0 = 0xFF; \
  } \
  gCurrentGameTask->callbackData1 = 0; \
  gMenuSelectionConfirmTimer = 0; \
  gMenuExitSelection = 0; \
  gMenuFlowState = 0; \
  gRacePlayers[0].menuState = 0; \
  gMenuInputRepeatTimers[0] = 0; \
  gMenuChoicePromptState[0] = 0; \
  gMenuFadeAlpha = gCurrentGameTask->callbackData0; \
  var_v1 = 0; \
  if (gPlayerCount > var_v1) { \
      var_v0 = &gGameSaveDataBuffer[0]; \
      do { \
          temp_v1 = var_v0->progressionLevel; \
          var_v0 += 1; \
          if (gHighestUnlockedCourse < temp_v1) { \
              gHighestUnlockedCourse = temp_v1; \
          } \
      } while (var_v0 < (&gGameSaveDataBuffer[0] + gPlayerCount));
      var_v1 *= 0;
  }
  gActiveMenuTask = 0;
  gMenuScratch0.value = 0;
  gMenuScratch1.value = 0;
  sp2C = var_v1;
  do { } while (0);
  setCurrentGameTaskCallback(updateCharacterSelectCourseMenu, 0);
  var_v1 = sp2C;
  courseOptionsByUnlock = gCharacterSelectCourseMenuData.courseOptionsByUnlock;
  if (gCourseSelectFromRaceTypeMenu == 1)
  {
    if (gRaceTypeSelection < 2)
    {
      gCharacterSelectActiveCourseOptions = (CharacterSelectOptionList *) gCharacterSelectCourseMenuData.shortCourseOptions;
      if (((gRaceCourseIndex.signedValue != RACE_COURSE_ROOKIE_MOUNTAIN) && (gRaceCourseIndex.signedValue != RACE_COURSE_BIG_SNOWMAN)) && (gRaceCourseIndex.signedValue != RACE_COURSE_SUNSET_ROCK))
      {
        gRaceCourseIndex.signedValue = RACE_COURSE_ROOKIE_MOUNTAIN;
      }
    }
    else
    {
      gCharacterSelectActiveCourseOptions = (CharacterSelectOptionList *) gCharacterSelectCourseMenuData.singleCourseOption;
      gRaceCourseIndex.signedValue = RACE_COURSE_ANIMAL_LAND;
    }
  }
  else
  {
    gCharacterSelectActiveCourseOptions = (CharacterSelectOptionList *) courseOptionsByUnlock[gHighestUnlockedCourse];
    if (gRaceCourseIndex.signedValue == (-1))
    {
      gRaceCourseIndex.signedValue = RACE_COURSE_ROOKIE_MOUNTAIN;
    }
  }
  activeOptions = *gCharacterSelectActiveCourseOptions;
  var_v0_2 = activeOptions;
  do
  {
    if (gRaceCourseIndex.signedValue == (*var_v0_2))
    {
      gRaceCourseIndex.signedValue = var_v1;
      break;
    }
    var_v1 += 1;
    var_v0_2 += 1;
  }
  while (var_v1 != 10);
  gCharacterSelectCourseExitOptionIndex = 0;
  var_v0_3 = 0;
  var_v1_2 = activeOptions;
  do
  {
    var_v0_3 += 2;
    if ((*var_v1_2) == (-1))
    {
      break;
    }
    var_v1_2 += 1;
    gCharacterSelectCourseExitOptionIndex += 1;
  }
  while (var_v0_3 != 20);
  gCharacterSelectCourseCursorState.listCursorState = 0;
  gCharacterSelectCourseCursorState.submenuState = 0;
  gCharacterSelectCourseCursorState.previewFrameState = 0;
  gCharacterSelectCourseCursorState.listCursorSpriteIndex = 0;
  gCharacterSelectCourseCursorState.listCursorTimer = 0;
  gCharacterSelectCourseCursorState.submenuTimer = 0;
  updateCallbackTasks();
}
// clang-format on
// clang-format on

// clang-format off
// clang-format off
void initCharacterSelectCourseMenuFromPlayerSelect(void) {
    s32 var_v1;
    s32 sp2C;
    s32 var_v0_3;
    s16 *var_v0_2;
    s16 *var_v1_2;
    s16 *activeOptions;
    CharacterSelectCourseUnlockList *courseOptionsByUnlock;
    u8 temp_v1;
    GameSaveData *var_v0;

    requestMusicSequenceBank(2);
    if (gPlayerCount >= 2) {
        resetAllViewports();
        configureViewport(0, 0xA0, 0x78, 0x120, 0xD0, 0x140, 0xF0, 1.333333373f);
        gFramebufferRenderInterval.value = 0;
        if (gCharacterSelectCourseMenuData.shortCourseOptions) {
        }
        LOAD_ASSET(_5A1ED0, 0x21);
        LOAD_ASSET(MENU_FONT_WIDE, 0x22);
        LOAD_ASSET(MENU_FONT_NARROW, 0x23);
        LOAD_ASSET(_59AAA0, 0x24);
        LOAD_ASSET(MENU_LOGO_BACKGROUND, 0x26);
        LOAD_ASSET(SHARED_UI_SPRITES, 0x1F);
        initCallbackTaskScheduler(0);
        createCallbackTask((CallbackTaskCallback)initScrollingMenuBackdropActor, 0, 0x5E);
        gCurrentGameTask->callbackData0 = 0xFF;
    } else {
        gCurrentGameTask->callbackData0 = 0;
        createCallbackTask((CallbackTaskCallback)initCharacterSelectUnlockedCourseList, 0, 0x63);
    }

    gCurrentGameTask->callbackData1 = 0;
    gMenuSelectionConfirmTimer = 0;
    gMenuExitSelection = 0;
    gMenuFlowState = 0;
    gRacePlayers[0].menuState = 0;
    gMenuInputRepeatTimers[0] = 0;
    gMenuChoicePromptState[0] = 0;
    gMenuFadeAlpha = gCurrentGameTask->callbackData0;
    gActiveMenuTask = 0;
    sp2C = 0;
    gMenuScratch0.value = 0;
    gMenuScratch1.value = 0;
    var_v1 = sp2C;
    if (gPlayerCount > 0) { \
        var_v0 = &gGameSaveDataBuffer[0]; \
        do { \
            temp_v1 = var_v0->progressionLevel; \
            var_v0 += 1; \
            if (gHighestUnlockedCourse < temp_v1) { \
                gHighestUnlockedCourse = temp_v1; \
            } \
        } while (var_v0 < &gGameSaveDataBuffer[0] + gPlayerCount); \
        var_v1++; \
        var_v1--; \
    } \
    setCurrentGameTaskCallback(updateCharacterSelectCourseMenu, 0); \
    var_v1 = sp2C;
    courseOptionsByUnlock = gCharacterSelectCourseMenuData.courseOptionsByUnlock;
    if (gCourseSelectFromRaceTypeMenu == 1) {
        if (gRaceTypeSelection < 2) {
            gCharacterSelectActiveCourseOptions = (CharacterSelectOptionList *) gCharacterSelectCourseMenuData.shortCourseOptions;
            if ((gRaceCourseIndex.signedValue != RACE_COURSE_ROOKIE_MOUNTAIN) && (gRaceCourseIndex.signedValue != RACE_COURSE_BIG_SNOWMAN) && (gRaceCourseIndex.signedValue != RACE_COURSE_SUNSET_ROCK)) {
                gRaceCourseIndex.signedValue = RACE_COURSE_ROOKIE_MOUNTAIN;
            }
        } else {
            gCharacterSelectActiveCourseOptions = (CharacterSelectOptionList *) gCharacterSelectCourseMenuData.singleCourseOption;
            gRaceCourseIndex.signedValue = RACE_COURSE_ANIMAL_LAND;
        }
    } else {
        gCharacterSelectActiveCourseOptions = (CharacterSelectOptionList *) courseOptionsByUnlock[gHighestUnlockedCourse];
        if (gRaceCourseIndex.signedValue == -1) {
            gRaceCourseIndex.signedValue = RACE_COURSE_ROOKIE_MOUNTAIN;
        }
    }

    activeOptions = *gCharacterSelectActiveCourseOptions;
    var_v0_2 = activeOptions;
    do {
        if (gRaceCourseIndex.signedValue == *var_v0_2) {
            gRaceCourseIndex.signedValue = var_v1;
            break;
        }
        var_v1 += 1;
        var_v0_2 += 1;
    } while (var_v1 != 10);

    gCharacterSelectCourseExitOptionIndex = 0;
    var_v0_3 = 0;
    var_v1_2 = activeOptions;
    do {
        var_v0_3 += 2;
        if (*var_v1_2 == -1) {
            break;
        }
        var_v1_2 += 1;
        gCharacterSelectCourseExitOptionIndex += 1;
    } while (var_v0_3 != 20);

    gCharacterSelectCourseCursorState.listCursorState = 0;
    gCharacterSelectCourseCursorState.submenuState = 0;
    gCharacterSelectCourseCursorState.previewFrameState = 0;
    gCharacterSelectCourseCursorState.listCursorSpriteIndex = 0;
    gCharacterSelectCourseCursorState.listCursorTimer = 0;
    gCharacterSelectCourseCursorState.submenuTimer = 0 * 0;
    updateCallbackTasks();
}
// clang-format on
// clang-format on

// clang-format off
void updateCharacterSelectCourseMenu(void) {
    s32 *pressedInputPtr;
    u16 *repeatTimerPtr;
    s32 input;
    s32 heldInput;
    s16 *selectionPtr;
    s32 pressedInput;
    s32 heldInputValue;
    s32 spriteIndex;
    s32 upInput;
    s16 previousSelection;
    u16 repeatTimer;
    s32 selection;

    if (gCurrentGameTask->callbackData0 != 0) {
        gCurrentGameTask->callbackData0 = stepMenuFadeAlpha((s16)gCurrentGameTask->callbackData0, 0x24, 0);
        if (gCurrentGameTask->callbackData0 == 0) {
            createCallbackTask((CallbackTaskCallback)&initCharacterSelectUnlockedCourseList, 0, 0x63);
        }
    } else {
        selectionPtr = &gRaceCourseIndex.signedValue;
        if (gRacePlayers[0].menuState == 0) {
            if (gMenuSelectionConfirmTimer == 0) {
                pressedInputPtr = gPlayerInputPressed;
                repeatTimerPtr = gMenuInputRepeatTimers;
                if (gCharacterSelectCourseCursorState.listCursorState == 1) {
                    for (heldInput = gPlayerInputHeld[0], selection = *selectionPtr;;) {
                        heldInput &= -1;
                        heldInput &= -1;
                        heldInput &= -1;
                        heldInput &= -1;
                        previousSelection = (s16)selection;
                        selection |= 0;
                        selection |= 0;
                        selection |= 0;
                        selection |= 0;
                        selection |= 0;
                        selection |= 0;
                        selection |= 0;
                        selection |= 0;
                        input = heldInput;
                        // clang-format off
                        upInput = input & (STICK_UP | U_JPAD); \
                        if ((upInput == 0) && ((input & (STICK_DOWN | D_JPAD)) == 0)) { \
                            *repeatTimerPtr = 0; \
                        } \
                        pressedInput = *pressedInputPtr; \
                        break; \
                    } \
                    repeatTimer = *repeatTimerPtr; \
                    if ((pressedInput & (STICK_UP | U_JPAD)) || \
                        (((upInput != 0) && (((s32)repeatTimer) >= 0xB)) && ((((s32)repeatTimer) % 3) == 0))) { \
                        if (!repeatTimer) { \
                            repeatTimer += 1; \
                        } \
                        if (selection > 0) { \
                            gRaceCourseIndex.signedValue = selection - 1; \
                            selection = gRaceCourseIndex.signedValue; \
                        } \
                        *repeatTimerPtr = repeatTimer; \
                    } else if ((pressedInput & (STICK_DOWN | D_JPAD)) || \
                               (((*repeatTimerPtr = repeatTimer, input & (STICK_DOWN | D_JPAD)) && \
                                 (*repeatTimerPtr = (upInput = repeatTimer), ((s32)repeatTimer) >= 0xB)) && \
                                (*repeatTimerPtr = repeatTimer, (((s32)repeatTimer) % 3) == 0))) { \
                        *repeatTimerPtr = repeatTimer; \
                        if (repeatTimer == 0) { \
                            *repeatTimerPtr = repeatTimer + 1; \
                        } \
                        if ((*gCharacterSelectActiveCourseOptions)[selection] != (-1)) { \
                            gRaceCourseIndex.signedValue = selection + 1;
                            // clang-format on
                            selection = gRaceCourseIndex.signedValue;
                        }
                    }

                    repeatTimer = *repeatTimerPtr;
                    if (repeatTimer != 0) {
                        repeatTimer++;
                        *repeatTimerPtr =
                            ((u32)(u16)((
                                            (u32)(u16)((
                                                           (u32)(u16)((
                                                                          (u32)(u16)(((u32)(u16)(((u32)(u16)(((u32)(u16)((
                                                                                                                             (u32)(u16)((
                                                                                                                                            (u32)(u16)(((u32)(u16)(((u32)(u16)(((u32)(u16)(((u32)(u16)(((u32)(u16)(((u32)(u16)(((u32)(u16)(((u32)(u16)(((u32)(u16)(((u32)(u16)(repeatTimer & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) &
                                                                                                                                                                                           0xFFFF) &
                                                                                                                                                                                0xFFFF) &
                                                                                                                                                                               0xFFFF) &
                                                                                                                                                                    0xFFFF) &
                                                                                                                                                                   0xFFFF) &
                                                                                                                                                        0xFFFF) &
                                                                                                                                                       0xFFFF) &
                                                                                                                                            0xFFFF
                                                                                                                                        ) &
                                                                                                                                        0xFFFF) &
                                                                                                                             0xFFFF
                                                                                                                         ) &
                                                                                                                         0xFFFF) &
                                                                                                              0xFFFF) &
                                                                                                             0xFFFF) &
                                                                                                  0xFFFF) &
                                                                                                 0xFFFF) &
                                                                                      0xFFFF) &
                                                                                     0xFFFF) &
                                                                          0xFFFF
                                                                      ) &
                                                                      0xFFFF) &
                                                           0xFFFF
                                                       ) &
                                                       0xFFFF) &
                                            0xFFFF
                                        ) &
                                        0xFFFF) &
                             0xFFFF);
                        if (repeatTimer == 0xFFFF) {
                            repeatTimer = (repeatTimer & 0) + 0xC;
                            *repeatTimerPtr = repeatTimer;
                        }
                    }

                    if (previousSelection != selection) {
                        enqueueSoundEffect(SFX_MENU_CURSOR, SFX_PRIORITY_NORMAL);
                    }

                    input = *pressedInputPtr;
                    spriteIndex = 0x100;
                    if ((((((((((input & START_BUTTON) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) &
                           0xFFFFu) &
                          0xFFFFu) ||
                         (input & A_BUTTON)) &&
                        (gMenuFlowState == (gCharacterSelectCourseExitOptionIndex + 1))) {
                        enqueueSoundEffect(SFX_MENU_ACCEPT, SFX_PRIORITY_NORMAL);
                        if ((*gCharacterSelectActiveCourseOptions)[gRaceCourseIndex.signedValue] != -1) {
                            gMenuSelectionConfirmTimer = 1;
                            gCharacterSelectCourseCursorState.listCursorState = 2;
                            gCharacterSelectCourseCursorState.listCursorSpriteIndex = spriteIndex;
                        } else {
                            gCharacterSelectCourseCursorState.listCursorState = 2;
                            gCharacterSelectCourseCursorState.listCursorSpriteIndex = spriteIndex;
                            gRacePlayers[0].menuState = 7;
                            setCurrentGameTaskCallback(&handleCharacterSelectCourseSelection, 0);
                            requestMusicSequenceStop(8);
                        }
                    } else if ((input & B_BUTTON) && (gMenuFlowState == (gCharacterSelectCourseExitOptionIndex + 1))) {
                        enqueueSoundEffect(SFX_MENU_ACCEPT, SFX_PRIORITY_NORMAL);
                        gCharacterSelectCourseCursorState.listCursorState = 2;
                        gCharacterSelectCourseCursorState.listCursorSpriteIndex = spriteIndex;
                        gRacePlayers[0].menuState = 7;
                        setCurrentGameTaskCallback(&handleCharacterSelectCourseSelection, 0);
                        requestMusicSequenceStop(8);
                    }
                }
            } else {
                gMenuSelectionConfirmTimer++;
            }

            if (gMenuSelectionConfirmTimer == 8) {
                if ((*gCharacterSelectActiveCourseOptions)[gRaceCourseIndex.signedValue] == -1) {
                    gRacePlayers[0].menuState = 2;
                    setCurrentGameTaskCallback(&handleCharacterSelectCourseSelection, 0);
                    requestMusicSequenceStop(8);
                } else {
                    gRacePlayers[0].menuState = 1;
                }
            }
        }

        if (gCharacterSelectCourseCursorState.submenuState >= 2) {
            setCurrentGameTaskCallback(&updateCharacterSelectCourseSubmenu, 0);
        }
    }

    gMenuFlowState = 0;
    updateCallbackTasks();
}
// clang-format on

// clang-format off
void updateCharacterSelectCourseSubmenu(void) {
    u8 *menuState;
    s32 pressedInput;
    int state;

    state = gRacePlayers[0].menuState;
    menuState = &gRacePlayers[0].menuState;
    if (state < 3) {
        switch (gCharacterSelectCourseCursorState.submenuState) {
            case 2:
                pressedInput = gPlayerInputPressed[0];
                if (pressedInput & B_BUTTON) {
                    gRacePlayers[0].menuState = 3;
                    enqueueSoundEffect(SFX_MENU_ACCEPT, SFX_PRIORITY_NORMAL);
                } else if ((pressedInput & A_BUTTON) || (pressedInput & START_BUTTON)) {
                    enqueueSoundEffect(SFX_MENU_ACCEPT, SFX_PRIORITY_NORMAL);
                    gMenuChoicePromptState[0] = 1;
                    gCharacterSelectCourseCursorState.submenuState = 3;
                    createCallbackTask((CallbackTaskCallback)initCharacterSelectCourseConfirmCursor, 0, 0x61);
                }
                break;
            case 3:
                if (gMenuChoicePromptState[0] >= 3) {
                    pressedInput = gPlayerInputPressed[0];
                    if ((pressedInput & (STICK_UP | U_JPAD)) && (gMenuChoicePromptState[0] != 3)) {
                        gMenuChoicePromptState[0]--;
                        enqueueSoundEffect(SFX_MENU_CURSOR, SFX_PRIORITY_NORMAL);
                        pressedInput = gPlayerInputPressed[0];
                    } else if ((pressedInput & (STICK_DOWN | D_JPAD)) && (gMenuChoicePromptState[0] != 4)) {
                        gMenuChoicePromptState[0]++;
                        enqueueSoundEffect(SFX_MENU_CURSOR, SFX_PRIORITY_NORMAL);
                        pressedInput = gPlayerInputPressed[0];
                    }

                    if ((pressedInput & A_BUTTON) || (pressedInput & START_BUTTON)) {
                        enqueueSoundEffect(SFX_CONFIRM, SFX_PRIORITY_NORMAL);
                        gMenuChoicePromptState[0] += 2;
                        gCharacterSelectCourseCursorState.submenuState = 4;
                    } else if (pressedInput & B_BUTTON) {
                        enqueueSoundEffect(SFX_MENU_ACCEPT, SFX_PRIORITY_NORMAL);
                        gMenuChoicePromptState[0] = 6;
                        gCharacterSelectCourseCursorState.submenuState = 4;
                    }
                }
                break;
            case 4:
                if (gCharacterSelectCourseCursorState.submenuTimer == 4) {
                    if (gMenuChoicePromptState[0] == 6) {
                        gRacePlayers[0].menuState = 3;
                    } else {
                        gRacePlayers[0].menuState = 7;
                    }
                    gMenuChoicePromptState[0] = 0;
                }
                break;
        }
    } else {
        if (state == 6) {
            gRacePlayers[0].menuState = 0;
            gMenuSelectionConfirmTimer = 0;
            setCurrentGameTaskCallback(updateCharacterSelectCourseMenu, 0);
            gCharacterSelectCourseCursorState.listCursorState = 1;
            gCharacterSelectCourseCursorState.listCursorSpriteIndex = 0x100;
            gCharacterSelectCourseCursorState.listCursorTimer = 0;
            state = *menuState;
        }
        if (state == 8) {
            setCurrentGameTaskCallback(fadeOutCharacterSelectCourseMenu, 0);
        }
    }
    updateCallbackTasks();
}
// clang-format on

// clang-format off
void handleCharacterSelectCourseSelection(void) {
    if (gRacePlayers[0].menuState == 8) {
        if (gPlayerCount >= 2) {
            setCurrentGameTaskCallback(&fadeOutCharacterSelectCourseMenu, 0);
            gMenuFlowState = 1;
            gMenuExitSelection = 1;
        } else {
            if (gCourseSelectFromRaceTypeMenu == 0) {
                setCurrentGameTaskCallback(&returnToRaceSplitscreenSelectMenu, 0);
            } else {
                setCurrentGameTaskCallback(&returnToRaceTypeSelectMenu, 0);
            }
            gRaceCourseIndex.signedValue = (*gCharacterSelectActiveCourseOptions)[gRaceCourseIndex.signedValue];
            gMenuFlowState = 0;
        }
    }
    updateCallbackTasks();
}
// clang-format on

// clang-format off
void fadeOutCharacterSelectCourseMenu(void) {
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
            gRaceCourseIndex.signedValue = (*gCharacterSelectActiveCourseOptions)[gRaceCourseIndex.signedValue];
            resumeGameTask(2);
            removeGameTask(4);
        }
    }
}
// clang-format on
