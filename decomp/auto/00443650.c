#include "../decomp.h"

/* initializes the manager: creates a COM object, wires a callback, constructs a 0x2a0-byte sub-object and stores it in a shared holder */
typedef struct ManagerObj ManagerObj;
struct ManagerObj {
    uint32_t field00;      /* 0x00 */
    uint32_t comObject;    /* 0x04 */
    uint32_t vptr08;       /* 0x08 */
    uint32_t obj0c;        /* 0x0c */
    uint32_t next10;       /* 0x10 */
    uint32_t prev14;       /* 0x14 */
    uint8_t  pad18[0x28];  /* 0x18 */
    uint8_t  flag40;       /* 0x40 */
    uint8_t  pad41[3];     /* 0x41 */
    uint32_t counter44;    /* 0x44 */
    uint32_t field48;      /* 0x48 */
    uint32_t field4c;      /* 0x4c */
};
_Static_assert(offsetof(ManagerObj, comObject) == 0x04 &&
               offsetof(ManagerObj, vptr08) == 0x08 &&
               offsetof(ManagerObj, obj0c) == 0x0c &&
               offsetof(ManagerObj, next10) == 0x10 &&
               offsetof(ManagerObj, prev14) == 0x14 &&
               offsetof(ManagerObj, flag40) == 0x40 &&
               offsetof(ManagerObj, counter44) == 0x44 &&
               offsetof(ManagerObj, field48) == 0x48 &&
               offsetof(ManagerObj, field4c) == 0x4c, "ManagerObj");

GAME_FN(0x443650, THISCALL, uint32_t, Manager_Initialize_443650, (ManagerObj *self)) {
    uint32_t hr;
    uint32_t com;
    uint32_t vtable;
    uint32_t iVar5;
    uint32_t uVar1;
    uint32_t uVar4;
    uint32_t sub;
    uint32_t mgr;
    uint32_t mgr2;
    uint32_t com2;
    void *newObj;
    uint8_t flag;

    CALL_THIS(0x443960, self);

    CALL_STD(GAME_VAR(uint32_t, 0x5da1dc), (uint32_t)&self->counter44, 0u);
    flag = self->flag40;
    self->field4c = 0;
    self->field48 = 0;
    if (flag == 0) {
        return 0x80004005u;
    }

    hr = CALL_STD(GAME_VAR(uint32_t, 0x5da338),
                  0x5ddb00u, 0u, 1u, 0x5ddaf0u, (uint32_t)&self->comObject);
    if ((int32_t)hr < 0) {
        return hr;
    }

    com = self->comObject;
    vtable = *(uint32_t *)com;
    hr = CALL_STD(((uint32_t *)vtable)[3], com, 0u, 0x443760u, 1u);
    if ((int32_t)hr < 0) {
        return hr;
    }

    newObj = (void *)CALL_CDECL(0x54a1d0, 0x2a0u);
    iVar5 = 0;
    if (newObj != NULL) {
        uVar1 = GAME_VAR(uint32_t, 0x5f3484);
        uVar4 = CALL_CDECL(0x494020, 0x5ebaa0u);
        iVar5 = CALL_THIS(0x401000, newObj, uVar1, uVar4, 0x5ebaa0u);
    }

    sub = (uint32_t)&self->vptr08;
    vtable = self->vptr08;
    CALL_THIS(((uint32_t *)vtable)[1], (void *)sub);

    if (iVar5 != 0) {
        self->obj0c = iVar5;
        self->prev14 = sub;
        self->next10 = sub;
    }

    com2 = self->comObject;
    mgr = self->obj0c;
    CALL_THIS(0x401220, (void *)mgr, com2);

    mgr2 = self->obj0c;
    *(uint32_t *)(mgr2 + 0x40) = 2;
    return 0;
}
