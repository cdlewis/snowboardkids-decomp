/* PAL copy: regional C and remaining PAL assembly. */
#include "game/race/race_state.h"
#include "common.h"
#include "assets.h"
#include "game/engine/relocatable_heap.h"
#include "game/engine/asset_manager.h"
#include "game/race/scene/race_scene_setup.h"
#include "game/engine/callback_task_scheduler.h"
#include "game/engine/system_runtime.h"
#include "game/race/motion/race_motion.h"
#include "game/race/course/race_course_effects.h"
#include "game/race/effects/race_intro_effects.h"
#include "game/race/effects/race_visual_effects.h"
#include "game/race/course/race_course_props_and_pickups.h"
#include "game/race/ui/race_ui_effects.h"
#include "game/race/player/race_player_input.h"
#include "game/race/flow/race_flow.h"

CharacterRomAssetRangeTable gCharacterRawAssetRanges = {
    {
     (u8 *)&SLASH_GRAPHICS_ROM_START,
     (u8 *)&SLASH_GRAPHICS_ROM_END,
     (u8 *)&WENDY_GRAPHICS_ROM_START,
     (u8 *)&WENDY_GRAPHICS_ROM_END,
     (u8 *)&JAM_GRAPHICS_ROM_START,
     (u8 *)&JAM_GRAPHICS_ROM_END,
     (u8 *)&LINDA_GRAPHICS_ROM_START,
     (u8 *)&LINDA_GRAPHICS_ROM_END,
     (u8 *)&TOMMY_GRAPHICS_ROM_START,
     (u8 *)&TOMMY_GRAPHICS_ROM_END,
     (u8 *)&NINJA_GRAPHICS_ROM_START,
     (u8 *)&NINJA_GRAPHICS_ROM_END,
     }
};

CharacterRomAssetRangeTable gCharacterTextureAssetRanges = {
    {
     (u8 *)&SLASH_MODEL_RESOURCES_ROM_START,
     (u8 *)&SLASH_MODEL_RESOURCES_ROM_END,
     (u8 *)&WENDY_MODEL_RESOURCES_ROM_START,
     (u8 *)&WENDY_MODEL_RESOURCES_ROM_END,
     (u8 *)&JAM_MODEL_RESOURCES_ROM_START,
     (u8 *)&JAM_MODEL_RESOURCES_ROM_END,
     (u8 *)&LINDA_MODEL_RESOURCES_ROM_START,
     (u8 *)&LINDA_MODEL_RESOURCES_ROM_END,
     (u8 *)&TOMMY_MODEL_RESOURCES_ROM_START,
     (u8 *)&TOMMY_MODEL_RESOURCES_ROM_END,
     (u8 *)&NINJA_MODEL_RESOURCES_ROM_START,
     (u8 *)&NINJA_MODEL_RESOURCES_ROM_END,
     }
};

CharacterRomAssetRangeTable gCharacterModelAssetRanges = {
    {
     (u8 *)&SLASH_RACE_ANIMATIONS_ROM_START,
     (u8 *)&SLASH_RACE_ANIMATIONS_ROM_END,
     (u8 *)&WENDY_RACE_ANIMATIONS_ROM_START,
     (u8 *)&WENDY_RACE_ANIMATIONS_ROM_END,
     (u8 *)&JAM_RACE_ANIMATIONS_ROM_START,
     (u8 *)&JAM_RACE_ANIMATIONS_ROM_END,
     (u8 *)&LINDA_RACE_ANIMATIONS_ROM_START,
     (u8 *)&LINDA_RACE_ANIMATIONS_ROM_END,
     (u8 *)&TOMMY_RACE_ANIMATIONS_ROM_START,
     (u8 *)&TOMMY_RACE_ANIMATIONS_ROM_END,
     (u8 *)&NINJA_RACE_ANIMATIONS_ROM_START,
     (u8 *)&NINJA_RACE_ANIMATIONS_ROM_END,
     }
};

void loadRaceCourseAssets(void) {
    s32 size;

    switch (gRaceCourseIndex.unsignedValue) {
        case RACE_COURSE_BIG_SNOWMAN:
            size = ASSET_SIZE(BIG_SNOWMAN_COURSE_GRAPHICS_BUNDLE);
            gAssetHandles[0x8] = allocRelocatableHeapBlock(size);
            lockRelocatableHeapBlock(gAssetHandles[0x8]);
            DMA_ASSET(BIG_SNOWMAN_COURSE_GRAPHICS_BUNDLE, getRelocatableHeapBlockBase(gAssetHandles[0x8]), size);
            LOAD_ASSET(BIG_SNOWMAN_COURSE_MODEL_RESOURCES, 9);
            LOAD_ASSET(BIG_SNOWMAN_COURSE_SURFACE_DATA, 0x1B);
            initRaceCourseSurfaceData();
            LOAD_ASSET(BIG_SNOWMAN_COURSE_SPRITES, 0x1D);
            break;
        case RACE_COURSE_SUNSET_ROCK:
            size = ASSET_SIZE(SUNSET_ROCK_COURSE_GRAPHICS_BUNDLE);
            gAssetHandles[0x8] = allocRelocatableHeapBlock(size);
            lockRelocatableHeapBlock(gAssetHandles[0x8]);
            DMA_ASSET(SUNSET_ROCK_COURSE_GRAPHICS_BUNDLE, getRelocatableHeapBlockBase(gAssetHandles[0x8]), size);
            LOAD_ASSET(SUNSET_ROCK_COURSE_MODEL_RESOURCES, 9);
            LOAD_ASSET(SUNSET_ROCK_COURSE_SURFACE_DATA, 0x1B);
            initRaceCourseSurfaceData();
            LOAD_ASSET(SUNSET_ROCK_COURSE_SPRITES, 0x1D);
            break;
        case RACE_COURSE_NIGHT_HIGHWAY:
            size = ASSET_SIZE(NIGHT_HIGHWAY_COURSE_GRAPHICS_BUNDLE);
            gAssetHandles[0x8] = allocRelocatableHeapBlock(size);
            lockRelocatableHeapBlock(gAssetHandles[0x8]);
            DMA_ASSET(NIGHT_HIGHWAY_COURSE_GRAPHICS_BUNDLE, getRelocatableHeapBlockBase(gAssetHandles[0x8]), size);
            LOAD_ASSET(NIGHT_HIGHWAY_COURSE_MODEL_RESOURCES, 9);
            LOAD_ASSET(NIGHT_HIGHWAY_COURSE_SURFACE_DATA, 0x1B);
            initRaceCourseSurfaceData();
            LOAD_ASSET(NIGHT_HIGHWAY_COURSE_SPRITES, 0x1D);
            break;
        case RACE_COURSE_GRASS_VALLEY:
            size = ASSET_SIZE(GRASS_VALLEY_COURSE_GRAPHICS_BUNDLE);
            gAssetHandles[0x8] = allocRelocatableHeapBlock(size);
            lockRelocatableHeapBlock(gAssetHandles[0x8]);
            DMA_ASSET(GRASS_VALLEY_COURSE_GRAPHICS_BUNDLE, getRelocatableHeapBlockBase(gAssetHandles[0x8]), size);
            LOAD_ASSET(GRASS_VALLEY_COURSE_MODEL_RESOURCES, 9);
            LOAD_ASSET(GRASS_VALLEY_COURSE_SURFACE_DATA, 0x1B);
            initRaceCourseSurfaceData();
            LOAD_ASSET(GRASS_VALLEY_COURSE_SPRITES, 0x1D);
            break;
        case RACE_COURSE_DIZZY_LAND:
            size = ASSET_SIZE(DIZZY_LAND_COURSE_GRAPHICS_BUNDLE);
            gAssetHandles[0x8] = allocRelocatableHeapBlock(size);
            lockRelocatableHeapBlock(gAssetHandles[0x8]);
            DMA_ASSET(DIZZY_LAND_COURSE_GRAPHICS_BUNDLE, getRelocatableHeapBlockBase(gAssetHandles[0x8]), size);
            LOAD_ASSET(DIZZY_LAND_COURSE_MODEL_RESOURCES, 9);
            LOAD_ASSET(DIZZY_LAND_COURSE_SURFACE_DATA, 0x1B);
            initRaceCourseSurfaceData();
            LOAD_ASSET(DIZZY_LAND_COURSE_SPRITES, 0x1D);
            break;
        case RACE_COURSE_QUICKSAND_VALLEY:
            size = ASSET_SIZE(QUICKSAND_VALLEY_COURSE_GRAPHICS_BUNDLE);
            gAssetHandles[0x8] = allocRelocatableHeapBlock(size);
            lockRelocatableHeapBlock(gAssetHandles[0x8]);
            DMA_ASSET(QUICKSAND_VALLEY_COURSE_GRAPHICS_BUNDLE, getRelocatableHeapBlockBase(gAssetHandles[0x8]), size);
            LOAD_ASSET(QUICKSAND_VALLEY_COURSE_MODEL_RESOURCES, 9);
            LOAD_ASSET(QUICKSAND_VALLEY_COURSE_SURFACE_DATA, 0x1B);
            initRaceCourseSurfaceData();
            LOAD_ASSET(QUICKSAND_VALLEY_COURSE_SPRITES, 0x1D);
            break;
        case RACE_COURSE_SILVER_MOUNTAIN:
            size = ASSET_SIZE(SILVER_MOUNTAIN_COURSE_GRAPHICS_BUNDLE);
            gAssetHandles[0x8] = allocRelocatableHeapBlock(size);
            lockRelocatableHeapBlock(gAssetHandles[0x8]);
            DMA_ASSET(SILVER_MOUNTAIN_COURSE_GRAPHICS_BUNDLE, getRelocatableHeapBlockBase(gAssetHandles[0x8]), size);
            LOAD_ASSET(SILVER_MOUNTAIN_COURSE_MODEL_RESOURCES, 9);
            LOAD_ASSET(SILVER_MOUNTAIN_COURSE_SURFACE_DATA, 0x1B);
            initRaceCourseSurfaceData();
            LOAD_ASSET(SILVER_MOUNTAIN_COURSE_SPRITES, 0x1D);
            break;
        case RACE_COURSE_ANIMAL_LAND:
            size = ASSET_SIZE(ANIMAL_LAND_COURSE_GRAPHICS_BUNDLE);
            gAssetHandles[0x8] = allocRelocatableHeapBlock(size);
            lockRelocatableHeapBlock(gAssetHandles[0x8]);
            DMA_ASSET(ANIMAL_LAND_COURSE_GRAPHICS_BUNDLE, getRelocatableHeapBlockBase(gAssetHandles[0x8]), size);
            LOAD_ASSET(ANIMAL_LAND_COURSE_MODEL_RESOURCES, 9);
            LOAD_ASSET(ANIMAL_LAND_COURSE_SURFACE_DATA, 0x1B);
            initRaceCourseSurfaceData();
            break;
        case RACE_COURSE_NINJA_LAND:
            size = ASSET_SIZE(NINJA_LAND_COURSE_GRAPHICS_BUNDLE);
            gAssetHandles[0x8] = allocRelocatableHeapBlock(size);
            lockRelocatableHeapBlock(gAssetHandles[0x8]);
            DMA_ASSET(NINJA_LAND_COURSE_GRAPHICS_BUNDLE, getRelocatableHeapBlockBase(gAssetHandles[0x8]), size);
            LOAD_ASSET(NINJA_LAND_COURSE_MODEL_RESOURCES, 9);
            LOAD_ASSET(NINJA_LAND_COURSE_SURFACE_DATA, 0x1B);
            initRaceCourseSurfaceData();
            LOAD_ASSET(NINJA_LAND_COURSE_SPRITES, 0x1D);
            break;
        case RACE_COURSE_ROOKIE_MOUNTAIN:
            size = ASSET_SIZE(ROOKIE_MOUNTAIN_COURSE_GRAPHICS_BUNDLE);
            gAssetHandles[0x8] = allocRelocatableHeapBlock(size);
            lockRelocatableHeapBlock(gAssetHandles[0x8]);
            DMA_ASSET(ROOKIE_MOUNTAIN_COURSE_GRAPHICS_BUNDLE, getRelocatableHeapBlockBase(gAssetHandles[0x8]), size);
            LOAD_ASSET(ROOKIE_MOUNTAIN_COURSE_MODEL_RESOURCES, 9);
            LOAD_ASSET(ROOKIE_MOUNTAIN_COURSE_SURFACE_DATA, 0x1B);
            initRaceCourseSurfaceData();
            LOAD_ASSET(ROOKIE_MOUNTAIN_COURSE_SPRITES, 0x1D);
            break;
    }

    size = ASSET_SIZE(SHARED_RACE_GRAPHICS_BUNDLE);
    gAssetHandles[10] = allocRelocatableHeapBlock(size);
    lockRelocatableHeapBlock(gAssetHandles[10]);
    DMA_ASSET(SHARED_RACE_GRAPHICS_BUNDLE, getRelocatableHeapBlockBase(gAssetHandles[0xA]), size);
    LOAD_ASSET(SHARED_RACE_MODEL_RESOURCES, 0xB);
    LOAD_ASSET(RACE_EFFECT_SPRITES, 0x1C);
    LOAD_ASSET(_5DAF30, 0x2A);
}

void loadRaceCharacterAssets(void) {
    RacePlayer *player;
    s32 modelCharacterId;
    void *heapBase;
    u8 **textureRanges;
    u8 **modelRanges;
    u8 **rawRanges;
    s16 *assetHandles;
    s32 i;
    s32 rawCharacterId;
    s32 textureCharacterId;
    s32 size;

    size = ASSET_SIZE(SNOWBOARD_MODELS);
    gAssetHandles[0xC] = allocRelocatableHeapBlock(size);
    DMA_ASSET(SNOWBOARD_MODELS, getRelocatableHeapBlockBase(gAssetHandles[0xC]), size);
    LOAD_ASSET(SNOWBOARD_TEXTURES, 0xD);

    rawRanges = gCharacterRawAssetRanges.romBoundAddresses;
    textureRanges = gCharacterTextureAssetRanges.romBoundAddresses;
    modelRanges = gCharacterModelAssetRanges.romBoundAddresses;
    for (player = gRacePlayers, i = 0; i != RACE_PLAYER_COUNT; i++, player++) {
        assetHandles = &gAssetHandles[i];
        if (player->isActive != 0) {
            rawCharacterId = player->characterId & 0xFFFF;
            size = rawRanges[rawCharacterId * ROM_ASSET_RANGE_BOUND_COUNT + ROM_ASSET_RANGE_END] -
                   rawRanges[rawCharacterId * ROM_ASSET_RANGE_BOUND_COUNT + ROM_ASSET_RANGE_START];
            assetHandles[0xE] = allocRelocatableHeapBlock(size);
            heapBase = getRelocatableHeapBlockBase(assetHandles[0xE]);
            dmaReadRom(
                (u32)rawRanges[player->characterId * ROM_ASSET_RANGE_BOUND_COUNT + ROM_ASSET_RANGE_START],
                heapBase,
                size
            );
            textureCharacterId = player->characterId & 0xFFFF;
            loadCompressedRomAsset(
                textureRanges[textureCharacterId * ROM_ASSET_RANGE_BOUND_COUNT + ROM_ASSET_RANGE_START],
                textureRanges[textureCharacterId * ROM_ASSET_RANGE_BOUND_COUNT + ROM_ASSET_RANGE_END],
                i + 0x12
            );
            modelCharacterId = player->characterId & 0xFFFF;
            loadCompressedRomAsset(
                modelRanges[modelCharacterId * ROM_ASSET_RANGE_BOUND_COUNT + ROM_ASSET_RANGE_START],
                modelRanges[modelCharacterId * ROM_ASSET_RANGE_BOUND_COUNT + ROM_ASSET_RANGE_END],
                i + 0x16
            );
        }
    }

    LOAD_ASSET(RACE_ITEM_SPRITES, 0x1E);
}

void initRaceCourseSceneTasks(void) {
    s32 sp2C;
    s32 sp28;

    sp28 = (sp2C = 1);
    if (gPlayerCount != 1) {
        if (gRaceCourseModelEffectsDisabled != 0) {
            sp28 = 0;
        }
        if (gRaceCourseOverlayEffectsDisabled != 0) {
            sp2C = 0;
        }
    }
    switch (gRaceCourseIndex.unsignedValue) {
        case RACE_COURSE_BIG_SNOWMAN:
            createCallbackTask((CallbackTaskCallback)&initRaceCourseModelRenderTask, 0, 0x64);
            createCallbackTask((CallbackTaskCallback)&initRaceCourseSceneryObjects, 0, 0x64);
            createCallbackTask((CallbackTaskCallback)&initCourseGateObject, 0, 0x64);
            createCallbackTaskWithUserId((CallbackTaskCallback)&initRaceCourseRankModel, 0, 0x64, 0);
            createCallbackTaskWithUserId((CallbackTaskCallback)&initRaceCourseRankModel, 0, 0x64, 1);
            createCallbackTaskWithUserId(
                (CallbackTaskCallback)&initCourseWaterLayer,
                0,
                0x64,
                COURSE_WATER_LAYER_BIG_SNOWMAN
            );
            if ((gRaceSplitscreenMode == 0) && (gRaceDemoPlaybackEnabled == 0) && (gTrainingCourseLesson == 0) &&
                (gMainMenuModeSelection == 0)) {
                if (sp2C != 0) {
                    createCallbackTask((CallbackTaskCallback)&initCourseCollectibleSprites, 0, 0x64);
                }
                if (sp28 != 0) {
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 1);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 2);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 3);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 4);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 5);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x3F);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x4E);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x4F);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x50);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x51);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x52);
                }
            }
            if (gRaceSplitscreenMode == 1) {
                if (gRaceTypeSelection == 0) {
                    createCallbackTask((CallbackTaskCallback)&initRaceCourseCoinMarkers, 0, 0x64);
                }
                if (gRaceTypeSelection == 1) {
                    createCallbackTask((CallbackTaskCallback)&initRaceScoreAttackRings, 0, 1);
                }
            }
            if (gRaceSplitscreenMode == 1) {
                if (gRaceTypeSelection != 1) {
                    goto block_24;
                }
            } else {
            block_24:
                createCallbackTask((CallbackTaskCallback)&initCourseTextureMarkers, 0, 0x64);
            }
            setBootFadeColor(0x80U, 0xC0U, 0xFFU);
            break;
        case RACE_COURSE_SUNSET_ROCK:
            createCallbackTask((CallbackTaskCallback)&initRaceCourseModelRenderTask, 0, 0x64);
            createCallbackTask((CallbackTaskCallback)&initCourseTextureMarkers, 0, 0x64);
            spawnPatrolPenguin(0x17, 0xF682AF46, 0xEB74F202, 0xF82BAF46, 0xEA17F202);
            spawnPatrolPenguin(0x17, 0xF7062F46, 0xE897F202, 0xF5C82F46, 0xEA58F202);
            spawnPatrolPenguin(0x17, 0xF45B2F46, 0xE876F202, 0xF6502F46, 0xE7927202);
            spawnPatrolPenguin(0x17, 0xF53F2F46, 0xE5987202, 0xF2E4AF46, 0xE61F7202);
            spawnPatrolPenguin(0x17, 0xF2BDAF46, 0xE548F202, 0xF3AE2F46, 0xE3AF7202);
            spawnPatrolPenguin(0x17, 0xF25E41BF, 0xE5FB38EE, 0xF3169B57, 0xE56EEC94);
            spawnPatrolPenguin(0x17, 0xF50D1255, 0xE7032BEC, 0xF2E89861, 0xE70079E8);
            spawnPatrolPenguin(0x17, 0xF3EFF851, 0xE8BCCFE0, 0xF5650CCB, 0xE9A4FC34);
            spawnPatrolPenguin(0x17, 0xF6BEB9D1, 0xEA69C4DE, 0xF6F1B095, 0xEBF8B05E);
            createCallbackTask((CallbackTaskCallback)&initRaceCourseSceneryObjects, 0, 0x64);
            createCallbackTaskWithUserId(
                (CallbackTaskCallback)&initRaceCourseScrollingTexture,
                0,
                0x64,
                RACE_COURSE_SCROLLING_TEXTURE_SUNSET_ROCK_0
            );
            createCallbackTaskWithUserId(
                (CallbackTaskCallback)&initRaceCourseScrollingTexture,
                0,
                0x64,
                RACE_COURSE_SCROLLING_TEXTURE_SUNSET_ROCK_1
            );
            createCallbackTaskWithUserId((CallbackTaskCallback)&initCourseTriggerVolume, 0, 0x64, 0);
            createCallbackTaskWithUserId((CallbackTaskCallback)&initRaceCoursePropModels, 0, 0x64, 0);
            createCallbackTask((CallbackTaskCallback)&initCourseGateObject, 0, 0x64);
            createCallbackTaskWithUserId((CallbackTaskCallback)&updateFallingRockSpawner, 0, 0x64, 0);
            createCallbackTaskWithUserId((CallbackTaskCallback)&updateFallingRockSpawner, 0, 0x64, 1);
            createCallbackTaskWithUserId((CallbackTaskCallback)&initRaceCourseRankModel, 0, 0x64, 1);
            if ((gRaceSplitscreenMode == 0) && (gMainMenuModeSelection == 0)) {
                if (sp2C != 0) {
                    createCallbackTask((CallbackTaskCallback)&initCourseCollectibleSprites, 0, 0x64);
                }
                if (sp28 != 0) {
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 6);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 7);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 8);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 9);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0xA);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0xB);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0xC);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0xD);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x53);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x54);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x55);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x56);
                }
                spawnRaceUiThrownTrailObstacle(0x59, (void *)0x2290CDA1, (void *)0xC5F82815, 0xAF0);
            }
            if (gRaceSplitscreenMode == 1) {
                if (gRaceTypeSelection == 0) {
                    createCallbackTask((CallbackTaskCallback)&initRaceCourseCoinMarkers, 0, 0x64);
                }
                if (gRaceTypeSelection == 1) {
                    createCallbackTask((CallbackTaskCallback)&initRaceScoreAttackRings, 0, 1);
                }
            }
            setBootFadeColor(0xFFU, 0x80U, 0U);
            break;
        case RACE_COURSE_NIGHT_HIGHWAY:
            createCallbackTask((CallbackTaskCallback)&initRaceCourseModelRenderTask, 0, 0x64);
            createCallbackTask((CallbackTaskCallback)&initRaceCourseSceneryObjects, 0, 0x64);
            createCallbackTask((CallbackTaskCallback)&initCourseGateObject, 0, 0x64);
            createCallbackTaskWithUserId(
                (CallbackTaskCallback)&initRaceCourseScrollingTexture,
                0,
                0x64,
                RACE_COURSE_SCROLLING_TEXTURE_NIGHT_HIGHWAY
            );
            createCallbackTaskWithUserId((CallbackTaskCallback)&initCourseStartFinishSprite, 0, 0x64, 0);
            createCallbackTaskWithUserId((CallbackTaskCallback)&initCourseStartFinishSprite, 0, 0x64, 1);
            if ((gRaceSplitscreenMode == 0) && (gMainMenuModeSelection == 0)) {
                if (sp2C != 0) {
                    createCallbackTask((CallbackTaskCallback)&initCourseCollectibleSprites, 0, 0x64);
                }
                if (sp28 != 0) {
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0xE);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0xF);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x10);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x11);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x12);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x13);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x14);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x42);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x57);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x58);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x59);
                }
            }
            setBootFadeColor(0U, 0U, 0x32U);
            break;
        case RACE_COURSE_GRASS_VALLEY:
            createCallbackTask((CallbackTaskCallback)&initRaceCourseModelRenderTask, 0, 0x64);
            createCallbackTask((CallbackTaskCallback)&initRaceCourseSceneryObjects, 0, 0x64);
            createCallbackTask((CallbackTaskCallback)&initCourseGateObject, 0, 0x64);
            createCallbackTaskWithUserId(
                (CallbackTaskCallback)&initCourseWaterLayer,
                0,
                0x64,
                COURSE_WATER_LAYER_GRASS_VALLEY_WINDING_STREAM
            );
            createCallbackTaskWithUserId(
                (CallbackTaskCallback)&initCourseWaterLayer,
                0,
                0x64,
                COURSE_WATER_LAYER_GRASS_VALLEY_BRIDGE_RIVER
            );
            createCallbackTaskWithUserId((CallbackTaskCallback)&initRaceCourseRankModel, 0, 0x64, 1);
            createCallbackTask((CallbackTaskCallback)&initRaceIntroModelMeshes, 0, 0x64);
            if ((gRaceSplitscreenMode == 0) && (gMainMenuModeSelection == 0)) {
                if (sp2C != 0) {
                    createCallbackTask((CallbackTaskCallback)&initCourseCollectibleSprites, 0, 0x64);
                }
                if (sp28 != 0) {
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x15);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x16);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x17);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x18);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x19);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x1A);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x1B);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x1C);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x1D);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x43);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x44);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x45);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x5A);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x5B);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x5C);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x5D);
                }
            }
            if (gPlayerCount == 1) {
                createCallbackTask((CallbackTaskCallback)&initRaceIntroFlyoverActor, 0, 0x64);
            }
            setBootFadeColor(0x82U, 0xAFU, 0xFFU);
            break;
        case RACE_COURSE_DIZZY_LAND:
            createCallbackTask((CallbackTaskCallback)&initRaceCourseModelRenderTask, 0, 0x64);
            createCallbackTask((CallbackTaskCallback)&initRaceCourseSceneryObjects, 0, 0x64);
            createCallbackTask((CallbackTaskCallback)&initCourseGateObject, 0, 0x64);
            createCallbackTaskWithUserId((CallbackTaskCallback)&initDizzyLandCarousel, 0, 0x64, 0);
            createCallbackTaskWithUserId((CallbackTaskCallback)&initDizzyLandFerrisWheel, 0, 0x64, 0);
            createCallbackTaskWithUserId((CallbackTaskCallback)&initDizzyLandSpinningCabinRide, 0, 0x64, 0);
            createCallbackTaskWithUserId(
                (CallbackTaskCallback)&initRaceCourseScrollingTexture,
                0,
                0x64,
                RACE_COURSE_SCROLLING_TEXTURE_DIZZY_LAND_0
            );
            createCallbackTaskWithUserId(
                (CallbackTaskCallback)&initRaceCourseScrollingTexture,
                0,
                0x64,
                RACE_COURSE_SCROLLING_TEXTURE_DIZZY_LAND_1
            );
            createCallbackTaskWithUserId((CallbackTaskCallback)&initRaceCourseRankModel, 0, 0x64, 1);
            if ((gRaceSplitscreenMode == 0) && (gMainMenuModeSelection == 0)) {
                if (sp2C != 0) {
                    createCallbackTask((CallbackTaskCallback)&initCourseCollectibleSprites, 0, 0x64);
                }
                if (sp28 != 0) {
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x1E);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x1F);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x20);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x21);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x22);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x23);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x24);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x25);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x26);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x5E);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x5F);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x60);
                }
            }
            createCallbackTaskWithUserId((CallbackTaskCallback)&initDizzyLandTeacupBumper, 0, 0x64, 0);
            createCallbackTaskWithUserId((CallbackTaskCallback)&initDizzyLandTeacupBumper, 0, 0x64, 1);
            createCallbackTaskWithUserId((CallbackTaskCallback)&initDizzyLandTeacupBumper, 0, 0x64, 2);
            createCallbackTaskWithUserId((CallbackTaskCallback)&initDizzyLandTeacupBumper, 0, 0x64, 3);
            createCallbackTaskWithUserId((CallbackTaskCallback)&initDizzyLandTeacupBumper, 0, 0x64, 4);
            createCallbackTaskWithUserId((CallbackTaskCallback)&initDizzyLandTeacupBumper, 0, 0x64, 5);
            createCallbackTaskWithUserId((CallbackTaskCallback)&initDizzyLandTeacupBumper, 0, 0x64, 6);
            createCallbackTaskWithUserId((CallbackTaskCallback)&initDizzyLandTeacupBumper, 0, 0x64, 7);
            createCallbackTaskWithUserId((CallbackTaskCallback)&initDizzyLandTeacupBumper, 0, 0x64, 8);
            createCallbackTaskWithUserId((CallbackTaskCallback)&initDizzyLandTeacupBumper, 0, 0x64, 9);
            setBootFadeColor(0U, 0U, 0x40U);
            break;
        case RACE_COURSE_QUICKSAND_VALLEY:
            createCallbackTask((CallbackTaskCallback)&initRaceCourseModelRenderTask, 0, 0x64);
            createCallbackTaskWithUserId(
                (CallbackTaskCallback)&initRaceCourseScrollingTexture,
                0,
                0x64,
                RACE_COURSE_SCROLLING_TEXTURE_QUICKSAND_VALLEY_0
            );
            createCallbackTaskWithUserId(
                (CallbackTaskCallback)&initRaceCourseScrollingTexture,
                0,
                0x64,
                RACE_COURSE_SCROLLING_TEXTURE_QUICKSAND_VALLEY_1
            );
            createCallbackTask((CallbackTaskCallback)&initRaceCourseSceneryObjects, 0, 0x64);
            createCallbackTaskWithUserId((CallbackTaskCallback)&initRaceCourseRankModel, 0, 0x64, 1);
            createCallbackTask((CallbackTaskCallback)&initCourseGateObject, 0, 0x64);
            if ((gRaceSplitscreenMode == 0) && (gMainMenuModeSelection == 0)) {
                if (sp2C != 0) {
                    createCallbackTask((CallbackTaskCallback)&initCourseCollectibleSprites, 0, 0x64);
                }
                if (sp28 != 0) {
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x27);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x28);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x29);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x2A);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x2B);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x2C);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x2D);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x2E);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x40);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x41);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x61);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x62);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x63);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x64);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x65);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x66);
                }
            }
            setBootFadeColor(0xF0U, 0xE6U, 0xBEU);
            break;
        case RACE_COURSE_SILVER_MOUNTAIN:
            /* Snow and moving billboards are shared across player counts;
             * only the flyover below is gated to one player. */
            createCallbackTask((CallbackTaskCallback)&initRaceCourseModelRenderTask, 0, 0x64);
            createCallbackTask((CallbackTaskCallback)&initSilverMountainSnowParticles, 0, 1);
            createCallbackTask((CallbackTaskCallback)&initRaceCourseSceneryObjects, 0, 0x64);
            createCallbackTask((CallbackTaskCallback)&initCourseGateObject, 0, 0x64);
            createCallbackTask((CallbackTaskCallback)&initRaceIntroModelMeshes, 0, 0x64);
            createCallbackTaskWithUserId((CallbackTaskCallback)&initRaceIntroBillboard, 0, 0x64, 0);
            createCallbackTaskWithUserId((CallbackTaskCallback)&initRaceIntroBillboard, 0, 0x64, 1);
            createCallbackTaskWithUserId((CallbackTaskCallback)&initRaceIntroBillboard, 0, 0x64, 2);
            createCallbackTaskWithUserId((CallbackTaskCallback)&initRaceCourseRankModel, 0, 0x64, 1);
            if ((gRaceSplitscreenMode == 0) && (gMainMenuModeSelection == 0)) {
                if (sp2C != 0) {
                    createCallbackTask((CallbackTaskCallback)&initCourseCollectibleSprites, 0, 0x64);
                }
                if (sp28 != 0) {
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x2F);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x30);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x31);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x32);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x33);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x34);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x35);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x36);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x67);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x68);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x69);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x6A);
                }
            }
            if (gPlayerCount == 1) {
                createCallbackTask((CallbackTaskCallback)&initRaceIntroFlyoverActor, 0, 0x64);
            }
            setTitleFadeColor(0xFFU, 0xFFU, 0xFFU);
            break;
        case RACE_COURSE_ANIMAL_LAND:
            createCallbackTask((CallbackTaskCallback)&initRaceCourseModelRenderTask, 0, 0x64);
            createCallbackTaskWithUserId(
                (CallbackTaskCallback)&initRaceCourseScrollingTexture,
                0,
                0x64,
                RACE_COURSE_SCROLLING_TEXTURE_ANIMAL_LAND
            );
            createCallbackTaskWithUserId((CallbackTaskCallback)&initCourseTriggerVolume, 0, 0x64, 1);
            createCallbackTask((CallbackTaskCallback)&initRaceCourseSceneryObjects, 0, 0x64);
            setBootFadeColor(0xFFU, 0xFFU, 0xFFU);
            break;
        case RACE_COURSE_NINJA_LAND:
            createCallbackTask((CallbackTaskCallback)&initRaceCourseModelRenderTask, 0, 0x64);
            createCallbackTask((CallbackTaskCallback)&initRaceCourseSceneryObjects, 0, 0x64);
            createCallbackTask((CallbackTaskCallback)&initCourseGateObject, 0, 0x64);
            createCallbackTaskWithUserId((CallbackTaskCallback)&initRaceCourseRankModel, 0, 0x64, 1);
            if ((gRaceSplitscreenMode == 0) && (gMainMenuModeSelection == 0)) {
                if (sp2C != 0) {
                    createCallbackTask((CallbackTaskCallback)&initCourseCollectibleSprites, 0, 0x64);
                }
                if (sp28 != 0) {
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x46);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x47);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x48);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x49);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x4A);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x4B);
                }
            }
            setBootFadeColor(0xFFU, 0xFFU, 0xFFU);
            break;
        case RACE_COURSE_ROOKIE_MOUNTAIN:
            createCallbackTask((CallbackTaskCallback)&initRaceCourseModelRenderTask, 0, 0x64);
            createCallbackTask((CallbackTaskCallback)&initRaceCourseSceneryObjects, 0, 0x64);
            createCallbackTask((CallbackTaskCallback)&initCourseGateObject, 0, 0x64);
            createCallbackTask((CallbackTaskCallback)&initRaceIntroAnimatedBillboards, 0, 0x64);
            createCallbackTaskWithUserId((CallbackTaskCallback)&initRaceCourseRankModel, 0, 0x64, 1);
            if ((gRaceSplitscreenMode == 0) && (gMainMenuModeSelection == 0) &&
                ((gTrainingCourseLesson == 0) || (gTrainingCourseLesson == 7) || (gTrainingCourseLesson == 8))) {
                if (sp2C != 0) {
                    createCallbackTask((CallbackTaskCallback)&initCourseCollectibleSprites, 0, 0x64);
                }
                if (sp28 != 0) {
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x37);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x38);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x39);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x3B);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x3C);
                    createCallbackTaskWithUserId((CallbackTaskCallback)&initRacePickup, 0, 0x64, 0x3D);
                }
            }
            if (gRaceSplitscreenMode == 1) {
                if (gRaceTypeSelection == 0) {
                    createCallbackTask((CallbackTaskCallback)&initRaceCourseCoinMarkers, 0, 0x64);
                }
                if (gRaceTypeSelection == 1) {
                    createCallbackTask((CallbackTaskCallback)&initRaceScoreAttackRings, 0, 1);
                }
            }
            setBootFadeColor(0x20U, 0x40U, 0x50U);
            break;
    }
    createCallbackTask((CallbackTaskCallback)&initRaceItemTextureEffects, 5, 0x6E);
}
