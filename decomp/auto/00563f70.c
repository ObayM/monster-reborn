#include "../decomp.h"

/* Reads tags and letters up to this position, 1 if the text has an error. */
GAME_FN(0x563f70, THISCALL, int32_t, Text_SkipTo, (uint8_t *self, int32_t target))
{
    uint8_t *layout = self;
    uint32_t *local_slot = (uint32_t *)((uint8_t *)guest_frame() + 0xc);

    *local_slot = (uint32_t)self;

    /* the parser works on a copy of the start style, kept at 0x7c */
    FIELD(uint32_t, layout, 0x80) = FIELD(uint32_t, layout, 0x10);
    FIELD(uint32_t, layout, 0x84) = FIELD(uint32_t, layout, 0x14);
    FIELD(uint32_t, layout, 0x88) = FIELD(uint32_t, layout, 0x18);
    FIELD(uint32_t, layout, 0x8c) = FIELD(uint32_t, layout, 0x1c);
    FIELD(uint32_t, layout, 0x90) = FIELD(uint32_t, layout, 0x20);
    FIELD(uint32_t, layout, 0x94) = FIELD(uint32_t, layout, 0x24);
    FIELD(uint32_t, layout, 0x98) = FIELD(uint32_t, layout, 0x28);
    FIELD(uint32_t, layout, 0x9c) = FIELD(uint32_t, layout, 0x2c);
    FIELD(uint32_t, layout, 0xa0) = FIELD(uint32_t, layout, 0x30);

    CALL(Vector_AssignDwords, layout + 0xa4, layout + 0x34);
    CALL(Vector_AssignDwords, layout + 0xb4, layout + 0x44);
    CALL(Vector_AssignDwords, layout + 0xc4, layout + 0x54);

    FIELD(uint8_t, layout, 0xd4) = FIELD(uint8_t, layout, 0x64);
    FIELD(uint8_t, layout, 0xd5) = FIELD(uint8_t, layout, 0x65);
    FIELD(uint8_t, layout, 0xd6) = FIELD(uint8_t, layout, 0x66);
    FIELD(uint8_t, layout, 0xd7) = FIELD(uint8_t, layout, 0x67);
    FIELD(uint32_t, layout, 0xd8) = FIELD(uint32_t, layout, 0x68);
    FIELD(uint32_t, layout, 0xdc) = FIELD(uint32_t, layout, 0x6c);
    FIELD(uint32_t, layout, 0xe0) = FIELD(uint32_t, layout, 0x70);
    FIELD(uint32_t, layout, 0xe4) = FIELD(uint32_t, layout, 0x74);
    FIELD(uint32_t, layout, 0xe8) = FIELD(uint32_t, layout, 0x78);

    CALL(TextStyle_SetPosition, layout + 0x7c, 0);

    if ((int32_t)CALL(TextStyle_GetPosition, layout + 0x7c) < target) {
        for (;;) {
            if ((int32_t)CALL(TextParser_NextToken, self, local_slot) == 3)
                return 1;
            if (!((int32_t)CALL(TextStyle_GetPosition, layout + 0x7c) < target))
                break;
        }
    }

    /* copy the style reached by parsing back into the start style */
    FIELD(uint32_t, layout, 0x10) = FIELD(uint32_t, layout, 0x80);
    FIELD(uint32_t, layout, 0x14) = FIELD(uint32_t, layout, 0x84);
    FIELD(uint32_t, layout, 0x18) = FIELD(uint32_t, layout, 0x88);
    FIELD(uint32_t, layout, 0x1c) = FIELD(uint32_t, layout, 0x8c);
    FIELD(uint32_t, layout, 0x20) = FIELD(uint32_t, layout, 0x90);
    FIELD(uint32_t, layout, 0x24) = FIELD(uint32_t, layout, 0x94);
    FIELD(uint32_t, layout, 0x28) = FIELD(uint32_t, layout, 0x98);
    FIELD(uint32_t, layout, 0x2c) = FIELD(uint32_t, layout, 0x9c);
    FIELD(uint32_t, layout, 0x30) = FIELD(uint32_t, layout, 0xa0);

    if (layout + 0x34 != layout + 0xa4) {
        uint32_t source_count = CALL(Vector_Size, layout + 0xa4);
        uint32_t dest_count = CALL(Vector_Size, layout + 0x34);
        if (source_count > dest_count) {
            uint32_t source_count_now = CALL(Vector_Size, layout + 0xa4);
            uint32_t dest_capacity = CALL(Vector_Capacity, layout + 0x34);
            if (source_count_now > dest_capacity) {
                CALL_THIS(AT_Vector8_DestroyNothing, layout + 0x34, FIELD(uint32_t, layout, 0x38),
                          FIELD(uint32_t, layout, 0x3c));
                uint32_t old_buffer = FIELD(uint32_t, layout, 0x38);
                CALL(Mem_Free, old_buffer);
                int32_t count = (int32_t)CALL(Vector_Size, layout + 0xa4);
                if (count < 0)
                    count = 0;
                uint32_t buffer = CALL(Mem_Alloc, (uint32_t)count * 4u);
                FIELD(uint32_t, layout, 0x38) = buffer;
                uint32_t source_last = FIELD(uint32_t, layout, 0xac);
                uint32_t source_first = FIELD(uint32_t, layout, 0xa8);
                uint32_t copy_end = CALL(Vector_CopyDwordsTo, source_first, source_last, buffer);
                FIELD(uint32_t, layout, 0x3c) = copy_end;
                FIELD(uint32_t, layout, 0x40) = copy_end;
            } else {
                uint32_t source_first = FIELD(uint32_t, layout, 0xa8);
                int32_t dest_used = (int32_t)CALL(Vector_Size, layout + 0x34);
                uint32_t split = source_first + (uint32_t)dest_used * 4u;
                uint32_t source_first_now = FIELD(uint32_t, layout, 0xa8);
                CALL(Vector_CopyDwords, source_first_now, split, FIELD(uint32_t, layout, 0x38));
                uint32_t dest_last = FIELD(uint32_t, layout, 0x3c);
                uint32_t source_last = FIELD(uint32_t, layout, 0xac);
                CALL(Vector_CopyDwordsTo, split, source_last, dest_last);
                int32_t source_used = (int32_t)CALL(Vector_Size, layout + 0xa4);
                FIELD(uint32_t, layout, 0x3c) = FIELD(uint32_t, layout, 0x38) + (uint32_t)source_used * 4u;
            }
        } else {
            uint32_t copy_end = CALL(Vector_CopyDwords, FIELD(uint32_t, layout, 0xa8), FIELD(uint32_t, layout, 0xac),
                                     FIELD(uint32_t, layout, 0x38));
            uint32_t dest_last = FIELD(uint32_t, layout, 0x3c);
            CALL_THIS(AT_Vector8_DestroyNothing, layout + 0x34, copy_end, dest_last);
            int32_t source_count_end = (int32_t)CALL(Vector_Size, layout + 0xa4);
            FIELD(uint32_t, layout, 0x3c) = FIELD(uint32_t, layout, 0x38) + (uint32_t)source_count_end * 4u;
        }
    }

    CALL(Vector_AssignDwords, layout + 0x44, layout + 0xb4);
    CALL(Vector_AssignDwords, layout + 0x54, layout + 0xc4);

    FIELD(uint8_t, layout, 0x64) = FIELD(uint8_t, layout, 0xd4);
    FIELD(uint8_t, layout, 0x65) = FIELD(uint8_t, layout, 0xd5);
    FIELD(uint8_t, layout, 0x66) = FIELD(uint8_t, layout, 0xd6);
    FIELD(uint8_t, layout, 0x67) = FIELD(uint8_t, layout, 0xd7);
    FIELD(uint32_t, layout, 0x68) = FIELD(uint32_t, layout, 0xd8);
    FIELD(uint32_t, layout, 0x6c) = FIELD(uint32_t, layout, 0xdc);
    FIELD(uint32_t, layout, 0x70) = FIELD(uint32_t, layout, 0xe0);
    FIELD(uint32_t, layout, 0x74) = FIELD(uint32_t, layout, 0xe4);
    FIELD(uint32_t, layout, 0x78) = FIELD(uint32_t, layout, 0xe8);

    return 0;
}
