#include "../decomp.h"

/* creates the pending game object chosen by the mode in 0xa53770 and installs it on the manager at 0x5f3280 */
GAME_FN(0x5bf9c0, CDECLCALL, uint32_t, sub_5bf9c0, (void)) {
    uint32_t g = GAME_VAR(uint32_t, 0x5f3280);
    uint32_t cur = FIELD(uint32_t, g, 0x1308);
    uint32_t obj, name, v, flag;

    if (cur != 0 && FIELD(uint8_t, cur, 4) != 0) {
        return 1;
    }
    if (GAME_VAR(uint8_t, 0xa53774) == 0) {
        return 0;
    }
    switch (GAME_VAR(uint32_t, 0xa53770)) {
    case 0:
        obj = CALL_CDECL(0x54a1d0, 0x120);
        if (obj) {
            name = GAME_VAR(uint32_t, 0xa53764);
            if (!name) name = 0x5da40c;
            obj = CALL_THIS(0x43f120, obj, name);
        }
        break;
    case 2:
        obj = CALL_CDECL(0x54a1d0, 0x104);
        if (obj) {
            name = GAME_VAR(uint32_t, 0xa53764);
            if (!name) name = 0x5da40c;
            obj = CALL_THIS(0x43fd20, obj, name, 2, 0xffffffff);
        }
        break;
    case 3:
        obj = CALL_CDECL(0x54a1d0, 0x104);
        if (obj) {
            name = GAME_VAR(uint32_t, 0xa53764);
            if (!name) name = 0x5da40c;
            v = GAME_VAR(uint32_t, 0xa53758);
            obj = CALL_THIS(0x43fd20, obj, name, 3, v);
        }
        break;
    case 4:
        obj = CALL_CDECL(0x54a1d0, 0x194);
        if (obj) {
            name = GAME_VAR(uint32_t, 0xa53764);
            if (!name) name = 0x5da40c;
            obj = CALL_THIS(0x441c90, obj, name);
        }
        break;
    case 5:
        obj = CALL_CDECL(0x54a1d0, 0x1a0);
        if (obj) {
            name = GAME_VAR(uint32_t, 0xa53764);
            if (!name) name = 0x5da40c;
            v = GAME_VAR(uint32_t, 0xa53758);
            obj = CALL_THIS(0x442640, obj, name, v & 0xff, (v >> 8) & 0xff);
        }
        break;
    case 6:
        obj = CALL_CDECL(0x54a1d0, 0x25c);
        if (obj) {
            name = GAME_VAR(uint32_t, 0xa53764);
            if (!name) name = 0x5da40c;
            v = GAME_VAR(uint32_t, 0xa53758);
            flag = (v & 0xffff0000) == 0;
            v = CALL_CDECL(0x402460, v) & 0xffff;
            obj = CALL_THIS(0x4404e0, obj, name, v, flag);
        }
        break;
    case 7:
        obj = CALL_CDECL(0x54a1d0, 0x17c);
        if (obj) {
            name = GAME_VAR(uint32_t, 0xa53764);
            if (!name) name = 0x5da40c;
            obj = CALL_THIS(0x4409f0, obj, name);
        }
        break;
    case 8:
        obj = CALL_CDECL(0x54a1d0, 0xec);
        if (obj) {
            name = GAME_VAR(uint32_t, 0xa53764);
            if (!name) name = 0x5da40c;
            obj = CALL_THIS(0x441210, obj, name);
        }
        break;
    case 9:
        obj = CALL_CDECL(0x54a1d0, 0x178);
        if (obj) {
            name = GAME_VAR(uint32_t, 0xa53764);
            if (!name) name = 0x5da40c;
            v = GAME_VAR(uint32_t, 0xa53758);
            obj = CALL_THIS(0x441780, obj, name, v);
        }
        break;
    case 1:
    default:
        obj = CALL_CDECL(0x54a1d0, 0x158);
        if (obj) {
            name = GAME_VAR(uint32_t, 0xa53764);
            if (!name) name = 0x5da40c;
            obj = CALL_THIS(0x43f740, obj, name);
        }
        break;
    }

    g = GAME_VAR(uint32_t, 0x5f3280);
    {
        uint32_t holder = g + 0x1304;
        uint32_t vt = FIELD(uint32_t, g, 0x1304);
        CALL_THIS(FIELD(uint32_t, vt, 4), holder);
        if (obj != 0) {
            FIELD(uint32_t, holder, 4) = obj;
            FIELD(uint32_t, holder, 0xc) = holder;
            FIELD(uint32_t, holder, 8) = holder;
        }
    }
    GAME_VAR(uint8_t, 0xa53774) = 0;
    return 1;
}
