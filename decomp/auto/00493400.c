#include "../decomp.h"

/* the Mp3File object: secondary dispatch table in front, WavFile base vtable at the end */
typedef struct Mp3File_Obj {
    uint32_t *vbtable;      /* 0x00  Mp3File_Vbtable */
    uint8_t unknown_04;     /* 0x04 */
    uint8_t unknown_05;     /* 0x05 */
    uint32_t unknown_08;    /* 0x08 */
    uint8_t rest[0x30];     /* 0x0c */
    uint32_t base_vtbl;     /* 0x3c  WavFile_BaseVtable */
} Mp3File_Obj;
_Static_assert(sizeof(Mp3File_Obj) == 0x40, "Mp3File_Obj");

/* allocates a 0x40-byte object, installs its vtables and returns a pointer to its embedded subobject */
GAME_FN(0x493400, CDECLCALL, uint32_t, Mp3File_Create, (void)) {
    Mp3File_Obj *obj = (Mp3File_Obj *)CALL(Mem_Alloc, 0x40);
    if (obj == 0) {
        return 0;
    }
    obj->vbtable = (uint32_t *)ADDR(Mp3File_Vbtable);
    obj->base_vtbl = ADDR(WavFile_BaseVtable);
    uint32_t sub_offset = obj->vbtable[1];
    *(uint32_t *)((uint8_t *)obj + sub_offset) = ADDR(Mp3File_Vtable);
    sub_offset = obj->vbtable[1];
    *(uint32_t *)((uint8_t *)obj + sub_offset - 4) = sub_offset - 0x3c;
    obj->unknown_08 = 0;
    obj->unknown_05 = 0;
    obj->unknown_04 = 0;
    sub_offset = obj->vbtable[1];
    return (uint32_t)obj + sub_offset;
}
