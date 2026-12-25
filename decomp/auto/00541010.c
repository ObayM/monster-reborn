#include "../types/game_file.h"

/* Lets go of the one reference a stack std::string holds to its buffer. */
static void ReleaseStackString(String *temp) {
    uint8_t *text = temp->text;
    if (text != NULL) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            text[-1] = users - 1;
        }
    }
}

/* Makes the name point at a real file, writing a temporary one if needed. */
GAME_FN(0x541010, THISCALL, uint32_t, GameFile_ExtractToDisk, (GameFile *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    if (self->memory == 0) {
        return 1;
    }

    if (self->in_archive == 0 && self->in_memory == 0) {
        String *temp = (String *)(frame + 0x1c);
        temp->alloc = ORIG_STACK(uint8_t, 0xb);
        temp->text = NULL;
        temp->length = 0;
        temp->room = 0;

        CALL(String_AssignSub, temp, &self->path, 0, String_NoPosition);
        VCALL(self, GAMEFILE_CLOSE);
        CALL(String_AssignSub, &self->path, temp, 0, String_NoPosition);

        ReleaseStackString(temp);
        return 0;
    }

    String *temp = (String *)(frame + 0x0c);
    temp->alloc = ORIG_STACK(uint8_t, 0xb);
    CALL(String_Tidy, temp, 0);

    if (CALL(Path_MakeTempName, temp) != 0) {
        CALL(String_Tidy, temp, 1);
        return 2;
    }
    if (VCALL(self, GAMEFILE_SAVE_AS, temp) != 0) {
        CALL(String_Tidy, temp, 1);
        return 2;
    }

    VCALL(self, GAMEFILE_CLOSE);
    self->temporary = 1;
    CALL(String_AssignSub, &self->path, temp, 0, String_NoPosition);

    ReleaseStackString(temp);
    return 0;
}
