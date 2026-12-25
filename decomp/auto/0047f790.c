#include "../decomp.h"

/* per-frame update/draw for a screen object; takes a fast path while [this+0x410] < 0x100 */
GAME_FN(0x47f790, THISCALL, uint32_t, CardAlbum_Update, (uint32_t this_, uint32_t arg)) {
    uint32_t r, bl, owner, edi, ebx, n, obj, ecx;

    if (FIELD(int32_t, this_, 0x410) < 0x100) {
        return CALL(CardAlbum_FirstFrame, this_, arg);
    }
    CALL(CardAlbum_UpdatePointed, this_);
    CALL(CardAlbum_HandleKeys, this_);
    CALL(ScreenObject_UpdateAll, 1);
    bl = 0;
    r = CALL(Keys_IsPressed, (uint32_t)Keys_Object, 6);
    if ((r & 0xff) != 0) {
        bl = CALL(CardAlbum_Click, this_) & 0xff;
    } else {
        uint32_t o = (uint32_t)Mouse_Object;
        r = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, o, 0), 0x38), o);
        if ((r & 0xff) != 0) {
            bl = CALL(CardAlbum_Click, this_) & 0xff;
        }
    }
    CALL(ScreenObject_DrawAll, arg, 1);
    CALL(CardAlbum_DrawPageArrows, this_, arg);
    CALL(CardAlbum_DrawDecorations, this_, arg);
    CALL(CardAlbum_DrawCards, this_, arg);
    CALL(CardAlbum_DrawCounter, this_, arg);
    if (bl == 0) {
        owner = FIELD(uint32_t, this_, 0xc);
        r = CALL(Keys_IsPressed, owner + 0x410, 0x14);
        if ((r & 0xff) == 0) {
            return r;
        }
    }
    CALL(CardAlbum_ReloadTrunk);
    edi = FIELD(uint32_t, this_, 0xc) + 0x38c;
    if (FIELD(uint32_t, edi, 0x18) == 0) {
        n = CALL(Surface_MakeNew);
        ebx = edi + 0x14;
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, ebx, 0), 4), ebx);
        if (n != 0) {
            FIELD(uint32_t, ebx, 4) = n;
            FIELD(uint32_t, ebx, 0xc) = ebx;
            FIELD(uint32_t, ebx, 8) = ebx;
        }
        ecx = FIELD(uint32_t, edi, 0x18);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, ecx, 0), 0x68), ecx, 0x320, 0x258, 0);
        obj = FIELD(uint32_t, edi, 0x18);
        FIELD(uint8_t, obj, 0x7a) = 1;
    }
    ecx = FIELD(uint32_t, edi, 0x18);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, ecx, 0), 0xc), ecx, arg, 0, 0, 0, 0, 0);
    CALL(Transition_Start, FIELD(uint32_t, this_, 0xc) + 0x38c, 0x13, 0x10, 0, 0x100);
    ecx = FIELD(uint32_t, this_, 4);
    return CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, ecx, 0), 0), ecx, 2);
}
