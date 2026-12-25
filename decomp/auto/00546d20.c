#include "../types/picture.h"
#include "../pictures.h"

/* allocates and initializes a 0x30-byte PcT object */
GAME_FN(0x546d20, CDECLCALL, uint32_t, Picture_Create, (void)) {
    Picture *picture = (Picture *)(uintptr_t)CALL(Mem_Alloc, sizeof(Picture));
    if (picture == 0)
        return 0;
    picture->vtbl = ADDR(Picture_Vtable);
    picture->bmp_info = 0;
    picture->bmp = 0;
    picture->bmp_bits = 0;
    picture->ole = 0;
    picture->module = 0;
    picture->bits_handle = 0;
    picture->info_handle = 0;
    return (uint32_t)(uintptr_t)picture;
}
