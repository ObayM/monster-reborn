#include "../decomp.h"

/* constructs a game object: runs sub-object initializers, stores parameters, and fills a list with new items */
typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t vtbl;    /* 0x00 */
    uint32_t obj;     /* 0x04 */
    SharedRef *next;  /* 0x08 */
    SharedRef *prev;  /* 0x0c */
};
_Static_assert(offsetof(SharedRef, vtbl) == 0 && offsetof(SharedRef, obj) == 4 &&
               offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc,
               "SharedRef layout");

GAME_FN(0x43fd20, THISCALL, uint32_t, ChoiceDialog_Construct, (void *self, int32_t p1, int32_t p2, int32_t p3))
{
    uint32_t v;
    uint32_t gvt;
    uint32_t o;
    uint32_t r;
    uint32_t rvt;
    uint32_t L18 = 0;
    uint32_t L10 = 0;
    int32_t i = 0;

    CALL(Popup_Construct, self);
    FIELD(uint8_t, self, 0x34) = (uint8_t)p1;
    CALL(String_Tidy, (uint8_t *)self + 0x34, 0);
    CALL(TextStyle_ConstructHolder, (uint8_t *)self + 0x48);
    CALL(Layout_Construct, (uint8_t *)self + 0x5c);
    FIELD(uint32_t, self, 0x00) = ADDR(Dialog_Vtable);
    CALL(Dialog_LoadText, self, p1, 0);
    FIELD(uint32_t, self, 0xe8) = (uint32_t)p2;
    FIELD(uint32_t, self, 0xf0) = (uint32_t)p3;
    FIELD(uint8_t, self, 0xf4) = (uint8_t)p1;
    FIELD(uint32_t, self, 0xf8) = 0;
    FIELD(uint32_t, self, 0xfc) = 0;
    FIELD(uint32_t, self, 0x100) = 0;
    FIELD(uint32_t, self, 0x00) = ADDR(ChoiceDialog_Vtable);

    if ((int32_t)FIELD(uint32_t, self, 0xf0) >= 0) {
        v = (uint32_t)Mouse_Object;
        gvt = FIELD(uint32_t, (void *)v, 0);
        r = CALL_THIS(FIELD(uint32_t, (void *)gvt, 8), (void *)v);
        if ((uint8_t)r != 0) {
            CALL(Popup_Close, self, FIELD(uint32_t, self, 0xf0));
            FIELD(uint8_t, self, 0x04) = 0;
            return (uint32_t)self;
        }
    }

    o = FIELD(uint32_t, self, 0x48);
    r = CALL_THIS(FIELD(uint32_t, (void *)o, 8), (uint8_t *)self + 0x48);
    rvt = FIELD(uint32_t, (void *)r, 0);
    CALL_THIS(FIELD(uint32_t, (void *)rvt, 0x38), (void *)r, &L18, &L10);

    if ((int32_t)FIELD(uint32_t, self, 0xe8) > 0) {
        do {
            uint32_t mem = CALL(Mem_Alloc, 0x38);
            uint32_t edi;
            uint32_t vt;
            uint32_t vt2;
            uint32_t d, t, half, off, arg;
            SharedRef ref;

            if (mem != 0) {
                edi = CALL(DialogButton_Construct, (void *)mem, 3, i);
            } else {
                edi = 0;
            }

            vt = FIELD(uint32_t, (void *)edi, 0);
            CALL_THIS(FIELD(uint32_t, (void *)vt, 4), (void *)edi,
                      FIELD(uint32_t, self, 0x1c), FIELD(uint32_t, self, 0x20));

            vt2 = FIELD(uint32_t, (void *)edi, 0);
            d = (uint32_t)i - FIELD(uint32_t, self, 0xe8);
            t = (d * 3u) << 3;
            t = t - d;
            half = (uint32_t)((int32_t)FIELD(uint32_t, self, 0x30) / 2);
            off = t - half;
            arg = L10 + off + 0x0e;
            CALL_THIS(FIELD(uint32_t, (void *)vt2, 0x0c), (void *)edi, 0, arg);

            ref.vtbl = ADDR(ButtonRef_Vtable);
            ref.obj = 0;
            ref.next = 0;
            ref.prev = 0;
            CALL_THIS(GAME_VAR(uint32_t, 0x5dada4), &ref);
            if (edi != 0) {
                ref.obj = edi;
                ref.next = &ref;
                ref.prev = &ref;
            }
            CALL(Vector_InsertButtonRefs, (uint8_t *)self + 0xf4, FIELD(uint32_t, self, 0xfc), 1, &ref);

            ref.vtbl = ADDR(ButtonRef_Vtable);
            if (ref.next != 0) {
                if (ref.next == &ref) {
                    if (ref.obj != 0) {
                        uint32_t ovt = FIELD(uint32_t, (void *)ref.obj, 0);
                        CALL_THIS(FIELD(uint32_t, (void *)ovt, 0), (void *)ref.obj, 1);
                    }
                } else {
                    ref.next->prev = ref.prev;
                    ref.prev->next = ref.next;
                }
                ref.prev = 0;
                ref.next = 0;
            }
            ref.obj = 0;
            i++;
            ref.vtbl = ADDR(BaseRef_Vtable);
        } while (i < (int32_t)FIELD(uint32_t, self, 0xe8));
    }

    return (uint32_t)self;
}
