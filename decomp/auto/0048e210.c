#include "../decomp.h"

/* Handles a stage transition: either triggers the tutorial file path or finishes the stage. */
GAME_FN(0x48e210, THISCALL, void, Stage_LoadOrFinish_48e210, (uint32_t self, uint32_t param_2)) {
    uint32_t vt;
    uint32_t r;
    int32_t idx;
    int32_t total;

    if (FIELD(int32_t, self, 0x14) < 0x100) {
        CALL_STD(0x48e200, param_2);
        return;
    }

    CALL_THIS(0x48ddd0, self);
    CALL_THIS(0x48dfb0, self);
    CALL_CDECL(0x45d040, 1);

    vt = FIELD(uint32_t, self, 0xa8);
    r = CALL_THIS(FIELD(uint32_t, vt, 4), self + 0xa8);
    FIELD(uint32_t, self, 0x190) = r & 0xff;

    vt = FIELD(uint32_t, param_2, 0);
    r = CALL_THIS(0x417f40, self + 0x1c, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0xc), param_2, r, 0, 0, 0, 0, 0);

    CALL_THIS(0x48e0b0, self, param_2);
    CALL_CDECL(0x45d170, param_2, 1);

    {
        uint32_t ctrl = FIELD(uint32_t, self, 0xc);
        r = CALL_THIS(0x5664a0, ctrl + 0x410, 6);
    }

    if ((r & 0xff) == 0) {
        uint32_t ctrl = FIELD(uint32_t, self, 0xc);
        vt = FIELD(uint32_t, ctrl + 0x248, 0);
        r = CALL_THIS(FIELD(uint32_t, vt, 0x2c), ctrl + 0x248);
    }
    if ((r & 0xff) == 0) {
        return;
    }

    idx = FIELD(int32_t, self, 0x10);
    total = FIELD(int32_t, self, 0x18);

    if (idx < 0 || idx >= total) {
        uint32_t ctrl;
        uint32_t edi;

        if (idx != total) {
            return;
        }

        ctrl = FIELD(uint32_t, self, 0xc);
        edi = ctrl + 0x38c;

        if (FIELD(uint32_t, edi, 0x18) == 0) {
            uint32_t created = CALL_CDECL(0x54d760);
            uint32_t ebp = edi + 0x14;

            vt = FIELD(uint32_t, ebp, 0);
            CALL_THIS(FIELD(uint32_t, vt, 4), ebp);

            if (created != 0) {
                FIELD(uint32_t, edi, 0x18) = created;
                FIELD(uint32_t, edi, 0x20) = ebp;
                FIELD(uint32_t, edi, 0x1c) = ebp;
            }

            {
                uint32_t ob = FIELD(uint32_t, edi, 0x18);
                vt = FIELD(uint32_t, ob, 0);
                CALL_THIS(FIELD(uint32_t, vt, 0x68), ob, 0x320, 0x258, 0);
                FIELD(uint8_t, FIELD(uint32_t, edi, 0x18), 0x7a) = 1;
            }
        }

        {
            uint32_t ob = FIELD(uint32_t, edi, 0x18);
            vt = FIELD(uint32_t, ob, 0);
            CALL_THIS(FIELD(uint32_t, vt, 0xc), ob, param_2, 0, 0, 0, 0, 0);
        }

        ctrl = FIELD(uint32_t, self, 0xc);
        CALL_THIS(0x55d4f0, ctrl + 0x38c, 0x4b, 0x10, 0, 0x100);

        {
            uint32_t ob = FIELD(uint32_t, self, 4);
            vt = FIELD(uint32_t, ob, 0);
            CALL_THIS(FIELD(uint32_t, vt, 0), ob, 2);
        }
        return;
    }

    vt = FIELD(uint32_t, self, 0xa8);
    if ((CALL_THIS(FIELD(uint32_t, vt, 4), self + 0xa8) & 0xff) != 0) {
        return;
    }

    {
        uint32_t str_buf[4] = {0, 0, 0, 0};
        uint8_t dl;
        uint32_t ch;
        uint32_t data;
        uint32_t ctrl;
        uint32_t menu;

        *(uint8_t *)str_buf = (uint8_t)param_2;

        CALL_THIS(0x402850, (uint32_t)str_buf, 0);
        CALL_THIS(0x412b10, (uint32_t)str_buf, 0x5ec89c, __builtin_strlen((char *)0x5ec89c));

        dl = (uint8_t)(FIELD(uint8_t, self, 0x10) + 0x31);
        ch = (param_2 & 0xffffff00u) | (uint32_t)dl;
        CALL_THIS(0x43c200, (uint32_t)str_buf, 1, ch);

        CALL_THIS(0x4028a0, (uint32_t)str_buf, 0x5ebaf8, __builtin_strlen((char *)0x5ebaf8));

        data = FIELD(uint32_t, (uint32_t)str_buf, 4);
        if (data == 0) {
            data = 0x5da40c;
        }
        CALL_CDECL(0x44bee0, 6, data);

        ctrl = FIELD(uint32_t, self, 0xc);
        menu = CALL_THIS(0x411750, ctrl + 0x38c, 1);
        vt = FIELD(uint32_t, menu, 0);
        CALL_THIS(FIELD(uint32_t, vt, 0xc), menu, param_2, 0, 0, 0, 0, 0);

        ctrl = FIELD(uint32_t, self, 0xc);
        CALL_THIS(0x55d4f0, ctrl + 0x38c, 0x13, 0x10, 0, 0x100);

        {
            uint32_t ob = FIELD(uint32_t, self, 4);
            vt = FIELD(uint32_t, ob, 0);
            CALL_THIS(FIELD(uint32_t, vt, 0), ob, 3);
        }

        CALL_THIS(0x402850, (uint32_t)str_buf, 1);
    }
}
