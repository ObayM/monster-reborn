#include "../decomp.h"

static uint32_t rd32_441620(uint32_t a) { return *(uint32_t *)(uintptr_t)a; }
static void wr32_441620(uint32_t a, uint32_t v) { *(uint32_t *)(uintptr_t)a = v; }

typedef struct Size2_441620 {
    int32_t halfW; /* 0x00 */
    int32_t halfH; /* 0x04 */
} Size2_441620;
_Static_assert(offsetof(Size2_441620, halfW) == 0 && offsetof(Size2_441620, halfH) == 4, "Size2_441620");

/* lays out a row of items using half-screen extents, passing the center size pair to a draw callback */
GAME_FN(0x441620, THISCALL, void, DiscardDialog_Draw, (uint32_t self, uint32_t arg)) {
    CALL(Dialog_Draw, self, arg);
    if (rd32_441620(self + 0x14) != 0)
        return;

    int32_t W = (int32_t)GAME_VAR(uint32_t, ADDR(CardArt_MiniWidth));
    int32_t H = (int32_t)GAME_VAR(uint32_t, ADDR(CardArt_MiniHeight));
    int32_t halfW = W / 2;
    int32_t halfH = H / 2;
    int32_t step = halfH;
    int32_t count = (int32_t)CALL(Discard_GetLeft);

    {
        uint32_t twoW = (uint32_t)W + (uint32_t)W;
        int32_t diff = (int32_t)(rd32_441620(self + 0x2c) - twoW);
        int32_t prod = (int32_t)((uint32_t)count * (uint32_t)halfH);
        if (diff < prod)
            step = diff / count;
    }
    if (count <= 0)
        return;

    uint32_t acc = 0;
    int32_t remaining = count;
    while (remaining != 0) {
        Size2_441620 size;
        size.halfW = halfW;
        size.halfH = halfH;

        uint32_t esi = acc;
        int32_t e2c = (int32_t)rd32_441620(self + 0x2c);
        esi -= (uint32_t)(e2c / 2);
        int32_t e1c = (int32_t)rd32_441620(self + 0x1c);
        esi += (uint32_t)e1c;
        esi += (uint32_t)W;

        uint32_t idx = 0;

        uint32_t R = (uint32_t)CardArt_MiniList;
        uint32_t obj = rd32_441620(R + 0x50);
        uint32_t objVt = rd32_441620(obj);
        CALL_THIS(rd32_441620(objVt), obj, (uint32_t)(uintptr_t)&idx);

        uint32_t rVt = rd32_441620(R);
        CALL_THIS(rd32_441620(rVt + 8), R, idx, 0xffffffffu);

        uint32_t arr = rd32_441620(R + 0x28);
        wr32_441620(arr + idx * 4u, 0);

        uint32_t argVt = rd32_441620(arg);
        int32_t e30 = (int32_t)rd32_441620(self + 0x30);
        int32_t e20 = (int32_t)rd32_441620(self + 0x20);
        uint32_t a1 = rd32_441620(rd32_441620(R + 0x60) + idx * 8u + 4u);
        uint32_t a3 = (uint32_t)e20 + ((uint32_t)(e30 / 2) - (uint32_t)(halfH / 2)) - 0x19u;
        esi -= (uint32_t)(halfW / 2);
        uint32_t a2 = esi;

        CALL_THIS(rd32_441620(argVt + 8), arg, a1, a2, a3, 0, (uint32_t)(uintptr_t)&size, 0);

        acc += (uint32_t)step;
        remaining--;
    }
}
