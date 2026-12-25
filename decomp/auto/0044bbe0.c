#include "../types/std.h"

/* builds a "Mege/y/file/..." filename string (CPU_ or FUL_ variant) into the output object */
GAME_FN(0x44bbe0, CDECLCALL, uint8_t *, Deck_GetCpuFileName, (uint8_t *out)) {
    if (GAME_VAR(uint8_t, 0xa54db4) != 0) {
        int32_t idx = (int32_t)GAME_VAR(uint8_t, 0xa54db3) +
                      (int32_t)GAME_VAR(uint8_t, 0xa54db4) * 2;
        String *name = (String *)((uint8_t *)guest_frame() + 0x20);
        const char *prefix, *file, *ext;
        uint32_t count, pick, len;

        if (idx < 3) {
            idx = 3;
        } else if (idx > 9) {
            idx = 9;
        }

        name->alloc = (uint8_t)(uintptr_t)out;
        CALL(String_Tidy, name, 0);

        prefix = (const char *)STR(0x5ebc8c, "Mege/y/file/FUL_");
        for (len = 0; prefix[len] != 0; len++) {
        }
        CALL(String_AssignN, name, prefix, len);

        count = ((uint32_t *)STR(0x5db080, "YGR"))[idx];
        if (count == 0) {
            pick = 0;
        } else {
            pick = CALL(Random_Next, ADDR(Rand_Twister)) % count;
        }

        file = (const char *)((uint32_t *)0x5db0a8)[(idx - 3) * 7 + (int32_t)pick];
        for (len = 0; file[len] != 0; len++) {
        }
        CALL(String_AppendN, name, file, len);

        ext = (const char *)STR(0x5ebc84, ".ydc");
        for (len = 0; ext[len] != 0; len++) {
        }
        CALL(String_AppendN, name, ext, len);

        String *result = (String *)out;
        result->alloc = name->alloc;
        CALL(String_Tidy, result, 0);
        CALL(String_AssignSub, result, name, 0, String_NoPosition);
        CALL(String_Tidy, name, 1);
        return out;
    } else {
        int32_t idx = (int32_t)GAME_VAR(uint8_t, 0xa54db3);
        String *name = (String *)((uint8_t *)guest_frame() + 0x10);
        String *number = (String *)((uint8_t *)guest_frame() + 0x30);
        const char *prefix, *ext;
        uint32_t len, pick, add, room, total, digits;
        int32_t value;

        if (idx < 1) {
            idx = 1;
        } else if (idx > 7) {
            idx = 7;
        }

        name->alloc = (uint8_t)(uintptr_t)out;
        CALL(String_Tidy, name, 0);

        prefix = (const char *)STR(0x5ebc70, "Mege/y/file/CPU_");
        for (len = 0; prefix[len] != 0; len++) {
        }
        if ((uint8_t)CALL(String_Reserve, name, len, 1)) {
            uint8_t *dest = name->text;
            uint32_t i;
            for (i = 0; i < len; i++) {
                dest[i] = (uint8_t)prefix[i];
            }
            CALL(String_SetLength, name, len);
        }

        pick = CALL(Random_Next, ADDR(Rand_Twister)) % 5u;
        value = ((int32_t *)0x5db158)[idx * 5 + (int32_t)pick];
        digits = CALL(String_FromInt64, number, (uint32_t)value,
                      (value < 0) ? 0xffffffffu : 0u, 3);
        CALL(String_AppendSub, name, digits, 0, String_NoPosition);
        CALL(String_Tidy, number, 1);

        ext = (const char *)STR(0x5ebc84, ".ydc");
        for (add = 0; ext[add] != 0; add++) {
        }

        room = String_NoPosition - name->length;
        if (!(room > add)) {
            CALL(String_ThrowLengthError);
        }

        if (add > 0) {
            total = name->length + add;
            if ((uint8_t)CALL(String_Reserve, name, total, 0)) {
                uint32_t oldLen = name->length;
                uint8_t *base = name->text;
                uint32_t i;
                for (i = 0; i < add; i++) {
                    base[oldLen + i] = (uint8_t)ext[i];
                }
                name->length = total;
                base[total] = 0;
            }
        }

        String *result = (String *)out;
        result->alloc = name->alloc;
        String_Reset(result);
        CALL(String_AssignSub, result, name, 0, String_NoPosition);

        uint8_t *text = name->text;
        if (text != 0) {
            uint8_t users = text[-1];
            if (users != 0 && users != 0xff) {
                text[-1] = (uint8_t)(users - 1);
                return out;
            }
            CALL(Mem_Free, text - 1);
        }
        return out;
    }
}
