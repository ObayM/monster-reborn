#include "../decomp.h"

/* Searches the global list for an object whose test(name) succeeds, then tries three fallback factories */
static uint32_t Probe_48ea40(uint32_t obj, uint32_t name) {
    uint32_t vtbl;
    if (obj == 0) return 0;
    vtbl = FIELD(uint32_t, (void *)obj, 0);
    if ((uint8_t)CALL_THIS(FIELD(uint32_t, (void *)vtbl, 8), obj, name) != 0)
        return obj;
    vtbl = FIELD(uint32_t, (void *)obj, 0);
    CALL_THIS(FIELD(uint32_t, (void *)vtbl, 4), obj);
    return 0;
}

/* Tries each plugin, then PCM, ACM and DirectShow. */
GAME_FN(0x48ea40, STDCALL, uint32_t, AudioReaderFactory_Open, (uint32_t param)) {
    uint32_t name = FIELD(uint32_t, (void *)param, 4);
    uint32_t sentinel;
    uint32_t cur;
    uint32_t *slot;

    if (name == 0)
        name = ADDR(String_Empty);

    sentinel = PluginSet_Head;
    cur = FIELD(uint32_t, (void *)sentinel, 0);

    /* the original reuses its argument slot to hold the list iterator pointer */
    slot = (uint32_t *)((uint8_t *)guest_frame() + 0x10);
    *slot = cur;

    while (cur != sentinel) {
        uint32_t obj = CALL(Module_CreateAudioReader, FIELD(uint32_t, (void *)cur, 0x10));
        if (obj != 0) {
            if (Probe_48ea40(obj, name) != 0)
                return obj;
        }
        CALL(Next_0x48f070, (uint32_t)slot);
        cur = *slot;
    }

    {
        uint32_t obj = CALL(PcmReader_Create);
        if (obj != 0 && Probe_48ea40(obj, name) != 0)
            return obj;
    }
    {
        uint32_t obj = CALL(DShowReader_Create, 0);
        if (obj != 0 && Probe_48ea40(obj, name) != 0)
            return obj;
    }
    {
        uint32_t obj = CALL(AcmReader_Create);
        if (obj != 0 && Probe_48ea40(obj, name) != 0)
            return obj;
    }
    return 0;
}
