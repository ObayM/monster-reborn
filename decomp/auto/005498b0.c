#include "../decomp.h"

typedef struct { uint32_t vtbl; uint32_t ptr; uint8_t flag; } TmpStr_5498b0;

#define P5498B0(x) ((uint32_t)(uintptr_t)(x))

/* reads a text file line by line (skipping blanks and // comments) and builds two parallel tables on this: 8-byte entries at +0x34 and 16-byte string entries at +0x40 */
GAME_FN(0x5498b0, THISCALL, uint32_t, AssetList_LoadFromFile, (uint8_t *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)) {
    struct {   /* the original's frame order: what a callee writes past one local lands in the next */
        TmpStr_5498b0 tmp;
        uint32_t local244;
        uint32_t slot;
        uint32_t reader[12];
        char line[0x100];
        char counted[0x100];
    } f;
    uint32_t edi, ebp, r, p, q, res, t, c;

    if (FIELD(uint8_t, self, 0x48) == 0 && FIELD(uint32_t, self, 4) != 0) {
        CALL(String_Tidy, P5498B0(STACK_ARGS(uint32_t, 0)), 1);
        return 0;
    }

    CALL(GameFile_Construct, P5498B0(f.reader));
    r = CALL(GameFile_LoadInSearchPaths, P5498B0(f.reader), P5498B0(STACK_ARGS(uint32_t, 0)));
    if (r != 0) {
        goto error;
    }

    edi = 0;
    for (;;) {
        r = CALL(GameFile_ReadLine, P5498B0(f.reader), P5498B0(f.counted), 0x100);
        if (r == 1) break;
        if (r != 0) goto error;
        if (f.counted[0] == 0) continue;
        if (f.counted[0] == '/' && f.counted[1] == '/') continue;
        edi++;
    }

    p = CALL(Mem_Alloc, edi * 8 + 8);
    f.tmp.vtbl = ADDR(EntryArray_Vtable);
    f.tmp.ptr = p;
    f.tmp.flag = 1;
    CALL(OwnedArray_MoveFrom, P5498B0(self + 0x30), P5498B0(&f.tmp));
    f.tmp.vtbl = ADDR(EntryArray_Vtable);
    CALL(AutoArray_Free, P5498B0(&f.tmp));

    q = CALL(Mem_Alloc, (edi << 4) + 4);
    f.local244 = q;
    if (q != 0) {
        res = q + 4;
        *(uint32_t *)q = edi;
        CALL(Array_ConstructEach, res, 0x10, edi, AT_Vector_ConstructElement, AT_RefString_Tidy);
    } else {
        res = 0;
    }
    f.tmp.ptr = res;
    f.tmp.vtbl = ADDR(NameArray_Vtable);
    f.tmp.flag = 1;
    CALL(NameArray_Take, P5498B0(self + 0x3c), P5498B0(&f.tmp));
    f.tmp.vtbl = ADDR(NameArray_Vtable);
    CALL(NameArray_Free, P5498B0(&f.tmp));

    CALL(GameFile_Rewind, P5498B0(f.reader));
    ebp = 0;
    edi = 0;
    for (;;) {
        r = CALL(GameFile_ReadLine, P5498B0(f.reader), P5498B0(f.line), 0x100);
        if (r == 1) break;
        if (f.line[0] == 0) continue;
        if (f.line[0] == '/' && f.line[1] == '/') continue;

        f.slot = P5498B0(f.line);
        t = CALL(Token_Read, P5498B0(&f.tmp), P5498B0(&f.slot));
        CALL(String_AssignSub, FIELD(uint32_t, self, 0x40) + edi, t, 0, String_NoPosition);
        CALL(String_Tidy, P5498B0(&f.tmp), 1);
        r = CALL(Parse_Int, P5498B0(&f.slot), P5498B0(&f.local244));
        if (r == 0) {
            *(uint32_t *)(FIELD(uint32_t, self, 0x34) + ebp * 8 + 4) = f.local244;
        } else {
            *(uint32_t *)(FIELD(uint32_t, self, 0x34) + ebp * 8 + 4) = 0;
        }
        p = *(uint32_t *)(FIELD(uint32_t, self, 0x40) + edi + 4);
        if (p == 0) p = ADDR(String_Empty);
        ebp++;
        edi += 0x10;
        *(uint32_t *)(FIELD(uint32_t, self, 0x34) + ebp * 8 - 8) = p;
    }

    *(uint32_t *)(FIELD(uint32_t, self, 0x34) + ebp * 8) = 0;
    {
        uint32_t v = FIELD(uint32_t, self, 0x34);
        uint32_t vt = FIELD(uint32_t, self, 0);
        CALL_THIS(*(uint32_t *)(vt + 4), P5498B0(self), v);
    }
    CALL(GameFile_Destruct, P5498B0(f.reader));

    if (a2 != 0) {
        c = *(uint8_t *)(a2 - 1);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, a2 - 1);
        } else {
            *(uint8_t *)(a2 - 1) = (uint8_t)(c - 1);
        }
    }
    return 0;

error:
    CALL(GameFile_Destruct, P5498B0(f.reader));
    CALL(String_Tidy, P5498B0(STACK_ARGS(uint32_t, 0)), 1);
    return 1;
}
