#include "../pictures.h"

/* a string's destructor, written out */
static void let_go(uint32_t *string)
{
    uint8_t *text = (uint8_t *)(uintptr_t)string[1];
    if (!text) return;
    if (text[-1] == 0 || text[-1] == 0xff) CALL(Mem_Free, text - 1);
    else text[-1]--;
}

static uint32_t failed(uint32_t *ending, uint32_t *name, uint32_t why)
{
    CALL(RefString_Release, ending, 1);
    CALL(RefString_Release, name, 1);
    return why;
}

/* reads the file and makes the surface its size (kind is what the new surface is for). 0 if it worked */
static uint32_t read_picture(uint8_t *self, uint32_t *picture, uint32_t *name, uint32_t kind)
{
    uint32_t copy[4] = { 0 }, w, h;
    CALL(OwnerHolder_Ctor, picture);
    CALL(Object_SetByte58, picture[2], 1);
    guest_shift(-0x14);   /* the copy is made where the arguments go */
    CALL(Str_CopyCtor, copy, name);
    guest_shift(0x14);
    uint32_t error = CALL(sub_45aea0, picture, copy[0], copy[1], copy[2], copy[3], 0);
    if (!error) {
        CALL(sub_4977d0, picture[2], &w, &h);
        if (!CALL_THIS(VIRTUAL(self, 0xe0), self, w, h, kind, 0)) return 0;
        error = 4;
    }
    CALL(sub_4969f0, picture);
    return error;
}

/* the same with the decoder that writes straight into the surface */
static uint32_t decode(uint8_t *self, uint32_t decoder, uint32_t *file)
{
    uint32_t w, h;
    if (CALL_THIS(VIRTUAL(decoder, 0), decoder, file)) return 2;
    if (CALL_THIS(VIRTUAL(decoder, 4), decoder, &w, &h)) return 3;
    if (CALL_THIS(VIRTUAL(self, 0xe0), self, w, h, 0, 0)) return 4;
    uint32_t pixels = CALL(sub_4ab990, self);
    if (!pixels) return 5;
    uint32_t error = CALL_THIS(VIRTUAL(decoder, 8), decoder, pixels);
    CALL(sub_4ab9d0, self);
    if (error) return 6;
    if (CALL_THIS(VIRTUAL(decoder, 0x10), decoder)) return 7;
    CALL(Surface_ClearAlphaRect, self);
    return 0;
}

/* loads a picture file into the surface. 0 if it worked, or if the name is "#notdefined#" */
GAME_FN(0x4aabc0, THISCALL, uint32_t, Surface_Load, (uint8_t *self, uint32_t name0, uint32_t name1, uint32_t name2, uint32_t name3, uint32_t unused))
{
    uint32_t name[4] = { name0, name1, name2, name3 }, ending[4] = { 0 }, made[4], error;
    if (!CALL(String_CompareCStr, name, STR(0x5eca34, "#notdefined#"))) {
        CALL(RefString_Release, name, 1);
        return 0;
    }
    FIELD(uint8_t, ending, 0) = ORIG_STACK(uint8_t, 0x13);
    CALL(RefString_Release, ending, 0);
    uint32_t found = CALL(sub_541a20, made, name);
    CALL(String_AssignSub, ending, found, 0, GAME_VAR(uint32_t, String_NoPosition));
    CALL(RefString_Release, made, 1);
    CALL(String_MakeLower, ending);
    if (!CALL(String_CompareCStr, ending, 0x5ec968)) {   /* yga */
        uint32_t copy[4] = { name[0] & 0xff };
        guest_shift(-0x10);
        CALL(RefString_Release, copy, 0);
        CALL(String_AssignSub, copy, name, 0, GAME_VAR(uint32_t, String_NoPosition));
        guest_shift(0x10);
        error = CALL(sub_4ab460, self, copy[0], copy[1], copy[2], copy[3]);
        if (!error) {
            CALL_THIS(VIRTUAL(self, 0x64), self, 0, 0);
            self[0x78] = 1;
        }
        return failed(ending, name, error);
    }
    if (self[0x79]) {
        uint32_t picture[3];
        error = read_picture(self, picture, name, 1);
        if (!error) {
            CALL(Blit_DispatchByMode, self, picture, 0, 0, 0, 0, 0);
            self[0x78] = 1;
            CALL(sub_4ac110, self);
            CALL(sub_4969f0, picture);
        }
        let_go(ending);
        let_go(name);
        return error;
    }
    if (FIELD(uint32_t, CALL(ThreadTable_FindCurrent_494470), 0x94) == 2) {
        uint32_t picture[3];
        error = read_picture(self, picture, name, 0);
        if (error) return failed(ending, name, error);
        CALL(Blit_DispatchByMode, self, picture, 0, 0, 0, 0, 0);
        self[0x30] = 1;
        CALL(sub_4969f0, picture);
    } else {
        uint32_t file[12];
        CALL(sub_540e20, file);
        error = CALL(sub_543170, file, name) ? 1 : 0;
        if (!error) {
            uint32_t decoders = GAME_VAR(uint32_t, 0x5f6e00), decoder = CALL_THIS(VIRTUAL(decoders, 0), decoders);
            error = decode(self, decoder, file);
            if (decoder) CALL_THIS(VIRTUAL(decoder, 0x18), decoder, 1);
        }
        CALL(sub_540e80, file);
        if (error) return failed(ending, name, error);
    }
    self[0x78] = 0;
    CALL(sub_4ac110, self);
    let_go(ending);
    let_go(name);
    return 0;
}
