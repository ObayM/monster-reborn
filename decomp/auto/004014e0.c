#include "../types/session.h"

/* a method of a COM object */
#define COM_CALL(object, slot, ...) CALL_STD(FIELD(uint32_t, FIELD(uint32_t, object, 0), slot), object, ##__VA_ARGS__)

enum { COM_RELEASE = 0x08 };

/* DPN_APPLICATION_DESC */
typedef struct AppDesc {
    uint32_t size;              /* 0x00 */
    uint32_t flags;             /* 0x04 */
    uint32_t instance[4];       /* 0x08 */
    uint32_t application[4];    /* 0x18 */
    uint32_t rest[8];           /* 0x28 */
} AppDesc;

static int Guid_IsEqual(const uint32_t *a, uint32_t b_addr) {
    const uint32_t *b = (const uint32_t *)b_addr;
    return a[0] == b[0] && a[1] == b[1] && a[2] == b[2] && a[3] == b[3];
}

/* Creates two DirectPlay address objects for the chosen provider and asks the peer to search the network for hosts. */
GAME_FN(0x4014e0, THISCALL, int32_t, Session_EnumHosts, (Session *self, uint32_t arg))
{
    uint32_t address_device = 0;
    uint32_t address_host = 0;
    int32_t hr;
    uint32_t *provider = self->provider;

    self->hosts_changed = 1;

    hr = (int32_t)WIN32(CoCreateInstance, ADDR(Net_ClsidDplay8Address), 0, 7, ADDR(Net_IidDplay8Address),
                        &address_device);
    if (hr < 0)
        goto cleanup;

    hr = (int32_t)COM_CALL(address_device, ADDRESS_SET_SP, provider);
    if (hr < 0)
        goto cleanup;

    hr = (int32_t)WIN32(CoCreateInstance, ADDR(Net_ClsidDplay8Address), 0, 7, ADDR(Net_IidDplay8Address),
                        &address_host);
    if (hr < 0)
        goto cleanup;

    hr = (int32_t)COM_CALL(address_host, ADDRESS_SET_SP, provider);
    if (hr < 0)
        goto cleanup;

    /* IPX, modem and serial searches take no host name or port */
    if (!Guid_IsEqual(provider, ADDR(Net_Dp8SpIpxGuid)) && !Guid_IsEqual(provider, ADDR(Net_Dp8SpModemGuid))
        && !Guid_IsEqual(provider, ADDR(Net_Dp8SpSerialGuid))) {
        if (CALL(Multibyte_CompareLocale, self->host_name, ADDR(String_Blank)) != 0) {
            uint16_t name_wide[0x104];
            CALL(String_AnsiToWideChecked, name_wide, self->host_name, 0x104);
            uint32_t name_length = CALL(WideStr_Len, name_wide);
            hr = (int32_t)COM_CALL(address_host, ADDRESS_ADD_COMPONENT, ADDR(Session_HostNameBuffer), name_wide,
                                   name_length * 2 + 2, 1);
            if (hr < 0)
                goto cleanup;
        }
        if (self->port != 0) {
            hr = (int32_t)COM_CALL(address_host, ADDRESS_ADD_COMPONENT, ADDR(Session_HostAddress), &self->port, 4, 2);
            if (hr < 0)
                goto cleanup;
        }
    }

    {
        AppDesc desc = {0};
        desc.size = sizeof(AppDesc);
        desc.application[0] = self->app_guid[0];
        desc.application[1] = self->app_guid[1];
        desc.application[2] = self->app_guid[2];
        desc.application[3] = self->app_guid[3];

        uint32_t without_host = 0;
        if (Guid_IsEqual(provider, ADDR(Net_Dp8SpIpxGuid)) || Guid_IsEqual(provider, ADDR(Net_Dp8SpModemGuid))
            || Guid_IsEqual(provider, ADDR(Net_Dp8SpSerialGuid)))
            without_host = 1;

        hr = (int32_t)COM_CALL(self->peer, PEER_ENUM_HOSTS, &desc, address_host, address_device,
                               0, 0, 0xffffffff, 0, 0xffffffff, 0, &self->search_handle, without_host);
    }

cleanup:
    if (address_host != 0) {
        COM_CALL(address_host, COM_RELEASE);
        address_host = 0;
    }
    if (address_device != 0)
        COM_CALL(address_device, COM_RELEASE);
    return hr;
}
