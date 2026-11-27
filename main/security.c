
#include "security.h"

void security_init(void)
{
    // TODO: Initialize PIN management.
}

bool security_verify_access_pin(const char *pin)
{
    (void)pin;

    // TODO: Validate access PIN.
    return false;
}

bool security_verify_owner_pin(const char *pin)
{
    (void)pin;

    // TODO: Validate owner PIN.
    return false;
}

void security_update(uint64_t now_ms)
{
    (void)now_ms;

    // TODO: Handle PIN rotation.
}

void security_authorize_item(Authorization *auth,
                             ItemID item,
                             uint64_t now_ms)
{
    (void)auth;
    (void)item;
    (void)now_ms;

    // TODO: Authorize selected item.
}

bool security_is_authorized(const Authorization *auth,
                            ItemID item,
                            uint64_t now_ms)
{
    (void)auth;
    (void)item;
    (void)now_ms;

    // TODO: Check authorization validity.
    return false;
}

void security_clear_authorization(Authorization *auth)
{
    (void)auth;

    // TODO: Clear authorization.
}
