
#include "security.h"
#include <string.h>

// Fixed demonstration credentials; never print these to the serial monitor.
static const char access_pin[] = "1234";
static const char owner_pin[] = "123456";

void security_init(void)
{
    // Fixed PINs require no mutable authentication state.
}

bool security_verify_access_pin(const char *pin)
{
    return pin != NULL && strncmp(pin, access_pin, sizeof(access_pin)) == 0;
}

bool security_verify_owner_pin(const char *pin)
{
    return pin != NULL && strncmp(pin, owner_pin, sizeof(owner_pin)) == 0;
}

void security_update(uint64_t now_ms)
{
    (void)now_ms;

    // Fixed demonstration PINs do not rotate.
}

static bool is_valid_item(ItemID item)
{
    return item == ITEM_HANDBAG || item == ITEM_WATCH || item == ITEM_JEWELRY;
}

void security_authorize_item(Authorization *auth,
                             ItemID item,
                             uint64_t now_ms)
{
    if (auth == NULL) {
        return;
    }

    // Reject invalid requests without leaving an older authorization active.
    if (!is_valid_item(item) || now_ms > UINT64_MAX - AUTHORIZATION_TIMEOUT_MS) {
        security_clear_authorization(auth);
        return;
    }

    auth->authorized_item = item;
    auth->expires_at_ms = now_ms + AUTHORIZATION_TIMEOUT_MS;
    auth->active = true;
}

bool security_is_authorized(const Authorization *auth,
                            ItemID item,
                            uint64_t now_ms)
{
    return auth != NULL && auth->active && is_valid_item(item) &&
           auth->authorized_item == item && now_ms < auth->expires_at_ms;
}

void security_clear_authorization(Authorization *auth)
{
    if (auth == NULL) {
        return;
    }

    auth->active = false;
    auth->authorized_item = ITEM_EMPTY;
    auth->expires_at_ms = 0;
}

const char *security_get_access_pin(void)
{
    return access_pin;
}