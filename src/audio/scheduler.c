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

void initScheduler(SchedulerState *scheduler, u8 viModeIndex, u8 retraceInterval) {
    scheduler->curRSPTask = 0;
    scheduler->curRDPTask = 0;
    scheduler->clients = 0;
    scheduler->doAudio = 1;
    scheduler->doAudio = scheduler->doAudio & 0xFFFFFFFFFFFFFFFF;
    scheduler->unk0 = 1;
    scheduler->unk2 = 3;
    gSchedulerYieldResult = 0;
    gSchedulerYieldRequested = 0;
    gSchedulerRspTaskState = 0;
    gSchedulerRdpTaskActive = 0;
    osCreateMesgQueue(&scheduler->retraceQueue, scheduler->retraceMsgs, 0x20);
    osCreateMesgQueue(&scheduler->queue1A4, scheduler->msgs1BC, 0x10);
    osCreateMesgQueue(&scheduler->eventQueue, scheduler->eventMsgs, 0x10);
    osCreateMesgQueue(&scheduler->messageQueue, scheduler->messageMsgs, 0x10);
    osCreateMesgQueue(&scheduler->framebufferQueue, scheduler->framebufferMsgs, 0x10);
    osCreateMesgQueue(&scheduler->queue14C, scheduler->msgs164, 0x10);
    osCreateViManager(0xFE);
    osViSetMode(&osViModeTable[viModeIndex]);
#if defined(VERSION_PAL)
    osViSetXScale(0.966f);
    osViSetYScale(0.805f);
#endif
    osViBlack(1);
    osViSetEvent(&scheduler->retraceQueue, (OSMesg)0x29A, retraceInterval);
    osSetEventMesg(4, &scheduler->retraceQueue, (OSMesg)0x29B);
    osSetEventMesg(0xE, &scheduler->retraceQueue, (OSMesg)0x29D);
    osSetEventMesg(9, &scheduler->queue1A4, (OSMesg)0x29C);
    osCreateThread(
        &scheduler->thread258,
        6,
        schedulerThreadEntry,
        scheduler,
        gSchedulerThreadStack + sizeof(gSchedulerThreadStack),
        0x78
    );
    osStartThread(&scheduler->thread258);
    osCreateThread(
        &scheduler->thread408,
        5,
        (void (*)(void *))schedulerSwapBufferThreadMain,
        scheduler,
        gSchedulerSwapBufferThreadStack + sizeof(gSchedulerSwapBufferThreadStack),
        0x64
    );
    osStartThread(&scheduler->thread408);
}

OSMesgQueue *getSchedulerAudioTaskQueue(SchedulerState *scheduler) {
    return &scheduler->messageQueue;
}

OSMesgQueue *getSchedulerGraphicsTaskQueue(SchedulerState *scheduler) {
    return &scheduler->eventQueue;
}

/* Client notifications may wait for outstanding RDP work; they do not count
 * refreshes directly. The game thread alternates updates on these messages. */
// IDO code generation for this function is sensitive to source line layout.
// clang-format off
void schedulerThreadMain(SchedulerState *arg0) {
    s32 started;
    s32 delayedStart;
    s32 pendingAudio;
#if defined(VERSION_PAL)
    s32 changeVideoMode;
    OSMesg msg;
#else
    SchedulerThreadMainLocals locals;
#endif

    started = 0;
    delayedStart = 0;
    pendingAudio = 0;
#if defined(VERSION_PAL)
    changeVideoMode = 1;
    msg = NULL;
#else
    locals.msg = NULL;
#endif
    gSchedulerStartupRetraceCount = 0;
#if defined(VERSION_PAL)
loop: \
    osRecvMesg(&arg0->retraceQueue, &msg, 1); \
    switch ((s32)msg) { \
        case 0x29A: \
            gRetraceCounter = gRetraceCounter + 1; \
            gRetraceCounter = gRetraceCounter & 0xFFF; \
            if ((started == 0) || (gSchedulerStartupRetraceCount < (0, 0x16))) { \
                tryStartPendingRdpTask(arg0); \
                pendingAudio = pendingAudio * 0; \
                if (gSchedulerRdpTaskActive != 0) { \
                    pendingAudio = 1;
#else
    locals.queue = &arg0->retraceQueue; \
loop: \
    osRecvMesg(locals.queue, &locals.msg, 1); \
    switch ((s32)locals.msg) { \
        case 0x29A: \
            gRetraceCounter = gRetraceCounter + 1; \
            gRetraceCounter = gRetraceCounter & 0xFFF; \
            if ((started == 0) || (gSchedulerStartupRetraceCount < (0, 0x16))) { \
                tryStartPendingRdpTask(arg0); \
                pendingAudio = pendingAudio * 0; \
                if (gSchedulerRdpTaskActive != 0) { \
                    pendingAudio = 1;
#endif
                } else {
                    notifySchedulerClients(arg0, (s32)arg0);
                }
#if defined(VERSION_PAL)
            } else if (changeVideoMode != 0) {
                changeVideoMode = 0;
                osViSetMode(&osViModeTable[16]);
#else
            } else {
#endif
                osViBlack(1);
            }
            if ((started != 0) && (gSchedulerStartupRetraceCount < 0x16)) {
                gSchedulerStartupRetraceCount += 1;
            }
            break;

        case 0x29B:
            if (gSchedulerRspTaskState & 2) {
                gSchedulerRspTaskState &= ~2;
                finishCurrentRdpTask(arg0);
                if (pendingAudio != 0) {
                    pendingAudio = 0;
                    notifySchedulerClients(arg0, (s32)arg0);
                }
                if (delayedStart != 0) {
                    delayedStart = 0;
                    osWritebackDCacheAll();
                    gSchedulerRspTaskState |= 1;
                    osSpTaskLoad(&arg0->curRSPTask->rspTask);
                    osSpTaskStartGo(&arg0->curRSPTask->rspTask);
                }
            } else if (gSchedulerRspTaskState & 1) {
                if (gSchedulerYieldRequested != 0) {
                    startCurrentRdpTask(arg0);
                } else {
                    gSchedulerRspTaskState &= ~1;
                    osSendMesg(&arg0->queue14C, (OSMesg)arg0, OS_MESG_BLOCK);
                }
            }
            break;

        case 1:
            if (gSchedulerRdpTaskActive == 0) {
                osWritebackDCacheAll();
                gSchedulerRspTaskState |= 1;
                osSpTaskLoad(&arg0->curRSPTask->rspTask);
                osSpTaskStartGo(&(*arg0).curRSPTask->rspTask);
            } else {
                delayedStart = 1;
            }
            break;

        case 0x29D:
            started = 1;
            notifySchedulerClients(arg0, (s32)&arg0->unk2);
            break;
    }
    goto loop;
}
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

void schedulerSwapBufferThreadMain(SchedulerState *scheduler) {
    OSMesg msg;
    SchedulerTask *task;
    void *framebuffer;
    s16 retrace;

    msg = NULL;
    while (1) {
        osRecvMesg(&scheduler->eventQueue, (OSMesg *)&scheduler->curRSPTask, OS_MESG_BLOCK);
        waitForFramebufferAvailable(scheduler, scheduler->curRSPTask);
        osSendMesg(&scheduler->retraceQueue, (OSMesg)1, OS_MESG_BLOCK);
        osRecvMesg(&scheduler->queue14C, &msg, OS_MESG_BLOCK);
        osRecvMesg(&scheduler->queue1A4, &msg, OS_MESG_BLOCK);

        task = scheduler->curRSPTask;
        if (task->flags & 0x40) {
            framebuffer = task->framebuffer;
            retrace = task->retrace;
            osSendMesg(task->doneQueue, task->doneMsg, OS_MESG_BLOCK);
            while (((gRetraceCounter - retrace) & 0xFFF) > 0x800) {
                waitForNextFramebufferEvent(scheduler);
            }
            if (scheduler->doAudio != 0) {
                osViBlack(0);
                scheduler->doAudio = 0;
            }
            osViSwapBuffer(framebuffer);
        }
    }
}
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
