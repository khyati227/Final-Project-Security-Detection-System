#ifndef SECURITY_H
#define SECURITY_H

#include "types.h"

void security_init(void);

bool security_verify_access_pin(const char *pin);

bool security_verify_owner_pin(const char *pin);

void security_update(uint64_t now_ms);

// Invalid items or an unrepresentable deadline clear any previous authorization.
void security_authorize_item(Authorization *auth,
                             ItemID item,
                             uint64_t now_ms);

// Read-only check; item tracking consumes authorization after a valid removal.
// It must also preserve alerts for earlier unauthorized removals.
bool security_is_authorized(const Authorization *auth,
                            ItemID item,
                            uint64_t now_ms);

void security_clear_authorization(Authorization *auth);
const char *security_get_access_pin(void);
#endif
