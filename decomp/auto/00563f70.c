#include "../types/text_layout.h"

/* width to color */
static void copy_measures(TextStyle *to, const TextStyle *from)
{
    to->width = from->width;
    to->line_gap = from->line_gap;
    to->min_line_height = from->min_line_height;
    to->word_gap = from->word_gap;
    FIELD(uint32_t, to, 0x14) = FIELD(uint32_t, from, 0x14);
    to->base_size = from->base_size;
    to->font = from->font;
    to->size = from->size;
    to->color = from->color;
}

/* bold to the end */
static void copy_settings(TextStyle *to, const TextStyle *from)
{
    to->bold = from->bold;
    to->unknown_59[0] = from->unknown_59[0];
    to->unknown_59[1] = from->unknown_59[1];
    to->unknown_59[2] = from->unknown_59[2];
    to->align = from->align;
    to->word_align = from->word_align;
    to->line_count = from->line_count;
    to->text = from->text;
    to->unknown_6c = from->unknown_6c;
}

/* std::vector<uint32_t> operator=, written out here */
static void assign_vector(Vector *to, Vector *from)
{
    if (to == from)
        return;

    uint32_t source_count = CALL(Vector_Size, from);
    uint32_t dest_count = CALL(Vector_Size, to);
    if (source_count <= dest_count) {
        uint32_t copy_end = CALL(Vector_CopyDwords, from->first, from->last, to->first);
        CALL_THIS(AT_Vector8_DestroyNothing, to, copy_end, to->last);
        int32_t count = CALL(Vector_Size, from);
        to->last = to->first + count * 4;
        return;
    }

    uint32_t source_count_now = CALL(Vector_Size, from);
    if (source_count_now > (uint32_t)CALL(Vector_Capacity, to)) {
        CALL_THIS(AT_Vector8_DestroyNothing, to, to->first, to->last);
        CALL(Mem_Free, to->first);
        int32_t count = CALL(Vector_Size, from);
        if (count < 0)
            count = 0;
        uint8_t *buffer = (uint8_t *)CALL(Mem_Alloc, count * 4);
        to->first = buffer;
        uint32_t copy_end = CALL(Vector_CopyDwordsTo, from->first, from->last, buffer);
        to->last = (uint8_t *)copy_end;
        to->end = (uint8_t *)copy_end;
    } else {
        uint8_t *source_first = from->first;
        int32_t dest_used = CALL(Vector_Size, to);
        uint8_t *split = source_first + dest_used * 4;
        CALL(Vector_CopyDwords, from->first, split, to->first);
        CALL(Vector_CopyDwordsTo, split, from->last, to->last);
        int32_t source_used = CALL(Vector_Size, from);
        to->last = to->first + source_used * 4;
    }
}

/* Reads tags and letters up to this position, 1 if the text has an error. */
GAME_FN(0x563f70, THISCALL, int32_t, Text_SkipTo, (uint8_t *self, int32_t target))
{
    TextLayout *layout = (TextLayout *)self;
    TextStyle *start = &layout->start;
    TextStyle *current = &layout->current;
    uint32_t *token = (uint32_t *)((uint8_t *)guest_frame() + 0xc);

    *token = (uint32_t)self;

    /* the parser works on a copy of the start style */
    copy_measures(current, start);
    CALL(Vector_AssignDwords, &current->unknown_28, &start->unknown_28);
    CALL(Vector_AssignDwords, &current->unknown_38, &start->unknown_38);
    CALL(Vector_AssignDwords, &current->unknown_48, &start->unknown_48);
    copy_settings(current, start);
    CALL(TextStyle_SetPosition, current, 0);

    if ((int32_t)CALL(TextStyle_GetPosition, current) < target) {
        do {
            if (CALL(TextParser_NextToken, self, token) == 3)
                return 1;
        } while ((int32_t)CALL(TextStyle_GetPosition, current) < target);
    }

    /* the style reached by parsing becomes the start style */
    copy_measures(start, current);
    assign_vector(&start->unknown_28, &current->unknown_28);
    CALL(Vector_AssignDwords, &start->unknown_38, &current->unknown_38);
    CALL(Vector_AssignDwords, &start->unknown_48, &current->unknown_48);
    copy_settings(start, current);
    return 0;
}
