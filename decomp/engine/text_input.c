/* The text a text field holds */
#include "../types/text_input.h"

/* returns the text of the input box, or the shared empty text when there is none */
GAME_FN(0x472050, THISCALL, uint8_t*, TextInput_GetText, (TextInput *input)) {
    char *text = input->text.text;
    if (text == NULL) {
        text = (char *)&String_Empty;
    }
    return (uint8_t *)text;
}
