/* PAL copy: regional C and remaining PAL assembly. */
#include "game/race/items/race_items.h"
#include "common.h"
#include "PR/os_cont.h"
#include "game/engine/callback_task_scheduler.h"
#include "game/engine/asset_manager.h"
#include "game/audio/sound_manager.h"
#include "game/race/player/race_player_input.h"
#include "game/math/spatial_math.h"
#include "game/race/items/race_projectiles.h"
#include "game/race/effects/race_visual_effects.h"
#include "game/race/player/race_player_equipment_use.h"
#include "game/race/effects/snowboard_trail_effects.h"
#include "game/race/ui/race_ui_effects.h"

/* Cooldowns count calls to the corresponding use function for a CPU player,
 * normally about 30 eligible updates per second in US gameplay. They do not
 * advance while that function is skipped by the player's current state.
 * A reset to 10 skips ten updates; the next random use check is on update 11.
 */
#define CPU_PICKUP_USE_RETRY_COOLDOWN 10

/* Stored in s8: -62 represents 194 modulo 256. Decrementing wraps from -128
 * to 127, reaching zero after 194 eligible updates. The next attempt is on
 * update 195 (about 6.5 seconds at 30 updates/sec). Set when a human target
 * is in range and ahead, even if projectile allocation subsequently fails.
 */
#define CPU_SHOT_TARGETED_USE_COOLDOWN (-0x3E)

/* Open square in fixed-point X/Z coordinates, centered on the shooter. */
#define CPU_SHOT_TARGET_AXIS_MIN (-0x5FFFFFF)
#define CPU_SHOT_TARGET_AXIS_MAX 0x6000000

/* Angles wrap at 0x1000; the firing cone excludes the +/-45 degree boundaries. */
#define CPU_SHOT_TARGET_FORWARD_ANGLE_MAX 0x200
#define CPU_SHOT_TARGET_WRAPPED_ANGLE_MIN 0xE01

#define RACE_PLAYER_INVISIBILITY_DURATION 180

/* Match the booklet's terminology: shots are red-shop pickups used with Z;
 * items are blue-shop pickups used with B (also called red/blue items).
 * See race_items.h for the separate runtime IDs for each inventory slot.
 */

/* Human control: N64 Z (0x2000). Consume ammunition only after successful
 * projectile task creation; failed allocation leaves the shot count intact. */

/* Human control: N64 B (0x4000), using the blue-shop action slot. */

void updateRacePlayerShotUse(RacePlayer *player) {
    s32 shouldFireShot;
    s32 deltaX;
    s32 deltaZ;
    s32 relativeTargetAngle;
    s32 targetPlayerIndex;

    shouldFireShot = FALSE;
    if (player->isCpu == 0) {
        if (player->state.pressedInput & Z_TRIG) {
            shouldFireShot = TRUE;
        }
    } else {
        if (player->state.cpuShotUseCooldown == 0) {
            player->state.cpuShotUseCooldown = CPU_PICKUP_USE_RETRY_COOLDOWN;
            if (player->cpuShotUseChance >= randomNextMain()) {
                shouldFireShot = TRUE;
            }
        } else {
            player->state.cpuShotUseCooldown--;
        }

        if ((shouldFireShot != FALSE) && (player->state.shotCount != 0)) {
            shouldFireShot = FALSE;
            for (targetPlayerIndex = 0; targetPlayerIndex < RACE_PLAYER_COUNT; targetPlayerIndex++) {
                if (gRacePlayers[targetPlayerIndex].isCpu == 0) {
                    deltaX = gRacePlayers[targetPlayerIndex].state.pos.x - player->state.pos.x;
                    deltaZ = gRacePlayers[targetPlayerIndex].state.pos.z - player->state.pos.z;
                    if ((deltaX < CPU_SHOT_TARGET_AXIS_MAX) && (deltaX >= CPU_SHOT_TARGET_AXIS_MIN) &&
                        (deltaZ < CPU_SHOT_TARGET_AXIS_MAX) && (deltaZ >= CPU_SHOT_TARGET_AXIS_MIN)) {
                        relativeTargetAngle = (s16)((calculateFixedAngleFromDeltaXZ(deltaX, deltaZ) -
                                                     (s16)(player->state.facingAngle & 0xFFFFu)) &
                                                    0xFFF);
                        if ((relativeTargetAngle >= CPU_SHOT_TARGET_WRAPPED_ANGLE_MIN) ||
                            (relativeTargetAngle < CPU_SHOT_TARGET_FORWARD_ANGLE_MAX)) {
                            shouldFireShot = TRUE;
                            player->state.cpuShotUseCooldown = CPU_SHOT_TARGETED_USE_COOLDOWN;
                        }
                    }
                }
            }
        }
    }

    if (shouldFireShot != FALSE) {
        if (player->state.shotCount != 0) {
            if (player->state.shotType == RACE_SHOT_SLAPSTICK) {
                if (createCallbackTaskWithUserIdPreservingArgs(
                        initWideHomingShotProjectile,
                        (u16)(player->playerIndex + 1),
                        0x3C,
                        player->playerIndex
                    ) != NULL) {
                    createCallbackTaskWithUserIdPreservingArgs(initRacePlayerShockEffect, 5, 4, player->playerIndex);
                    player->state.shotCount--;
                }
            }
            if (player->state.shotType == RACE_SHOT_PARACHUTE) {
                if (createCallbackTaskWithUserIdPreservingArgs(
                        initLongRangeHomingShotProjectile,
                        (u16)(player->playerIndex + 1),
                        0x3C,
                        player->playerIndex
                    ) != NULL) {
                    createCallbackTaskWithUserIdPreservingArgs(initRacePlayerShockEffect, 5, 4, player->playerIndex);
                    player->state.shotCount--;
                }
            }
            if (player->state.shotType == RACE_SHOT_FREEZE_SHOT) {
                if (createCallbackTaskWithUserIdPreservingArgs(
                        initCloseRangeHomingShotProjectile,
                        (u16)(player->playerIndex + 1),
                        0x3C,
                        player->playerIndex
                    ) != NULL) {
                    createCallbackTaskWithUserIdPreservingArgs(initRacePlayerShockEffect, 5, 4, player->playerIndex);
                    player->state.shotCount--;
                }
            }
            if (player->state.shotType == RACE_SHOT_SNOWMAN) {
                if (createCallbackTaskWithUserIdPreservingArgs(
                        initBouncingShotProjectile,
                        (u16)(player->playerIndex + 1),
                        0x3C,
                        player->playerIndex
                    ) != NULL) {
                    createCallbackTaskWithUserIdPreservingArgs(initRacePlayerShockEffect, 5, 4, player->playerIndex);
                    player->state.shotCount--;
                }
            }
            if (player->state.shotType == RACE_SHOT_BOMB) {
                if (createCallbackTaskWithUserIdPreservingArgs(
                        initAreaBlastShotProjectile,
                        (u16)(player->playerIndex + 1),
                        0x3C,
                        player->playerIndex
                    ) != NULL) {
                    createCallbackTaskWithUserIdPreservingArgs(initRacePlayerShockEffect, 5, 4, player->playerIndex);
                    player->state.shotCount--;
                }
            }
            if (player->state.shotCount == 0) {
                player->state.shotType = RACE_SHOT_NONE;
            }
        }

        if (player->state.shieldShotCount != 0) {
            if (createCallbackTaskWithUserIdPreservingArgs(
                    initShieldProjectile,
                    (u16)(player->playerIndex + 1),
                    0x3C,
                    player->playerIndex
                ) != NULL) {
                createCallbackTaskWithUserIdPreservingArgs(initRacePlayerShockEffect, 5, 4, player->playerIndex);
                player->state.shieldShotCount--;
            }
        }
    }
}

void updateRacePlayerItemUse(RacePlayer *player) {
    s32 shouldUseItem;
    s32 itemType;

    shouldUseItem = FALSE;
    if (player->isCpu == 0) {
        if (player->state.pressedInput & B_BUTTON) {
            shouldUseItem = TRUE;
        }
    } else {
        if (player->state.cpuItemUseCooldown == 0) {
            if (player->cpuItemUseChance >= randomNextMain()) {
                shouldUseItem = TRUE;
            }
            player->state.cpuItemUseCooldown = CPU_PICKUP_USE_RETRY_COOLDOWN;
        } else {
            player->state.cpuItemUseCooldown--;
        }

        if (player->state.itemType == RACE_ITEM_INVISIBLE) {
            /* CPUs use invisibility reactively when targeted by an attack. */
            shouldUseItem = FALSE;
            if (player->state.isTargetedByAttack != 0) {
                shouldUseItem = TRUE;
            } else {
                shouldUseItem = FALSE;
            }
        }
    }

    if (shouldUseItem != FALSE) {
        itemType = player->state.itemType;
        if (itemType != RACE_ITEM_NONE) {
            if ((itemType == RACE_ITEM_SPEED_FAN) && (player->state.trailEffectTimer == 0)) {
                startSpeedFanEffect(player);
                player->state.itemType = RACE_ITEM_NONE;
                itemType = player->state.itemType;
            }

            if (itemType == RACE_ITEM_GHOST) {
                spawnGhostItemEffect(player->playerIndex);
                player->state.itemType = RACE_ITEM_NONE;
                itemType = player->state.itemType;
            }

            if (itemType == RACE_ITEM_PAN) {
                spawnPanItemTargets(player->playerIndex);
                player->state.itemType = RACE_ITEM_NONE;
                itemType = player->state.itemType;
            }

            if (itemType == RACE_ITEM_ROCK) {
                createCallbackTaskWithUserIdPreservingArgs(initRockItem, 0, 0x3C, (u16)player->playerIndex);
                player->state.itemType = RACE_ITEM_NONE;
                itemType = player->state.itemType;
            }

            if (itemType == RACE_ITEM_RAT_FACE) {
                if (player->isCpu == 0) {
                    createCallbackTaskWithUserIdPreservingArgs(initRatFaceItemEffect, 0, 3, (u16)player->playerIndex);
                }
                player->state.itemType = RACE_ITEM_NONE;
                itemType = player->state.itemType;
            }

            if ((itemType == RACE_ITEM_INVISIBLE) && (player->state.invisibilityTimer == 0)) {
                player->state.invisibilityTimer = RACE_PLAYER_INVISIBILITY_DURATION;
                player->state.itemType = RACE_ITEM_NONE;
                enqueuePositionalSoundEffect(SFX_ITEM_USE, &player->state.pos, 0x7F, SFX_PRIORITY_NORMAL);
            }
        }
    }
}
