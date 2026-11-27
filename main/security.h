#ifndef SECURITY_H
#define SECURITY_H

#include "types.h"

void security_init(void);

bool security_verify_access_pin(const char *pin);

bool security_verify_owner_pin(const char *pin);

void security_update(uint64_t now_ms);

void security_authorize_item(Authorization *auth,
                             ItemID item,
                             uint64_t now_ms);

bool security_is_authorized(const Authorization *auth,
                            ItemID item,
                            uint64_t now_ms);

void security_clear_authorization(Authorization *auth);

#endif