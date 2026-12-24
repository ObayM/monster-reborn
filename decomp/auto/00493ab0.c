#include "../decomp.h"

/* initializes the local window info and creates/activates the window for the context at self-4 */
GAME_FN(0x493ab0, THISCALL, void, Window_Setup_493ab0, (uint8_t *self))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *ctx = self - 4;
    uint32_t *vt;
    uint32_t p;
    uint32_t p14;
    uint8_t v;
    uint8_t *q;

    vt = *(uint32_t **)ctx;
    if (CALL_THIS(vt[4], ctx) != 0)
        return;

    *(volatile uint8_t *)(frame + 0x10) = ORIG_STACK(uint8_t, 0xf);
    CALL_THIS(0x402850, (uint32_t *)(frame + 0x10), 0);

    *(volatile uint8_t *)(frame + 0x20) = ORIG_STACK(uint8_t, 0xf);
    CALL_THIS(0x402850, (uint32_t *)(frame + 0x20), 0);

    *(volatile uint32_t *)(frame + 0x38) = 0x10ca0000u;

    vt = *(uint32_t **)ctx;
    if (CALL_THIS(vt[5], ctx, (uint8_t *)(frame + 0x10)) != 0) {
        CALL_THIS(0x402850, (uint32_t *)(frame + 0x20), 1);
        p = *(volatile uint32_t *)(frame + 0x14);
        if (p != 0) {
            q = (uint8_t *)(p - 1);
            v = *q;
            if (v == 0 || v == 0xff)
                CALL_CDECL(0x54a2d0, q);
            else
                *q = (uint8_t)(v - 1);
        }
        return;
    }

    if (CALL_THIS(0x566850, self + 0x10, (uint8_t *)(frame + 0x10), 0) != 0) {
        CALL_THIS(0x402850, (uint32_t *)(frame + 0x20), 1);
        CALL_THIS(0x402850, (uint32_t *)(frame + 0x10), 1);
        return;
    }

    vt = *(uint32_t **)ctx;
    if (CALL_THIS(vt[6], ctx) != 0) {
        CALL_THIS(0x402850, (uint32_t *)(frame + 0x20), 1);
        p = *(volatile uint32_t *)(frame + 0x14);
        if (p != 0) {
            q = (uint8_t *)(p - 1);
            v = *q;
            if (v == 0 || v == 0xff)
                CALL_CDECL(0x54a2d0, q);
            else
                *q = (uint8_t)(v - 1);
        }
        return;
    }

    CALL_CDECL(0x4942c0, ctx);
    CALL_CDECL(0x493fe0, ctx);

    *(volatile uint8_t *)(self + 0x80) = 1;
    vt = *(uint32_t **)ctx;
    CALL_THIS(vt[3], ctx);
    *(volatile uint8_t *)(self + 0x80) = 0;

    vt = *(uint32_t **)ctx;
    CALL_THIS(vt[7], ctx);

    CALL_STD(GAME_VAR(uint32_t, 0x5da250), *(uint32_t *)(self + 0x18), 2, 0, 0);

    CALL_CDECL(0x494000, ctx);
    CALL_CDECL(0x4944d0, ctx);
    CALL_THIS(0x493e30, ctx);

    p = *(volatile uint32_t *)(frame + 0x24);
    if (p != 0) {
        q = (uint8_t *)(p - 1);
        v = *q;
        if (v == 0 || v == 0xff)
            CALL_CDECL(0x54a2d0, q);
        else
            *q = (uint8_t)(v - 1);
    }

    p14 = *(volatile uint32_t *)(frame + 0x14);
    *(volatile uint32_t *)(frame + 0x24) = 0;
    *(volatile uint32_t *)(frame + 0x28) = 0;
    *(volatile uint32_t *)(frame + 0x2c) = 0;

    if (p14 != 0) {
        q = (uint8_t *)(p14 - 1);
        v = *q;
        if (v == 0 || v == 0xff)
            CALL_CDECL(0x54a2d0, q);
        else
            *q = (uint8_t)(v - 1);
    }
}
