#include "../types/list_screen.h"

/* the name arrives as a std::string by value: cut it to its base name, show it in the name box,
 * then release its refcounted buffer */
GAME_FN(0x471460, THISCALL, void, ListScreen_SetName, (ListScreen *self, uint32_t name_0, uint32_t name_1, uint32_t name_2, uint32_t name_3)) {
    String *name = STACK_ARGS(String, 0);
    CALL(ListScreen_CutToBaseName, name);
    CALL(TextInput_SetText, &self->name, name);

    uint8_t *text = name->text;
    if (text != NULL) {
        uint8_t users = text[-1];
        if (users != 0 && users != 0xff) {
            text[-1] = users - 1;
            return;
        }
        CALL(Mem_Free, text - 1);
    }
}
