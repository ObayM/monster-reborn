#include "../decomp.h"

typedef struct JobNode JobNode;
typedef struct QueueObj QueueObj;

struct JobNode {
    uint32_t f0;    /* 0x00 */
    uint32_t f4;    /* 0x04 */
    uint32_t f8;    /* 0x08 */
    uint32_t fc;    /* 0x0c */
    uint32_t f10;   /* 0x10 */
    uint32_t f14;   /* 0x14 */
    JobNode *next;  /* 0x18 */
};
_Static_assert(offsetof(JobNode, f10) == 0x10 && offsetof(JobNode, f14) == 0x14 &&
               offsetof(JobNode, next) == 0x18, "JobNode");

struct QueueObj {
    uint32_t f0;              /* 0x00 */
    uint32_t iface;           /* 0x04 */
    uint32_t crit[6];         /* 0x08 CRITICAL_SECTION */
    uint8_t  pad_20[0x28];    /* 0x20 */
    char     path[0x104];     /* 0x48 */
    uint8_t  pad_14c[0x108];  /* 0x14c */
    JobNode  sentinel;        /* 0x254 */
    uint8_t  pad_270[0x8];    /* 0x270 */
    uint32_t f278;            /* 0x278 */
    uint32_t f27c;            /* 0x27c */
    uint32_t f280;            /* 0x280 */
    uint32_t out;             /* 0x284 */
};
_Static_assert(offsetof(QueueObj, iface) == 0x04 && offsetof(QueueObj, crit) == 0x08 &&
               offsetof(QueueObj, path) == 0x48 && offsetof(QueueObj, sentinel) == 0x254 &&
               offsetof(QueueObj, f278) == 0x278 && offsetof(QueueObj, f280) == 0x280 &&
               offsetof(QueueObj, out) == 0x284, "QueueObj");

typedef struct LocalDesc {
    uint32_t size;    /* 0x00 */
    uint32_t flags;   /* 0x04 */
    void    *buf;     /* 0x08 */
    uint32_t pad[3];  /* 0x0c */
} LocalDesc;
_Static_assert(offsetof(LocalDesc, buf) == 0x08, "LocalDesc");

/* finds the queued job with the given id, copies its path and locks a buffer through the interface */
GAME_FN(0x4013d0, THISCALL, int32_t, Queue_StartJob_4013d0, (QueueObj *self, uint32_t param_2, uint32_t param_3)) {
    uint16_t buf[0x104];
    LocalDesc desc;
    JobNode *sent = &self->sentinel;
    JobNode *node;
    uint32_t iface;
    int32_t hr;

    (void)param_2;
    self->f278 = 0;
    CALL_STD(GAME_VAR(uint32_t, 0x5da1fc), (uint32_t)&self->crit);

    node = sent->next;
    while (node != sent && !(node->f10 != 0 && node->f14 == param_3))
        node = node->next;

    if (node == sent) {
        hr = (int32_t)0x80004005;
    } else {
        self->f280 = 1;
        CALL_CDECL(0x401d10, (uint32_t)buf, (uint32_t)self->path, 0x104);
        desc.size = 0x18;
        desc.flags = 1;
        desc.buf = buf;
        desc.pad[0] = 0;
        desc.pad[1] = 0;
        desc.pad[2] = 0;
        iface = self->iface;
        hr = (int32_t)CALL_STD(*(uint32_t *)(*(uint32_t *)iface + 0x50), iface,
                               (uint32_t)&desc, 0, 0, 0x80000000);
        if (hr >= 0) {
            hr = (int32_t)CALL_STD(*(uint32_t *)(*(uint32_t *)iface + 0x18), iface,
                                   node->f0, node->f4, node->f8,
                                   0, 0, 0, 0, 0, 0,
                                   (uint32_t)&self->out, 1);
            if (hr >= 0 || hr == (int32_t)0x8000000a)
                hr = 0;
        }
    }

    CALL_STD(GAME_VAR(uint32_t, 0x5da1f8), (uint32_t)&self->crit);
    return hr;
}
