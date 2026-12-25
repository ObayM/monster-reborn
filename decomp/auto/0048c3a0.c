#include "../pictures.h"
#include "../types/tutorial.h"

/* Shows the balloon at x, y with the given text, laid out to fit the picture it picks. */
typedef struct StackSharedRef_48c3a0 {
    uint32_t vtbl; /* 0x00 */
    uint32_t obj;  /* 0x04 */
    uint32_t next; /* 0x08 */
    uint32_t prev; /* 0x0c */
} StackSharedRef_48c3a0;
_Static_assert(offsetof(StackSharedRef_48c3a0, vtbl) == 0x00 &&
               offsetof(StackSharedRef_48c3a0, obj)  == 0x04 &&
               offsetof(StackSharedRef_48c3a0, next) == 0x08 &&
               offsetof(StackSharedRef_48c3a0, prev) == 0x0c,
               "StackSharedRef_48c3a0");

GAME_FN(0x48c3a0, THISCALL, void, Balloon_Show,
        (Balloon *self, uint32_t x, uint32_t y, uint32_t text,
         uint32_t unknown_c0, uint32_t option))
{
    volatile StackSharedRef_48c3a0 ref;   /* a list node, read again after each store */

    self->option_11 = (uint8_t)option;
    self->active = 1;
    self->x = x;
    self->y = y;
    self->unknown_c0 = unknown_c0;

    {
        void *list = self->pictures.list.ref.obj;
        uint32_t vtbl;
        uint32_t fn;

        option = 0;   /* the argument slot is reused for the picture index */
        vtbl = *(uint32_t *)list;
        fn = *(uint32_t *)vtbl;
        CALL_THIS(fn, list, (uint32_t)&option);
    }

    {
        uint32_t vtbl = self->pictures.list.vtbl;
        uint32_t fn = *(uint32_t *)(vtbl + 0x8);

        CALL_THIS(fn, &self->pictures, option, 0xffffffff);
    }

    {
        uint32_t states = FIELD(uint32_t, &self->pictures, 0x28);
        *(uint32_t *)(states + option * 4) = 0;
    }

    {
        uint8_t *images = self->pictures.list.images.first;
        void *picture = *(void **)(images + option * 8 + 4);
        uint32_t vtbl = *(uint32_t *)picture;
        uint32_t fn = *(uint32_t *)(vtbl + 0x38);

        CALL_THIS(fn, picture, (uint32_t)&x, (uint32_t)&y);
    }

    CALL(TextLayout_CreateStyle, (uint32_t)&ref);

    CALL(TextStyle_SetText, ref.obj, text);

    {
        uint32_t style = ref.obj;
        uint32_t font = CALL(Language_AdjustId, 1);

        *(uint32_t *)(style + 0x1c) = font;
    }

    CALL(TextStyle_SetSize, ref.obj, 0x18);

    {
        uint32_t style = ref.obj;
        uint32_t width;

        *(uint32_t *)(style + 0x24) = 0x80808;

        width = x;
        style = ref.obj;
        width += 0xffffffc0;
        *(uint32_t *)(style + 0x4) = width;
    }

    {
        uint32_t style = ref.obj;
        uint32_t vtbl = *(uint32_t *)self->text_layout;
        uint32_t fn = *(uint32_t *)(vtbl + 0x4);

        CALL_THIS(fn, self->text_layout, style);
    }

    {
        uint32_t vtbl = *(uint32_t *)self->text_layout;
        uint32_t fn = *(uint32_t *)(vtbl + 0xc);

        CALL_THIS(fn, self->text_layout);
    }

    ref.vtbl = (ADDR(TextLayoutRef_BaseVtable) + 0x28);

    {
        uint32_t next = ref.next;

        if (next != 0) {
            if (next == (uint32_t)&ref) {
                uint32_t obj = ref.obj;

                if (obj != 0) {
                    uint32_t vtbl = *(uint32_t *)obj;
                    uint32_t fn = *(uint32_t *)vtbl;

                    CALL_THIS(fn, obj, 1);
                    return;
                }
            } else {
                uint32_t prev = ref.prev;
                *(uint32_t *)(next + 0xc) = prev;

                prev = ref.prev;
                next = ref.next;
                *(uint32_t *)(prev + 0x8) = next;
            }
        }
    }
}
