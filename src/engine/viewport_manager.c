#include "game/engine/viewport_manager.h"
#include "PR/gu.h"

/* PAL shifts the viewport seven pixels left and five pixels up. */
#define PAL_VIEWPORT_X_OFFSET 7
#define PAL_VIEWPORT_Y_OFFSET 5

ViewportState gViewportStates[4];

const f32 gDefaultViewportOverlayFarClip[1] = { 15000.0f };
const f32 gCustomViewportOverlayFarClip[1] = { 15000.0f };
const f32 gRaceViewportOverlayFarClip[1] = { 15000.0f };
const f32 gMenuViewportFarClip[1] = { 10000.0f };
const f32 gMenuViewportOverlayFarClip[4] = { 15000.0f, 0.0f, 0.0f, 0.0f };

void resetAllViewports(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        gViewportStates[i].active = 0;
        gViewportStates[i].screenBoundsValid = 0;
        gViewportStates[i].clearFramebuffer = 0;
        gViewportStates[i].overlayActive = 0;
        gViewportStates[i].overlayR = 0;
        gViewportStates[i].overlayG = 0;
        gViewportStates[i].overlayB = 0;
        gViewportStates[i].overlayAlpha = 0;
        gViewportStates[i].viewport.vp.vscale[2] = 0x1FF;
        gViewportStates[i].viewport.vp.vscale[3] = 0;
        gViewportStates[i].viewport.vp.vtrans[2] = 0x1FF;
        gViewportStates[i].viewport.vp.vtrans[3] = 0;
    }
}

void resetViewport(s32 arg0) {
    ViewportState *viewport = &gViewportStates[arg0];

    viewport->active = 0;
    viewport->screenBoundsValid = 0;
    viewport->clearFramebuffer = 0;
    viewport->overlayActive = 0;
    viewport->overlayR = 0;
    viewport->overlayG = 0;
    viewport->overlayB = 0;
    viewport->overlayAlpha = 0;
    viewport->viewport.vp.vscale[2] = 0x1FF;
    viewport->viewport.vp.vscale[3] = 0;
    viewport->viewport.vp.vtrans[2] = 0x1FF;
    viewport->viewport.vp.vtrans[3] = 0;
}

void configureViewport(
    s32 viewportIndex,
    s32 centerX,
    s32 centerY,
    u16 width,
    u16 height,
    u16 scaleX,
    u16 scaleY,
    f32 aspect
) {
    gViewportStates[viewportIndex].active = 1;
#if defined(VERSION_PAL)
    gViewportStates[viewportIndex].viewport.vp.vtrans[0] = centerX * 4 - PAL_VIEWPORT_X_OFFSET * 4;
    gViewportStates[viewportIndex].viewport.vp.vtrans[1] = centerY * 4 - PAL_VIEWPORT_Y_OFFSET * 4;
#else
    gViewportStates[viewportIndex].viewport.vp.vtrans[0] = centerX * 4;
    gViewportStates[viewportIndex].viewport.vp.vtrans[1] = centerY * 4;
#endif
    gViewportStates[viewportIndex].viewport.vp.vscale[0] = scaleX * 2;
    gViewportStates[viewportIndex].viewport.vp.vscale[1] = scaleY * 2;

    gViewportStates[viewportIndex].left = centerX - (width / 2);
    gViewportStates[viewportIndex].top = centerY - (height / 2);
    gViewportStates[viewportIndex].right = (width / 2) + centerX;
    gViewportStates[viewportIndex].bottom = (height / 2) + centerY;
#if defined(VERSION_PAL)
    gViewportStates[viewportIndex].left = gViewportStates[viewportIndex].left - PAL_VIEWPORT_X_OFFSET;
    gViewportStates[viewportIndex].top = gViewportStates[viewportIndex].top - PAL_VIEWPORT_Y_OFFSET;
    gViewportStates[viewportIndex].right = gViewportStates[viewportIndex].right - PAL_VIEWPORT_X_OFFSET;
    gViewportStates[viewportIndex].bottom = gViewportStates[viewportIndex].bottom - PAL_VIEWPORT_Y_OFFSET;
#elif defined(VERSION_US)
    gViewportStates[viewportIndex].left = gViewportStates[viewportIndex].left;
    gViewportStates[viewportIndex].top = gViewportStates[viewportIndex].top;
    gViewportStates[viewportIndex].right = gViewportStates[viewportIndex].right;
    gViewportStates[viewportIndex].bottom = gViewportStates[viewportIndex].bottom;
#endif
    gViewportStates[viewportIndex].screenBoundsValid = 1;

    if (gViewportStates[viewportIndex].right < 0) {
        gViewportStates[viewportIndex].screenBoundsValid = 0;
    }
    if (gViewportStates[viewportIndex].bottom < 0) {
        gViewportStates[viewportIndex].screenBoundsValid = 0;
    }
    if (gViewportStates[viewportIndex].left >= 0x140) {
        gViewportStates[viewportIndex].screenBoundsValid = 0;
    }
    if (gViewportStates[viewportIndex].top >= 0xF0) {
        gViewportStates[viewportIndex].screenBoundsValid = 0;
    }
    if (gViewportStates[viewportIndex].left < 0) {
        gViewportStates[viewportIndex].left = 0;
    }
    if (gViewportStates[viewportIndex].top < 0) {
        gViewportStates[viewportIndex].top = 0;
    }
    if (gViewportStates[viewportIndex].right >= 0x140) {
        gViewportStates[viewportIndex].right = 0x13F;
    }
    if (gViewportStates[viewportIndex].bottom >= 0xF0) {
        gViewportStates[viewportIndex].bottom = 0xEF;
    }

    guPerspective(
        &gViewportStates[viewportIndex].projectionMatrix,
        &gViewportStates[viewportIndex].perspectiveNorm,
        70.0f,
        aspect,
        10.0f,
        2800.0f,
        0.5f
    );
    guPerspective(
        &gViewportStates[viewportIndex].overlayProjectionMatrix,
        &gViewportStates[viewportIndex].overlayPerspectiveNorm,
        70.0f,
        aspect,
        10.0f,
        gDefaultViewportOverlayFarClip[0],
        0.5f
    );
}

void configureViewportWithFovAndFarClip(
    s32 viewportIndex,
    s32 centerX,
    s32 centerY,
    u16 width,
    u16 height,
    u16 scaleX,
    u16 scaleY,
    f32 aspect,
    s16 fovY,
    s32 farClip
) {
    gViewportStates[viewportIndex].active = 1;
#if defined(VERSION_PAL)
    gViewportStates[viewportIndex].viewport.vp.vtrans[0] = centerX * 4 - PAL_VIEWPORT_X_OFFSET * 4;
    gViewportStates[viewportIndex].viewport.vp.vtrans[1] = centerY * 4 - PAL_VIEWPORT_Y_OFFSET * 4;
#else
    gViewportStates[viewportIndex].viewport.vp.vtrans[0] = centerX * 4;
    gViewportStates[viewportIndex].viewport.vp.vtrans[1] = centerY * 4;
#endif
    gViewportStates[viewportIndex].viewport.vp.vscale[0] = scaleX * 2;
    gViewportStates[viewportIndex].viewport.vp.vscale[1] = scaleY * 2;

    gViewportStates[viewportIndex].left = centerX - (width / 2);
    gViewportStates[viewportIndex].top = centerY - (height / 2);
    gViewportStates[viewportIndex].right = (width / 2) + centerX;
    gViewportStates[viewportIndex].bottom = (height / 2) + centerY;
#if defined(VERSION_PAL)
    gViewportStates[viewportIndex].left = gViewportStates[viewportIndex].left - PAL_VIEWPORT_X_OFFSET;
    gViewportStates[viewportIndex].top = gViewportStates[viewportIndex].top - PAL_VIEWPORT_Y_OFFSET;
    gViewportStates[viewportIndex].right = gViewportStates[viewportIndex].right - PAL_VIEWPORT_X_OFFSET;
    gViewportStates[viewportIndex].bottom = gViewportStates[viewportIndex].bottom - PAL_VIEWPORT_Y_OFFSET;
#elif defined(VERSION_US)
    gViewportStates[viewportIndex].left = gViewportStates[viewportIndex].left;
    gViewportStates[viewportIndex].top = gViewportStates[viewportIndex].top;
    gViewportStates[viewportIndex].right = gViewportStates[viewportIndex].right;
    gViewportStates[viewportIndex].bottom = gViewportStates[viewportIndex].bottom;
#endif
    gViewportStates[viewportIndex].screenBoundsValid = 1;

    if (gViewportStates[viewportIndex].right < 0) {
        gViewportStates[viewportIndex].screenBoundsValid = 0;
    }
    if (gViewportStates[viewportIndex].bottom < 0) {
        gViewportStates[viewportIndex].screenBoundsValid = 0;
    }
    if (gViewportStates[viewportIndex].left >= 0x140) {
        gViewportStates[viewportIndex].screenBoundsValid = 0;
    }
    if (gViewportStates[viewportIndex].top >= 0xF0) {
        gViewportStates[viewportIndex].screenBoundsValid = 0;
    }
    if (gViewportStates[viewportIndex].left < 0) {
        gViewportStates[viewportIndex].left = 0;
    }
    if (gViewportStates[viewportIndex].top < 0) {
        gViewportStates[viewportIndex].top = 0;
    }
    if (gViewportStates[viewportIndex].right >= 0x140) {
        gViewportStates[viewportIndex].right = 0x13F;
    }
    if (gViewportStates[viewportIndex].bottom >= 0xF0) {
        gViewportStates[viewportIndex].bottom = 0xEF;
    }

    guPerspective(
        &gViewportStates[viewportIndex].projectionMatrix,
        &gViewportStates[viewportIndex].perspectiveNorm,
        (f32)fovY,
        aspect,
        10.0f,
        (f32)farClip,
        0.5f
    );
    guPerspective(
        &gViewportStates[viewportIndex].overlayProjectionMatrix,
        &gViewportStates[viewportIndex].overlayPerspectiveNorm,
        (f32)fovY,
        aspect,
        10.0f,
        gCustomViewportOverlayFarClip[0],
        0.5f
    );
}

void configureRaceViewport(
    s32 viewportIndex,
    s32 centerX,
    s32 centerY,
    u16 width,
    u16 height,
    u16 scaleX,
    u16 scaleY,
    f32 aspect
) {
    gViewportStates[viewportIndex].active = 1;
#if defined(VERSION_PAL)
    gViewportStates[viewportIndex].viewport.vp.vtrans[0] = centerX * 4 - PAL_VIEWPORT_X_OFFSET * 4;
    gViewportStates[viewportIndex].viewport.vp.vtrans[1] = centerY * 4 - PAL_VIEWPORT_Y_OFFSET * 4;
#else
    gViewportStates[viewportIndex].viewport.vp.vtrans[0] = centerX * 4;
    gViewportStates[viewportIndex].viewport.vp.vtrans[1] = centerY * 4;
#endif
    gViewportStates[viewportIndex].viewport.vp.vscale[0] = scaleX * 2;
    gViewportStates[viewportIndex].viewport.vp.vscale[1] = scaleY * 2;

    gViewportStates[viewportIndex].left = centerX - (width / 2);
    gViewportStates[viewportIndex].top = centerY - (height / 2);
    gViewportStates[viewportIndex].right = (width / 2) + centerX;
    gViewportStates[viewportIndex].bottom = (height / 2) + centerY;
#if defined(VERSION_PAL)
    gViewportStates[viewportIndex].left = gViewportStates[viewportIndex].left - PAL_VIEWPORT_X_OFFSET;
    gViewportStates[viewportIndex].top = gViewportStates[viewportIndex].top - PAL_VIEWPORT_Y_OFFSET;
    gViewportStates[viewportIndex].right = gViewportStates[viewportIndex].right - PAL_VIEWPORT_X_OFFSET;
    gViewportStates[viewportIndex].bottom = gViewportStates[viewportIndex].bottom - PAL_VIEWPORT_Y_OFFSET;
#elif defined(VERSION_US)
    gViewportStates[viewportIndex].left = gViewportStates[viewportIndex].left;
    gViewportStates[viewportIndex].top = gViewportStates[viewportIndex].top;
    gViewportStates[viewportIndex].right = gViewportStates[viewportIndex].right;
    gViewportStates[viewportIndex].bottom = gViewportStates[viewportIndex].bottom;
#endif
    gViewportStates[viewportIndex].screenBoundsValid = 1;

    if (gViewportStates[viewportIndex].right < 0) {
        gViewportStates[viewportIndex].screenBoundsValid = 0;
    }
    if (gViewportStates[viewportIndex].bottom < 0) {
        gViewportStates[viewportIndex].screenBoundsValid = 0;
    }
    if (gViewportStates[viewportIndex].left >= 0x140) {
        gViewportStates[viewportIndex].screenBoundsValid = 0;
    }
    if (gViewportStates[viewportIndex].top >= 0xF0) {
        gViewportStates[viewportIndex].screenBoundsValid = 0;
    }
    if (gViewportStates[viewportIndex].left < 0) {
        gViewportStates[viewportIndex].left = 0;
    }
    if (gViewportStates[viewportIndex].top < 0) {
        gViewportStates[viewportIndex].top = 0;
    }
    if (gViewportStates[viewportIndex].right >= 0x140) {
        gViewportStates[viewportIndex].right = 0x13F;
    }
    if (gViewportStates[viewportIndex].bottom >= 0xF0) {
        gViewportStates[viewportIndex].bottom = 0xEF;
    }

    guPerspective(
        &gViewportStates[viewportIndex].projectionMatrix,
        &gViewportStates[viewportIndex].perspectiveNorm,
        70.0f,
        aspect,
        10.0f,
        1000.0f,
        0.5f
    );
    guPerspective(
        &gViewportStates[viewportIndex].overlayProjectionMatrix,
        &gViewportStates[viewportIndex].overlayPerspectiveNorm,
        70.0f,
        aspect,
        10.0f,
        gRaceViewportOverlayFarClip[0],
        0.5f
    );
}

void configureMenuViewport(
    s32 viewportIndex,
    s32 centerX,
    s32 centerY,
    u16 width,
    u16 height,
    u16 scaleX,
    u16 scaleY,
    f32 aspect
) {
    gViewportStates[viewportIndex].active = 1;
#if defined(VERSION_PAL)
    gViewportStates[viewportIndex].viewport.vp.vtrans[0] = centerX * 4 - PAL_VIEWPORT_X_OFFSET * 4;
    gViewportStates[viewportIndex].viewport.vp.vtrans[1] = centerY * 4 - PAL_VIEWPORT_Y_OFFSET * 4;
#else
    gViewportStates[viewportIndex].viewport.vp.vtrans[0] = centerX * 4;
    gViewportStates[viewportIndex].viewport.vp.vtrans[1] = centerY * 4;
#endif
    gViewportStates[viewportIndex].viewport.vp.vscale[0] = scaleX * 2;
    gViewportStates[viewportIndex].viewport.vp.vscale[1] = scaleY * 2;

    gViewportStates[viewportIndex].left = centerX - (width / 2);
    gViewportStates[viewportIndex].top = centerY - (height / 2);
    gViewportStates[viewportIndex].right = (width / 2) + centerX;
    gViewportStates[viewportIndex].bottom = (height / 2) + centerY;
#if defined(VERSION_PAL)
    gViewportStates[viewportIndex].left = gViewportStates[viewportIndex].left - PAL_VIEWPORT_X_OFFSET;
    gViewportStates[viewportIndex].top = gViewportStates[viewportIndex].top - PAL_VIEWPORT_Y_OFFSET;
    gViewportStates[viewportIndex].right = gViewportStates[viewportIndex].right - PAL_VIEWPORT_X_OFFSET;
    gViewportStates[viewportIndex].bottom = gViewportStates[viewportIndex].bottom - PAL_VIEWPORT_Y_OFFSET;
#elif defined(VERSION_US)
    gViewportStates[viewportIndex].left = gViewportStates[viewportIndex].left;
    gViewportStates[viewportIndex].top = gViewportStates[viewportIndex].top;
    gViewportStates[viewportIndex].right = gViewportStates[viewportIndex].right;
    gViewportStates[viewportIndex].bottom = gViewportStates[viewportIndex].bottom;
#endif
    gViewportStates[viewportIndex].screenBoundsValid = 1;

    if (gViewportStates[viewportIndex].right < 0) {
        gViewportStates[viewportIndex].screenBoundsValid = 0;
    }
    if (gViewportStates[viewportIndex].bottom < 0) {
        gViewportStates[viewportIndex].screenBoundsValid = 0;
    }
    if (gViewportStates[viewportIndex].left >= 0x140) {
        gViewportStates[viewportIndex].screenBoundsValid = 0;
    }
    if (gViewportStates[viewportIndex].top >= 0xF0) {
        gViewportStates[viewportIndex].screenBoundsValid = 0;
    }
    if (gViewportStates[viewportIndex].left < 0) {
        gViewportStates[viewportIndex].left = 0;
    }
    if (gViewportStates[viewportIndex].top < 0) {
        gViewportStates[viewportIndex].top = 0;
    }
    if (gViewportStates[viewportIndex].right >= 0x140) {
        gViewportStates[viewportIndex].right = 0x13F;
    }
    if (gViewportStates[viewportIndex].bottom >= 0xF0) {
        gViewportStates[viewportIndex].bottom = 0xEF;
    }

    guPerspective(
        &gViewportStates[viewportIndex].projectionMatrix,
        &gViewportStates[viewportIndex].perspectiveNorm,
        70.0f,
        aspect,
        10.0f,
        gMenuViewportFarClip[0],
        0.5f
    );
    guPerspective(
        &gViewportStates[viewportIndex].overlayProjectionMatrix,
        &gViewportStates[viewportIndex].overlayPerspectiveNorm,
        70.0f,
        aspect,
        10.0f,
        gMenuViewportOverlayFarClip[0],
        0.5f
    );
}

void setViewportOverlayColor(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    ViewportState *viewport = &gViewportStates[arg0];

    viewport->overlayActive = 1;
    viewport->overlayR = arg1;
    viewport->overlayG = arg2;
    viewport->overlayB = arg3;
}

void enableViewportClear(s32 arg0) {
    gViewportStates[arg0].clearFramebuffer = 1;
}
