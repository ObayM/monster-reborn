#include "../types/picture.h"

/* Text_Release() with the text taken as a number */
static void release_text(uint32_t text) {
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, text - 1);
        else
            *users = count - 1;
    }
}

/* Loads the Susie plug-in in spi/if named after the file type. 1 if it can't read the file */
GAME_FN(0x546460, THISCALL, uint32_t, Picture_LoadPlugin, (Picture *self, uint8_t *file)) {
    String path = {0};
    String type = {0};
    String built = {0};
    String temp = {0};
    uint8_t allocator = (uint8_t)(uint32_t)file;

    type.alloc = allocator;
    CALL(String_Tidy, &type, 0);
    uint32_t extension = VCALL(file, 0x28, &built);
    CALL(String_AssignSub, &type, extension, 0, String_NoPosition);
    CALL(String_Tidy, &built, 1);

    path.alloc = allocator;
    CALL(String_Tidy, &path, 0);
    uint32_t prefix = CALL(String_ConcatCStrString, &temp, STR(0x5ecb40, "spi/if"), &type);
    uint32_t full = CALL(String_ConcatCStr, &built, prefix, STR(0x5ecb38, ".spi"));
    CALL(String_AssignSub, &path, full, 0, String_NoPosition);
    CALL(String_Tidy, &built, 1);
    CALL(String_Tidy, &temp, 1);
    CALL(Path_Normalize, &temp, &path);
    CALL(String_Tidy, &temp, 1);

    uint32_t filename = path.text ? (uint32_t)path.text : ADDR(String_Empty);
    uint32_t module = WIN32(LoadLibraryA, filename);
    self->module = module;
    if (!module) {
        CALL(String_Tidy, &path, 1);
        CALL(String_Tidy, &type, 1);
        return 1;
    }

    self->is_supported = WIN32(GetProcAddress, module, STR(0x5ecb2c, "IsSupported"));
    self->get_info = WIN32(GetProcAddress, module, STR(0x5ecb1c, "GetPictureInfo"));
    self->get_picture = WIN32(GetProcAddress, module, STR(0x5ecb10, "GetPicture"));
    self->file = (uint32_t)file;

    uint32_t size = VCALL(file, 0x30);
    if (size < 0x800) {
        CALL(String_Tidy, &path, 1);
        release_text((uint32_t)type.text);
        return 1;
    }

    uint32_t header = VCALL(file, 0x2c);
    uint32_t supported = CALL_STD(self->is_supported, 0, header);
    if (supported) {
        release_text((uint32_t)path.text);
        String_Reset(&path);
        release_text((uint32_t)type.text);
        return 0;
    }

    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0), PICTURE_RELEASE), self);
    release_text((uint32_t)path.text);
    String_Reset(&path);
    release_text((uint32_t)type.text);
    return 1;
}
