#include "../types/popup.h"

/* builds an empty popup: active screen object with the shared vtable, no answer, opening fade */
GAME_FN(0x43ff80, THISCALL, void *, Popup_Construct, (Popup *popup)) {
    CALL(ScreenObject_Construct, popup, 1);
    popup->vtbl = ADDR(Popup_Vtable);
    popup->answer = 0;
    popup->dragging = 0;
    popup->done = 0;
    popup->layer = 0x700;
    popup->fade = 0x100;
    return popup;
}
