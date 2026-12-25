#include "../decomp.h"

typedef struct Vtbl Vtbl;
typedef struct Obj Obj;

/* returns field 0x0c of the object's vtbl pointer, minus the same for the second object */
GAME_FN(0x45d150, CDECLCALL, int32_t, ScreenObject_CompareLayer, (uint32_t *param_1, uint32_t *param_2)) {
    uint32_t *vtbl_1 = (uint32_t *)*param_1;
    uint32_t *vtbl_2 = (uint32_t *)*param_2;
    return (int32_t)(vtbl_1[3] - vtbl_2[3]);
}
