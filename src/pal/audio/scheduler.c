/* PAL copy: verified C and PAL assembly; consolidate after the whole file matches. */
#include "game/audio/audio_engine_internal.h"

#pragma weak schedulerThreadEntry = schedulerThreadMain

u16 gRetraceCounter = 0;
s32 gSchedulerYieldResult = 0;
s32 gSchedulerYieldRequested = 0;
s32 gSchedulerStartupRetraceCount = 0;

u8 gSchedulerThreadStack[0x2000];
u8 gSchedulerSwapBufferThreadStack[0x2000];
s32 gSchedulerRspTaskState;
u8 gSchedulerRdpTaskActive;

/* Client notifications may wait for outstanding RDP work; they do not count
 * refreshes directly. The game thread alternates updates on these messages. */
// IDO code generation for this function is sensitive to source line layout.
// clang-format off

// clang-format on

// clang-format off
#pragma GLOBAL_ASM("asm.pal/nonmatchings/pal/audio/scheduler/func_8009C090.s")
// clang-format on

OSMesgQueue *getSchedulerAudioTaskQueue(SchedulerState *scheduler) {
    return &scheduler->messageQueue;
}

OSMesgQueue *getSchedulerGraphicsTaskQueue(SchedulerState *scheduler) {
    return &scheduler->eventQueue;
}

// clang-format off
#pragma GLOBAL_ASM("asm.pal/nonmatchings/pal/audio/scheduler/func_8009C27C.s")
// clang-format on

void tryStartPendingRdpTask(SchedulerState *arg0) {
    if (gSchedulerRdpTaskActive == 0) {
        if (osRecvMesg(&arg0->messageQueue, (OSMesg *)&arg0->curRDPTask, 0) != -1) {
            osWritebackDCacheAll();
            gSchedulerRdpTaskActive = 1;
            gSchedulerYieldResult = 0;
            *(volatile unsigned int *)&gSchedulerYieldRequested = 0;
            if (gSchedulerRspTaskState & 1) {
                *(volatile unsigned int *)&gSchedulerYieldRequested = 1;
                osSpTaskYield();
            } else {
                startCurrentRdpTask(arg0);
            }
        }
    }
}

void startCurrentRdpTask(SchedulerState *arg0) {
    if (gSchedulerYieldRequested != 0) {
        gSchedulerYieldRequested = 0;
        if (osSpTaskYielded(&arg0->curRSPTask->rspTask) != 0) {
            gSchedulerYieldResult = 1;
        } else {
            gSchedulerYieldResult = 2;
        }
    }
    gSchedulerRspTaskState |= 2;
    osWritebackDCacheAll();
    osSpTaskLoad(&arg0->curRDPTask->rspTask);
    osSpTaskStartGo(&arg0->curRDPTask->rspTask);
}

void finishCurrentRdpTask(SchedulerState *arg0) {
    OSMesg msg;

    msg = 0;
    osWritebackDCacheAll();
    if (gSchedulerYieldResult == 1) {
        osSpTaskLoad(&arg0->curRSPTask->rspTask);
        osSpTaskStartGo(&arg0->curRSPTask->rspTask);
    } else if (gSchedulerYieldResult == 2) {
        gSchedulerRspTaskState &= ~1;
        osSendMesg(&arg0->queue14C, &msg, OS_MESG_BLOCK);
    }
    osSendMesg(arg0->curRDPTask->doneQueue, arg0->curRDPTask->doneMsg, OS_MESG_BLOCK);
    gSchedulerRdpTaskActive = 0;
}

// clang-format off
#pragma GLOBAL_ASM("asm.pal/nonmatchings/pal/audio/scheduler/func_8009C720.s")
// clang-format on

void addSchedulerClient(SchedulerState *arg0, SchedulerClient *arg1, OSMesgQueue *arg2) {
    s32 prev = osSetIntMask(1);
    arg1->queue = arg2;
    arg1->next = arg0->clients;
    arg0->clients = arg1;
    osSetIntMask(prev);
}

void removeSchedulerClient(SchedulerState *arg0, SchedulerClient *arg1) {
    SchedulerClient *node;
    SchedulerClient *prev;
    s32 mask;

    node = arg0->clients;
    prev = NULL;
    mask = osSetIntMask(1);
    if (node != NULL) {
        do {
            if (node == arg1) {
                if (prev != NULL) {
                    prev->next = arg1->next;
                } else {
                    arg0->clients = arg1->next;
                }
                break;
            }
            prev = node;
            node = node->next;
        } while (node != NULL);
    }
    osSetIntMask(mask);
}

void notifySchedulerClients(SchedulerState *arg0, s32 arg1) {
    SchedulerClient *node = arg0->clients;
    while (node != NULL) {
        osSendMesg(node->queue, (OSMesg)arg1, OS_MESG_NOBLOCK);
        node = node->next;
    }
}

void waitForFramebufferAvailable(SchedulerState *arg0, SchedulerTask *arg1) {
    OSMesg msg;
    SchedulerClient node;
    void *framebuffer;
    OSMesgQueue *queue;

    msg = 0;
    framebuffer = arg1->framebuffer;
    while ((osViGetCurrentFramebuffer() == framebuffer) || (osViGetNextFramebuffer() == framebuffer)) {
        queue = &arg0->framebufferQueue;
        addSchedulerClient(arg0, &node, queue);
        osRecvMesg(queue, &msg, 1);
        removeSchedulerClient(arg0, &node);
    }
}

void waitForNextFramebufferEvent(SchedulerState *arg0) {
    OSMesg msg;
    SchedulerClient node;

    msg = 0;
    addSchedulerClient(arg0, &node, &arg0->framebufferQueue);
    osRecvMesg(&arg0->framebufferQueue, &msg, 1);
    removeSchedulerClient(arg0, &node);
}
