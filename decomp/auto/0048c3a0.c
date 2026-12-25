#include "../decomp.h"

/* Initializes an object from parameters, sets up associated resources, and releases a temporary shared reference */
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
        (uint8_t *self, uint32_t param1, uint32_t param2, uint32_t param3,
         uint32_t param4, uint32_t param5))
{
    volatile StackSharedRef_48c3a0 ref;   /* a list node, read again after each store */

    FIELD(uint8_t, self, 0x11) = (uint8_t)param5;
    FIELD(uint8_t, self, 0x10) = 1;
    FIELD(uint32_t, self, 0xb8) = param1;
    FIELD(uint32_t, self, 0xbc) = param2;
    FIELD(uint32_t, self, 0xc0) = param4;

    {
        uint32_t o68 = FIELD(uint32_t, self, 0x68);
        uint32_t vt68;
        uint32_t fn68;

        param5 = 0;   /* the argument slot is reused for the index */
        vt68 = *(uint32_t *)o68;
        fn68 = *(uint32_t *)vt68;
        CALL_THIS(fn68, o68, (uint32_t)&param5);
    }

    {
        uint32_t vt18 = FIELD(uint32_t, self, 0x18);
        uint32_t fn18 = *(uint32_t *)(vt18 + 0x8);

        CALL_THIS(fn18, self + 0x18, param5, 0xffffffffu);
    }

    {
        uint32_t arr40 = FIELD(uint32_t, self, 0x40);
        *(uint32_t *)(arr40 + param5 * 4u) = 0;
    }

    {
        uint32_t arr = FIELD(uint32_t, self, 0x78);
        uint32_t obj2 = *(uint32_t *)(arr + param5 * 8u + 4u);
        uint32_t vt2 = *(uint32_t *)obj2;
        uint32_t fn2 = *(uint32_t *)(vt2 + 0x38);

        CALL_THIS(fn2, obj2, (uint32_t)&param1, (uint32_t)&param2);
    }

    CALL(TextLayout_CreateStyle, (uint32_t)&ref);

    CALL(TextStyle_SetText, ref.obj, param3);

    {
        uint32_t obj = ref.obj;
        uint32_t r = CALL(Language_AdjustId, 1);
        *(uint32_t *)(obj + 0x1c) = r;
    }

    CALL(TextStyle_SetSize, ref.obj, 0x18);

    {
        uint32_t objA = ref.obj;
        uint32_t v;
        uint32_t objB;

        *(uint32_t *)(objA + 0x24) = 0x80808;

        v = param1;
        objB = ref.obj;
        v += 0xffffffc0u;
        *(uint32_t *)(objB + 0x4) = v;
    }

    {
        uint32_t objC = ref.obj;
        uint32_t vtA4 = FIELD(uint32_t, self, 0xa4);
        uint32_t fnA4 = *(uint32_t *)(vtA4 + 0x4);

        CALL_THIS(fnA4, self + 0xa4, objC);
    }

    {
        uint32_t vtA4 = FIELD(uint32_t, self, 0xa4);
        uint32_t fnA4 = *(uint32_t *)(vtA4 + 0xc);

        CALL_THIS(fnA4, self + 0xa4);
    }

    ref.vtbl = 0x5da904u;

    {
        uint32_t nxt = ref.next;

        if (nxt != 0) {
            if (nxt == (uint32_t)&ref) {
                uint32_t o = ref.obj;

                if (o != 0) {
                    uint32_t vto = *(uint32_t *)o;
                    uint32_t fno = *(uint32_t *)vto;

                    CALL_THIS(fno, o, 1);
                    return;
                }
            } else {
                uint32_t prev = ref.prev;
                *(uint32_t *)(nxt + 0xc) = prev;

                prev = ref.prev;
                nxt = ref.next;
                *(uint32_t *)(prev + 0x8) = nxt;
            }
        }
    }
}
