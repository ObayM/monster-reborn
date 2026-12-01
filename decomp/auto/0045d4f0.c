#include "../decomp.h"

static inline uint32_t entry_reg_45d4f0(int off) {
    uint32_t v;
    __asm__ volatile("movl %%fs:0x1ff0,%0\n\tmovl (%0,%1),%0" : "=&r"(v) : "r"(off));
    return v;
}

/* MSVC6 STL set/map insert_unique: inserts key if unique (or always if multi-tree), returns pair<iterator,bool> in out */
GAME_FN(0x45d4f0, THISCALL, uint32_t *, Set_InsertUnique_45d4f0, (uint32_t this_, uint32_t *out, uint32_t *keyp)) {
    uint32_t ebx_in, ebp_in, esi_in, edi_in;
    uint32_t hdr;
    __asm__ volatile("" : "=b"(ebx_in));
    ebp_in = *(uint32_t *)__builtin_frame_address(0);
    esi_in = entry_reg_45d4f0(-8);
    edi_in = entry_reg_45d4f0(-12);
    ORIG_STACK(uint32_t, 0xc) = ebx_in;
    ORIG_STACK(uint32_t, 8) = ebp_in;
    ORIG_STACK(uint32_t, 4) = esi_in;
    ORIG_STACK(uint32_t, 0) = edi_in;
    hdr = FIELD(uint32_t, this_, 4);
    uint32_t esi = FIELD(uint32_t, hdr, 4);
    uint32_t edi = hdr;
    uint8_t bl = 1;
    uint32_t *eaxp;
    uint32_t lock = (uint32_t)&ORIG_STACK(uint32_t, 0x14);
    uint32_t keyslot = (uint32_t)&ORIG_STACK(uint32_t, 0x24);
    uint32_t itslot = (uint32_t)&ORIG_STACK(uint32_t, 0x10);

    CALL_THIS(0x5c1e2d, lock);
    ORIG_STACK(uint32_t, -4) = 0x45d50a;
    {
        uint32_t nil = GAME_VAR(uint32_t, 0x5f3338);
        if (esi != nil) {
            uint32_t key = *keyp;
            do {
                uint32_t nk = FIELD(uint32_t, esi, 0xc);
                edi = esi;
                bl = (key < nk) ? 1 : 0;
                if (bl) {
                    esi = FIELD(uint32_t, esi, 0);
                } else {
                    esi = FIELD(uint32_t, esi, 8);
                }
            } while (esi != nil);
        }
    }
    CALL_CDECL(0x5c1ec9);
    ORIG_STACK(uint32_t, -4) = 0x45d53c;

    if (FIELD(uint8_t, this_, 8) != 0) {
        eaxp = (uint32_t *)CALL_THIS(0x45dd00, this_, keyslot, esi, edi, (uint32_t)keyp);
        ORIG_STACK(uint32_t, -20) = 0x45d556;
        ORIG_STACK(uint8_t, 0x18) = 1;
        out[0] = *eaxp;
        out[1] = ORIG_STACK(uint32_t, 0x18);
        return out;
    }

    ORIG_STACK(uint32_t, 0x10) = edi;
    if (bl) {
        if (edi == FIELD(uint32_t, FIELD(uint32_t, this_, 4), 0)) {
            eaxp = (uint32_t *)CALL_THIS(0x45dd00, this_, keyslot, esi, edi, (uint32_t)keyp);
        ORIG_STACK(uint32_t, -20) = 0x45d598;
            ORIG_STACK(uint8_t, 0x18) = 1;
            out[0] = *eaxp;
            out[1] = ORIG_STACK(uint32_t, 0x18);
            return out;
        }
        CALL_THIS(0x45e0b0, itslot);
        ORIG_STACK(uint32_t, -4) = 0x45d5bf;
    }

    if (FIELD(uint32_t, ORIG_STACK(uint32_t, 0x10), 0xc) < *keyp) {
        eaxp = (uint32_t *)CALL_THIS(0x45dd00, this_, keyslot, esi, edi, (uint32_t)keyp);
        ORIG_STACK(uint32_t, -20) = 0x45d5dd;
        ORIG_STACK(uint8_t, 0x18) = 1;
        out[0] = *eaxp;
        out[1] = ORIG_STACK(uint32_t, 0x18);
        return out;
    }

    ORIG_STACK(uint8_t, 0x18) = 0;
    out[0] = ORIG_STACK(uint32_t, 0x10);
    out[1] = ORIG_STACK(uint32_t, 0x18);
    return out;
}
