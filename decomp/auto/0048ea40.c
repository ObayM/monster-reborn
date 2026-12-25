#include "../types/audio_reader.h"

/* opens a reader by name, keeping it if that works, otherwise releasing it again */
static uint32_t Probe_48ea40(uint32_t reader, uint32_t name) {
    if (reader == 0)
        return 0;
    if ((uint8_t)VCALL((void *)reader, READER_OPEN, name) != 0)
        return reader;
    VCALL((void *)reader, READER_RELEASE);
    return 0;
}

/* Tries each plugin, then PCM, ACM and DirectShow. */
GAME_FN(0x48ea40, STDCALL, uint32_t, AudioReaderFactory_Open, (uint32_t param)) {
    uint32_t name = FIELD(uint32_t, (void *)param, 4);
    if (name == 0)
        name = ADDR(String_Empty);

    uint32_t sentinel = PluginSet_Head;
    uint32_t cur = FIELD(uint32_t, (void *)sentinel, 0);

    /* the original reuses its argument slot to hold the list iterator pointer */
    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0x10);
    *slot = cur;

    while (cur != sentinel) {
        uint32_t obj = CALL(Module_CreateAudioReader, FIELD(uint32_t, (void *)cur, 0x10));
        if (obj != 0 && Probe_48ea40(obj, name) != 0)
            return obj;
        CALL(Next_0x48f070, (uint32_t)slot);
        cur = *slot;
    }

    uint32_t obj = CALL(PcmReader_Create);
    if (obj != 0 && Probe_48ea40(obj, name) != 0)
        return obj;

    obj = CALL(DShowReader_Create, 0);
    if (obj != 0 && Probe_48ea40(obj, name) != 0)
        return obj;

    obj = CALL(AcmReader_Create);
    if (obj != 0 && Probe_48ea40(obj, name) != 0)
        return obj;
    return 0;
}
