#include "../types/std.h"

/* copies the extension of src's file name, everything after the last '.', into the string out and returns out */
GAME_FN(0x541a20, CDECLCALL, uint8_t *, Path_GetExtension, (String *out, uint32_t src)) {
    String work = {0};
    String file = {0};
    uint32_t stripped, dot_pos, cut, rest, length;
    uint8_t *text, *scan;
    uint8_t users;

    work.alloc = (uint8_t)src;
    CALL(String_Tidy, &work, 0);
    stripped = CALL(Path_StripDir, &file, src);
    CALL(String_AssignSub, &work, stripped, 0, String_NoPosition);
    text = file.text;
    if (text != 0) {
        users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            text[-1] = (uint8_t)(users - 1);
        }
    }

    /* the searched character sits on the original's stack frame */
    {
        uint8_t *dot = (uint8_t *)guest_frame() + 0x38;
        *dot = '.';
        dot_pos = CALL(String_RFind, &work, dot, String_NoPosition, 1);
    }

    cut = String_NoPosition;
    if (dot_pos == cut) {
        text = work.text;
        if (text != 0 && text[-1] != 0 && text[-1] != 0xff) {
            CALL(String_Tidy, &work, 1);
            scan = text;
            length = 0;
            while (*scan++ != 0) length++;
            CALL(String_AssignN, &work, text, length);
            text = work.text;
        }
        length = work.length;
        if (length < cut) cut = length;
        if (cut != 0) {
            CALL(Mem_MoveBytes, text, text + cut, length - cut);
            rest = work.length - cut;
            if ((uint8_t)CALL(String_Reserve, &work, rest, 0) != 0) {
                text = work.text;
                work.length = rest;
                text[rest] = 0;
            }
        }
    } else {
        text = work.text;
        cut = dot_pos + 1;
        if (text != 0 && text[-1] != 0 && text[-1] != 0xff) {
            CALL(String_Tidy, &work, 1);
            scan = text;
            length = 0;
            while (*scan++ != 0) length++;
            CALL(String_AssignN, &work, text, length);
            text = work.text;
        }
        length = work.length;
        if (length < cut) cut = length;
        if (cut != 0) {
            CALL(Mem_MoveBytes, text, text + cut, length - cut);
            rest = work.length - cut;
            if ((uint8_t)CALL(String_Reserve, &work, rest, 0) != 0) {
                CALL(String_SetLength, &work, rest);
            }
        }
    }

    out->alloc = work.alloc;
    CALL(String_Tidy, out, 0);
    CALL(String_AssignSub, out, &work, 0, String_NoPosition);
    CALL(String_Tidy, &work, 1);
    return (uint8_t *)out;
}
