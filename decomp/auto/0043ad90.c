#include "../decomp.h"

static uint32_t VtableFn(uint32_t obj, uint32_t byteOff) {
    uint32_t vt = *(uint32_t *)obj;
    return *(uint32_t *)(vt + byteOff);
}

typedef struct GridEntry {
    uint32_t obj;       /* 0x00 */
    uint8_t  pad[12];   /* 0x04 */
} GridEntry;
_Static_assert(sizeof(GridEntry) == 16, "GridEntry");

typedef struct MapState {
    uint32_t  vtbl;                     /* 0x00 */
    uint8_t   pad04[0x34];              /* 0x04 */
    int32_t   field38;                  /* 0x38 */
    uint8_t   pad3c[0x15c - 0x3c];      /* 0x3c */
    GridEntry entries[5];               /* 0x15c */
    uint8_t   pad1ac[0x1b8 - 0x1ac];    /* 0x1ac */
    uint32_t  field1b8;                 /* 0x1b8 */
    uint32_t  field1bc;                 /* 0x1bc */
    uint32_t  embeddedVtbl;             /* 0x1c0 */
    uint8_t   pad1c4[0x1fc - 0x1c4];    /* 0x1c4 */
    uint8_t   field1fc;                 /* 0x1fc */
    uint8_t   pad1fd[0x214 - 0x1fd];    /* 0x1fd */
    uint32_t  field214;                 /* 0x214 */
    uint32_t  field218;                 /* 0x218 */
    uint32_t  field21c;                 /* 0x21c */
} MapState;

_Static_assert(offsetof(MapState, vtbl) == 0x00, "MapState.vtbl");
_Static_assert(offsetof(MapState, field38) == 0x38, "MapState.field38");
_Static_assert(offsetof(MapState, entries) == 0x15c, "MapState.entries");
_Static_assert(offsetof(MapState, field1b8) == 0x1b8, "MapState.field1b8");
_Static_assert(offsetof(MapState, field1bc) == 0x1bc, "MapState.field1bc");
_Static_assert(offsetof(MapState, embeddedVtbl) == 0x1c0, "MapState.embeddedVtbl");
_Static_assert(offsetof(MapState, field1fc) == 0x1fc, "MapState.field1fc");
_Static_assert(offsetof(MapState, field214) == 0x214, "MapState.field214");
_Static_assert(offsetof(MapState, field218) == 0x218, "MapState.field218");
_Static_assert(offsetof(MapState, field21c) == 0x21c, "MapState.field21c");

typedef struct VtblObj {
    uint32_t vtbl;      /* 0x00 */
} VtblObj;

/* handles a pointer event against the 5-slot grid, updating the hit slot's state and scores */
GAME_FN(0x43ad90, THISCALL, void, MapState_HandleEvent, (MapState *self, VtblObj *param2)) {
    uint8_t *fr = (uint8_t *)guest_frame();
    uint32_t pos = 0;
    int32_t delta, idx, mode, oldv, j, n, t, minv, ebx2, vv, vv2;
    uint32_t obj = 0, obj2, v, cur, la, lb;
    void *emb;

    CALL_THIS(VtableFn((uint32_t)param2, 0x04), param2,
              (void *)(fr + 0x14), (void *)(fr + 0x10));

    if ((uint8_t)CALL_THIS(VtableFn((uint32_t)self, 0x18), self) == 0)
        goto fallback;

    delta = (int32_t)CALL_THIS(VtableFn((uint32_t)param2, 0x44), param2);
    CALL_THIS(VtableFn((uint32_t)param2, 0x48), param2);

    if (delta < 0) {
        if (self->field1fc != 0) {
            uint32_t a = self->field214;
            uint32_t b = self->field21c;
            uint32_t inc = ((int32_t)a < (int32_t)b) ? 1u : 0u;
            self->field214 = a + inc;
        }
        CALL(sub_44ba90);
    } else if (delta > 0) {
        if (self->field1fc != 0) {
            uint32_t a = self->field214;
            uint32_t b = self->field218;
            uint32_t dec = ((int32_t)a > (int32_t)b) ? 1u : 0u;
            self->field214 = a - dec;
        }
        CALL(sub_44ba90);
    }

    idx = 0;
    for (;;) {
        if (idx >= 5) goto fallback;
        obj = self->entries[idx].obj;
        if (obj != 0) {
            la = *(uint32_t *)(fr + 0x14);
            lb = *(uint32_t *)(fr + 0x10);
            if ((uint8_t)CALL_THIS(VtableFn(obj, 0x14), (void *)obj, la, lb) != 0)
                break;
        }
        idx++;
    }

    obj = self->entries[idx].obj;
    GAME_VAR(uint32_t, Cursor_CardObject) = obj;
    self->field1b8 = (uint32_t)idx;
    emb = (void *)((uint8_t *)self + 0x1c0);
    pos = CALL_THIS(VtableFn((uint32_t)self + 0x1c0, 0x2c), emb) + (uint32_t)idx;

    mode = self->field38;
    if (mode <= 6) {
        if (mode < 6) goto fallback;
        goto pathC;
    }
    if (mode >= 0x28) goto pathC;

    if ((int32_t)CALL(Selection_GetNumber, pos) == 0) {
        CALL(SetFlag_4182d0);
        if ((uint8_t)CALL_THIS(VtableFn((uint32_t)param2, 0x2c), param2) != 0 ||
            (uint8_t)CALL(Keys_IsPressed, (void *)(uint32_t)GAME_VAR(uint32_t, Keys_Object), 6) != 0) {
            mode = self->field38;
            ebx2 = (int32_t)((uint32_t)mode - 6u);
            if (mode >= 0x17) ebx2 = (int32_t)((uint32_t)mode - 0x17u);
            obj2 = self->entries[idx].obj;
            *(uint32_t *)(obj2 + 0x18) = 1;
            *(uint32_t *)(obj2 + 0x1c) = 0x100;
            v = self->field1bc + 1u;
            self->field1bc = v;
            CALL(Selection_SetNumber, pos, v);
            t = (int32_t)CALL(sub_40cae0);
            if (ebx2 < t) minv = ebx2;
            else minv = (int32_t)CALL(sub_40cae0);
            cur = self->field1bc;
            if ((int32_t)cur >= minv) {
                CALL_THIS(VtableFn((uint32_t)self, 0x30), self, cur);
            }
            CALL_THIS(VtableFn((uint32_t)param2, 0x18), param2);
            return;
        }
        goto fallback;
    }

    if ((uint8_t)CALL_THIS(VtableFn((uint32_t)param2, 0x2c), param2) != 0 ||
        (uint8_t)CALL(Keys_IsPressed, (void *)(uint32_t)GAME_VAR(uint32_t, Keys_Object), 6) != 0) {
        oldv = (int32_t)CALL(Selection_GetNumber, pos);
        CALL(Selection_SetNumber, pos, 0);
        j = 0;
        n = (int32_t)CALL(sub_43ab10, self);
        if (n > 0) {
            do {
                vv = (int32_t)CALL(Selection_GetNumber, (uint32_t)j);
                if (vv > oldv) {
                    vv2 = (int32_t)CALL(Selection_GetNumber, (uint32_t)j);
                    CALL(Selection_SetNumber, (uint32_t)j, (uint32_t)vv2 - 1u);
                }
                j++;
                n = (int32_t)CALL(sub_43ab10, self);
            } while (j < n);
        }
        self->field1bc = self->field1bc - 1u;
        CALL_THIS(VtableFn((uint32_t)param2, 0x18), param2);
        return;
    }
    goto fallback;

pathC:
    CALL(SetFlag_4182d0);
    if ((uint8_t)CALL_THIS(VtableFn((uint32_t)param2, 0x2c), param2) != 0 ||
        (uint8_t)CALL(Keys_IsPressed, (void *)(uint32_t)GAME_VAR(uint32_t, Keys_Object), 6) != 0) {
        obj2 = self->entries[idx].obj;
        *(uint32_t *)(obj2 + 0x18) = 1;
        *(uint32_t *)(obj2 + 0x1c) = 0x100;
        CALL_THIS(VtableFn((uint32_t)self, 0x30), self, pos);
        CALL(Selection_Pick, pos);
        v = self->field1bc + 1u;
        self->field1bc = v;
        CALL(Selection_SetNumber, pos, v);
        CALL_THIS(VtableFn((uint32_t)param2, 0x18), param2);
        return;
    }
    goto fallback;

fallback:
    if ((uint8_t)CALL_THIS(VtableFn((uint32_t)param2, 0x34), param2) != 0 ||
        (uint8_t)CALL(Keys_IsPressed, (void *)(uint32_t)GAME_VAR(uint32_t, Keys_Object), 0x14) != 0) {
        mode = self->field38;
        if (mode <= 5) {
            CALL(sub_43e0a0, self, 0);
            CALL_THIS(VtableFn((uint32_t)param2, 0x18), param2);
            return;
        }
        if (mode > 0x17 && mode < 0x28) {
            v = self->field1bc;
            if (v != 0) {
                CALL_THIS(VtableFn((uint32_t)self, 0x30), self, v);
                CALL_THIS(VtableFn((uint32_t)param2, 0x18), param2);
            }
        }
    }
}
