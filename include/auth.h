#ifndef AUTH_H
#define AUTH_H

#include "models.h"

/* Prompt user for credentials (max 3 attempts). Returns ROLE_NONE on failure. */
UserRole authLogin(void);

/* Human-readable role name */
const char *authRoleName(UserRole role);

/* Default test/demo credentials helper */
int authVerifyCredentials(const char *username, const char *password, UserRole *outRole);

#endif /* AUTH_H */
