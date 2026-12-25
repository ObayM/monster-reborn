#include "../decomp.h"

/* removes the first entry matching the key from the selected array and shifts the rest down */
GAME_FN(0x569200, CDECLCALL, uint32_t, Array_RemoveMatch, (uint32_t param_1, uint32_t *param_2)) {
    uint32_t idx = param_1 & 1;
    uint32_t off = idx * 0xd44;
    uint32_t i = 0;

    if ((*(uint16_t *)(Player_GraveCount + off) & 0xff00) == 0)
        return 0;

    for (;;) {
        uint32_t r = CALL(sub_44baa0);
        uint32_t v = *(uint32_t *)(Player_Fusion + off + i * 4);
        int match;

        if ((int32_t)r <= 0x3e8)
            match = ((v ^ *param_2) & 0xfff) == 0;
        else
            match = (v == *param_2);

        if (match) {
            uint32_t w = *(uint16_t *)(Player_GraveCount + off);
            uint32_t nw = (w - 0x100) & 0xffff;
            *(uint16_t *)(Player_GraveCount + off) = (uint16_t)nw;

            uint32_t cnt = nw >> 8;
            uint32_t j = i;
            if ((int32_t)j < (int32_t)cnt) {
                uint32_t p = Player_Fusion + off + j * 4;
                do {
                    CALL(CopyWord_5675c0, p, p + 4);
                    j++;
                    p += 4;
                    cnt = (*(uint16_t *)(Player_GraveCount + off)) >> 8;
                } while ((int32_t)j < (int32_t)cnt);
            }
            return 1;
        }

        i++;
        uint32_t cnt = (*(uint16_t *)(Player_GraveCount + off)) >> 8;
        if ((int32_t)i >= (int32_t)cnt)
            return 0;
    }
}
