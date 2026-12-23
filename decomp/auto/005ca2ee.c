#include "../decomp.h"

static uint32_t ld32(uint32_t a) { return *(uint32_t *)(uintptr_t)a; }
static void st32(uint32_t a, uint32_t v) { *(uint32_t *)(uintptr_t)a = v; }
static uint8_t ld8(uint32_t a) { return *(uint8_t *)(uintptr_t)a; }
static void st8(uint32_t a, uint8_t v) { *(uint8_t *)(uintptr_t)a = v; }

static uint32_t sar4(uint32_t x)
{
    return (x >> 4) | ((x & 0x80000000u) ? 0xf0000000u : 0u);
}

static void bucket_clear(uint32_t arena, uint32_t base, uint32_t page, uint32_t idx)
{
    if (idx < 0x20u) {
        uint32_t mask = ~(0x80000000u >> (idx & 31u));
        uint32_t slot = base + page * 4u + 0x44u;
        st32(slot, ld32(slot) & mask);
        uint8_t v = (uint8_t)(ld8(base + idx + 4u) - 1u);
        st8(base + idx + 4u, v);
        if (v == 0)
            st32(arena, ld32(arena) & mask);
    } else {
        uint32_t mask = ~(0x80000000u >> ((idx - 0x20u) & 31u));
        uint32_t slot = base + page * 4u + 0xc4u;
        st32(slot, ld32(slot) & mask);
        uint8_t v = (uint8_t)(ld8(base + idx + 4u) - 1u);
        st8(base + idx + 4u, v);
        if (v == 0)
            st32(arena + 4u, ld32(arena + 4u) & mask);
    }
}

static void bucket_set(uint32_t arena, uint32_t base, uint32_t page, uint32_t idx)
{
    uint8_t old = ld8(base + idx + 4u);
    st8(base + idx + 4u, (uint8_t)(old + 1u));
    if (idx < 0x20u) {
        if (old == 0)
            st32(arena, ld32(arena) | (0x80000000u >> (idx & 31u)));
        uint32_t slot = base + page * 4u + 0x44u;
        st32(slot, ld32(slot) | (0x80000000u >> (idx & 31u)));
    } else {
        uint32_t sh = (idx - 0x20u) & 31u;
        if (old == 0)
            st32(arena + 4u, ld32(arena + 4u) | (0x80000000u >> sh));
        uint32_t slot = base + page * 4u + 0xc4u;
        st32(slot, ld32(slot) | (0x80000000u >> sh));
    }
}

/* returns a block to the pool's free lists and releases its page when the group empties */
GAME_FN(0x5ca2ee, CDECLCALL, uint32_t, Pool_FreeBlock_5ca2ee, (uint32_t arena, uint32_t block))
{
    uint32_t base = ld32(arena + 0x10u);
    uint32_t page = (block - ld32(arena + 0xcu)) >> 15;
    uint32_t d = block - 4u;
    uint32_t ebx = ld32(d) - 1u;
    uint32_t u7 = ld32(d - 4u);
    uint32_t listbase = base + page * 0x204u + 0x144u;
    uint32_t ecx0 = ld32(d + ebx);

    if ((ecx0 & 1u) == 0) {
        uint32_t idx = sar4(ecx0) - 1u;
        if (idx > 0x3fu)
            idx = 0x3fu;

        if (ld32(d + ebx + 4u) == ld32(d + ebx + 8u))
            bucket_clear(arena, base, page, idx);

        uint32_t t8 = ld32(d + ebx + 8u);
        uint32_t t4 = ld32(d + ebx + 4u);
        st32(t8 + 4u, t4);
        t4 = ld32(d + ebx + 4u);
        t8 = ld32(d + ebx + 8u);
        ebx += ecx0;
        st32(t4 + 8u, t8);
    }

    uint32_t edi = sar4(ebx) - 1u;
    if (edi > 0x3fu)
        edi = 0x3fu;

    uint32_t flag = u7 & 1u;
    uint32_t idxprev = 0;
    uint32_t edx_node = d;

    if (flag == 0) {
        d -= u7;
        idxprev = sar4(u7) - 1u;
        if (idxprev > 0x3fu)
            idxprev = 0x3fu;

        ebx += u7;
        edi = sar4(ebx) - 1u;
        if (edi > 0x3fu)
            edi = 0x3fu;

        if (idxprev != edi) {
            if (ld32(d + 4u) == ld32(d + 8u))
                bucket_clear(arena, base, page, idxprev);

            uint32_t t8 = ld32(d + 8u);
            uint32_t t4 = ld32(d + 4u);
            st32(t8 + 4u, t4);
            t4 = ld32(d + 4u);
            t8 = ld32(d + 8u);
            st32(t4 + 8u, t8);
        }
        edx_node = d;
    }

    if (flag != 0 || idxprev != edi) {
        uint32_t head = listbase + edi * 8u;
        uint32_t prev = ld32(head + 4u);
        st32(edx_node + 4u, prev);
        st32(edx_node + 8u, head);
        st32(head + 4u, edx_node);
        uint32_t p = ld32(edx_node + 4u);
        st32(p + 8u, edx_node);

        if (ld32(edx_node + 4u) == ld32(edx_node + 8u))
            bucket_set(arena, base, page, edi);
    }

    st32(edx_node, ebx);
    st32(edx_node + ebx - 4u, ebx);

    uint32_t count = ld32(listbase) - 1u;
    st32(listbase, count);
    if (count != 0)
        return listbase;

    uint32_t p = GAME_VAR(uint32_t, 0xa596f0);
    if (p != 0) {
        uint32_t e8 = GAME_VAR(uint32_t, 0xa596e8);
        CALL_STD(GAME_VAR(uint32_t, 0x5da0ec), (e8 << 15) + ld32(p + 0xcu), 0x8000u, 0x4000u);

        e8 = GAME_VAR(uint32_t, 0xa596e8);
        p = GAME_VAR(uint32_t, 0xa596f0);
        st32(p + 8u, ld32(p + 8u) | (0x80000000u >> (e8 & 31u)));

        p = GAME_VAR(uint32_t, 0xa596f0);
        e8 = GAME_VAR(uint32_t, 0xa596e8);
        st32(ld32(p + 0x10u) + e8 * 4u + 0xc4u, 0u);

        p = GAME_VAR(uint32_t, 0xa596f0);
        uint32_t data = ld32(p + 0x10u);
        st8(data + 0x43u, (uint8_t)(ld8(data + 0x43u) - 1u));

        p = GAME_VAR(uint32_t, 0xa596f0);
        data = ld32(p + 0x10u);
        if (ld8(data + 0x43u) == 0) {
            st32(p + 4u, ld32(p + 4u) & 0xfffffffeu);
            p = GAME_VAR(uint32_t, 0xa596f0);
        }

        if (ld32(p + 8u) == 0xffffffffu) {
            CALL_STD(GAME_VAR(uint32_t, 0x5da0ec), ld32(p + 0xcu), 0u, 0x8000u);

            p = GAME_VAR(uint32_t, 0xa596f0);
            CALL_STD(GAME_VAR(uint32_t, 0x5da168), GAME_VAR(uint32_t, 0xa596fc),
                     0u, ld32(p + 0x10u));

            uint32_t f4 = GAME_VAR(uint32_t, 0xa596f4);
            uint32_t f8 = GAME_VAR(uint32_t, 0xa596f8);
            uint32_t scaled = (f4 * 5u) * 4u;
            uint32_t p2 = GAME_VAR(uint32_t, 0xa596f0);
            uint32_t bytes = scaled - p2 + f8 - 0x14u;
            CALL_CDECL(0x5c38c0, p2, p2 + 0x14u, bytes);

            GAME_VAR(uint32_t, 0xa596f4) -= 1u;
            uint32_t ret = arena;
            if (ret > GAME_VAR(uint32_t, 0xa596f0))
                ret -= 0x14u;
            GAME_VAR(uint32_t, 0xa596ec) = GAME_VAR(uint32_t, 0xa596f8);
            GAME_VAR(uint32_t, 0xa596f0) = ret;
            GAME_VAR(uint32_t, 0xa596e8) = page;
            return ret;
        }
    }

    GAME_VAR(uint32_t, 0xa596f0) = arena;
    GAME_VAR(uint32_t, 0xa596e8) = page;
    return arena;
}
