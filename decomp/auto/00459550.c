#include "../types/text_layout.h"

GAME_FN(0x459550, THISCALL, uint32_t, TextLayout_GetWords, (TextLayout *self)) {
    return (uint32_t)(uintptr_t)&self->words;
}
