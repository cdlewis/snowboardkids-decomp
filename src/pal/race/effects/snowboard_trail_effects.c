/* PAL copy: shared C for verified functions; assembly for remaining functions. */
#include "common.h"
#include "game/race/effects/snowboard_trail_effects.h"
#include "game/engine/asset_manager.h"
#include "game/engine/render_callback.h"
#include "game/engine/system_runtime.h"
#include "game/engine/relocatable_heap.h"
#include "game/race/player/race_player_input.h"
#include "game/race/ui/race_ui_effects.h"
#include "game/math/spatial_math.h"
#include "game/math/fixed_point_math.h"
#include "game/menu/renderer/menu_render_utils.h"
#include "game/engine/model_asset_symbols.h"
#include "game/engine/system_render.h"
#include "game/race/flow/race_flow.h"

#define SNOWBOARD_TRAIL_TIMER 0xF0
#define SNOWBOARD_TRAIL_FLAG_FACING_BACKWARD 0x400
#define SNOWBOARD_TRAIL_FLAG_CANCEL 0x3040

void renderSpeedFanEffect(SpeedFanState *trail) {
    Gfx *unused;

    if (gRenderMatricesDirty != 0) {
        trail->matricesDirty = 1;
    }

    if (trail->matricesDirty != 0) {
        trail->matricesDirty = 0;
        trail->frontMatrix = allocFixedTransformMatrix(&trail->frontTransform);
        trail->backMatrix = allocFixedTransformMatrix(&trail->backTransform);
    }

    if (trail->frontMatrix != NULL) {
        gDPPipeSync(gRegionAllocPtr++);
        gSPSegment(gRegionAllocPtr++, 0x02, getRelocatableHeapBlockBase(gAssetHandles[0xA]));
        gSPSegment(gRegionAllocPtr++, 0x03, getRelocatableHeapBlockBase(gAssetHandles[0xB]));
        gSPMatrix(gRegionAllocPtr++, trail->frontMatrix, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPDisplayList(gRegionAllocPtr++, gSpeedFanFrontDisplayList);
        gSPMatrix(gRegionAllocPtr++, trail->backMatrix, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPDisplayList(gRegionAllocPtr++, gSpeedFanBackDisplayList);
    }
}

// clang-format off
void updateSpeedFanEffect(RacePlayer *player) {
    SpeedFanState *trail;
    Transform3D scratch;

    trail = &player->state.speedFan;
    switch (player->state.speedFan.state) {
        case 0:
            break;
        case 1:
            trail->spinAngleX += 0x240;
            transformVec3iByFixedMatrix(player->state.modelPartTransforms[0].rotation, &trail->localOffset, &trail->worldPos);
            trail->worldPos.x += player->state.modelPartTransforms[0].translation.x;
            trail->worldPos.y += player->state.modelPartTransforms[0].translation.y;
            trail->worldPos.z += player->state.modelPartTransforms[0].translation.z;
            makeFixedRotationY(scratch.rotation, trail->modelYaw);
            multiplyFixedMatrix3s(
                scratch.rotation,
                player->state.modelPartTransforms[0].rotation,
                trail->frontTransform.rotation
            );
            trail->frontTransform.translation.x = trail->worldPos.x;
            trail->frontTransform.translation.y = trail->worldPos.y;
            trail->frontTransform.translation.z = trail->worldPos.z;
            trail->frontTransform.rotation[0] = (trail->frontTransform.rotation[0] * trail->scaleStep) / 16;
            trail->frontTransform.rotation[1] = (trail->frontTransform.rotation[1] * trail->scaleStep) / 16;
            trail->frontTransform.rotation[2] = (trail->frontTransform.rotation[2] * trail->scaleStep) / 16;
            trail->frontTransform.rotation[3] = (trail->frontTransform.rotation[3] * trail->scaleStep) / 16;
            trail->frontTransform.rotation[4] = (trail->frontTransform.rotation[4] * trail->scaleStep) / 16;
            trail->frontTransform.rotation[5] = (trail->frontTransform.rotation[5] * trail->scaleStep) / 16;
            trail->frontTransform.rotation[6] = (trail->frontTransform.rotation[6] * trail->scaleStep) / 16;
            trail->frontTransform.rotation[7] = (trail->frontTransform.rotation[7] * trail->scaleStep) / 16;
            trail->frontTransform.rotation[8] = (trail->frontTransform.rotation[8] * trail->scaleStep) / 16;
            makeFixedRotationX(scratch.rotation, trail->spinAngleX);
            scratch.translation.x = trail->backOffset.x;
            scratch.translation.y = trail->backOffset.y;
            scratch.translation.z = trail->backOffset.z;
            composeFixedTransforms(&scratch, &trail->frontTransform, &trail->backTransform);
            if (gRaceUpdatePaused == 0) {
                trail->scaleStep++;
            }
            if (trail->scaleStep == 0x10) {
                trail->state = 2;
            }
            if (player->soundDisabled == 0) {
                addRenderCallback(&gRaceModelEffectRenderCallbackList, (RenderCallback)renderSpeedFanEffect, trail);
            }
            return;
        case 2:
            trail->spinAngleX += 0x240;
            transformVec3iByFixedMatrix(player->state.modelPartTransforms[0].rotation, &trail->localOffset, &trail->worldPos);
            trail->worldPos.x += player->state.modelPartTransforms[0].translation.x;
            trail->worldPos.y += player->state.modelPartTransforms[0].translation.y;
            trail->worldPos.z += player->state.modelPartTransforms[0].translation.z;
            makeFixedRotationY(scratch.rotation, trail->modelYaw);
            multiplyFixedMatrix3s(
                scratch.rotation,
                player->state.modelPartTransforms[0].rotation,
                trail->frontTransform.rotation
            );
            trail->frontTransform.translation.x = trail->worldPos.x;
            trail->frontTransform.translation.y = trail->worldPos.y;
            trail->frontTransform.translation.z = trail->worldPos.z;
            makeFixedRotationX(scratch.rotation, trail->spinAngleX);
            scratch.translation.x = trail->backOffset.x;
            scratch.translation.y = trail->backOffset.y;
            scratch.translation.z = trail->backOffset.z;
            composeFixedTransforms(&scratch, &trail->frontTransform, &trail->backTransform);
            if (player->state.stateFlags & SNOWBOARD_TRAIL_FLAG_CANCEL) {
                player->state.trailEffectTimer = 0;
            }
            if (gRaceUpdatePaused == 0) {
                if (player->state.trailEffectTimer != 0) {
                    player->state.trailEffectTimer--;
                }
            }
            if (player->state.trailEffectTimer == 0) {
                trail->state = 0;
                spawnRaceUiExpiredSpeedFanEffect(player);
                return;
            }
            if (player->soundDisabled == 0) {
                addRenderCallback(&gRaceModelEffectRenderCallbackList, (RenderCallback)renderSpeedFanEffect, trail);
            }
            return;
        default:
            return;
    }
}
// clang-format on

void startSpeedFanEffect(RacePlayer *player) {
    SpeedFanState *trail = &player->state.speedFan;

    player->state.trailEffectTimer = SNOWBOARD_TRAIL_TIMER;
    if (player->state.stateFlags & SNOWBOARD_TRAIL_FLAG_FACING_BACKWARD) {
        trail->localOffset.x = 0x300000;
        trail->localOffset.y = 0;
        trail->localOffset.z = 0;
        trail->modelYaw = 0;
        player->state.snowboardTrailSide = 1;
    } else {
        trail->localOffset.x = -0x300000;
        trail->localOffset.y = 0;
        trail->localOffset.z = 0;
        trail->modelYaw = 0x800;
        player->state.snowboardTrailSide = 0;
    }
    trail->spinAngleX = 0;
    trail->backOffset.x = 0xF0000;
    trail->backOffset.y = 0x230000;
    trail->backOffset.z = 0;
    trail->scaleStep = 1;
    trail->state = 1;
}
