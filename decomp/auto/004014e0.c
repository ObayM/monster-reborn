#include "../types/session.h"

/* Creates two DirectPlay address objects for the chosen provider and asks the peer to search the network for hosts. */
static int Guid_IsEqual(const uint32_t *a, uint32_t b_addr) {
    const uint32_t *b = (const uint32_t *)b_addr;
    return a[0] == b[0] && a[1] == b[1] && a[2] == b[2] && a[3] == b[3];
}

GAME_FN(0x4014e0, THISCALL, int32_t, Session_EnumHosts, (Session *self, uint32_t arg))
{
    uint32_t address_device = 0;
    uint32_t address_host = 0;
    int32_t hr;
    uint32_t *guid = self->provider;

    self->hosts_changed = 1;

    hr = (int32_t)WIN32(CoCreateInstance, ADDR(Net_ClsidDplay8Address), 0, 7, ADDR(Net_IidDplay8Address), &address_device);
    if (hr < 0) goto cleanup;

    hr = (int32_t)CALL_STD(*(uint32_t *)(*(uint32_t *)address_device + ADDRESS_SET_SP),
                           address_device, guid);
    if (hr < 0) goto cleanup;

    hr = (int32_t)WIN32(CoCreateInstance, ADDR(Net_ClsidDplay8Address), 0, 7, ADDR(Net_IidDplay8Address), &address_host);
    if (hr < 0) goto cleanup;

    hr = (int32_t)CALL_STD(*(uint32_t *)(*(uint32_t *)address_host + ADDRESS_SET_SP),
                           address_host, guid);
    if (hr < 0) goto cleanup;

    if (!Guid_IsEqual(guid, ADDR(Net_Dp8SpIpxGuid)) && !Guid_IsEqual(guid, ADDR(Net_Dp8SpModemGuid)) && !Guid_IsEqual(guid, ADDR(Net_Dp8SpSerialGuid))) {
        if (CALL(Multibyte_CompareLocale, self->host_name, ADDR(String_Blank)) != 0) {
            uint16_t name_wide[0x104];
            uint32_t name_length;
            CALL(String_AnsiToWideChecked, name_wide, self->host_name, 0x104);
            name_length = CALL(WideStr_Len, name_wide);
            hr = (int32_t)CALL_STD(*(uint32_t *)(*(uint32_t *)address_host + ADDRESS_ADD_COMPONENT),
                                   address_host, ADDR(Session_HostNameBuffer), name_wide, name_length * 2 + 2, 1);
            if (hr < 0) goto cleanup;
        }
        if (self->port != 0) {
            hr = (int32_t)CALL_STD(*(uint32_t *)(*(uint32_t *)address_host + ADDRESS_ADD_COMPONENT),
                                   address_host, ADDR(Session_HostAddress), &self->port, 4, 2);
            if (hr < 0) goto cleanup;
        }
    }

    {
        uint32_t desc[18] = {0};
        uint32_t known_provider = 0;
        uint32_t peer;
        uint32_t enum_hosts;

        desc[0] = 0x48;
        desc[6] = self->app_guid[0];
        desc[7] = self->app_guid[1];
        desc[8] = self->app_guid[2];
        desc[9] = self->app_guid[3];

        if (Guid_IsEqual(guid, ADDR(Net_Dp8SpIpxGuid)) || Guid_IsEqual(guid, ADDR(Net_Dp8SpModemGuid)) || Guid_IsEqual(guid, ADDR(Net_Dp8SpSerialGuid))) {
            known_provider = 1;
        }

        peer = self->peer;
        enum_hosts = *(uint32_t *)(*(uint32_t *)peer + PEER_ENUM_HOSTS);
        hr = (int32_t)CALL_STD(enum_hosts, peer, desc, address_host, address_device,
                               0, 0, 0xffffffff, 0, 0xffffffff, 0,
                               &self->search_handle, known_provider);
    }

cleanup:
    if (address_host != 0) {
        CALL_STD(*(uint32_t *)(*(uint32_t *)address_host + 8), address_host);
        address_host = 0;
    }
    if (address_device != 0) {
        CALL_STD(*(uint32_t *)(*(uint32_t *)address_device + 8), address_device);
    }
    return hr;
}
