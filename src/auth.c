#include "auth.h"
#include "ui.h"

#include <stdio.h>
#include <string.h>

typedef struct {
    const char *username;
    const char *password;
    UserRole role;
} UserAccount;

static const UserAccount ACCOUNTS[] = {
    /* Administrators */
    {"admin",      "admin123",   ROLE_ADMIN},
    {"admin2",     "admin456",   ROLE_ADMIN},
    {"admin3",     "admin789",   ROLE_ADMIN},
    /* Store Staff */
    {"staff",      "staff123",   ROLE_STAFF},
    {"staff2",     "staff456",   ROLE_STAFF},
    {"staff3",     "staff789",   ROLE_STAFF},
    /* Management */
    {"manager",    "manager123", ROLE_MANAGEMENT},
    {"manager2",   "manager456", ROLE_MANAGEMENT},
    {"manager3",   "manager789", ROLE_MANAGEMENT}
};

static const int ACCOUNT_COUNT = (int)(sizeof(ACCOUNTS) / sizeof(ACCOUNTS[0]));

int authVerifyCredentials(const char *username, const char *password, UserRole *outRole)
{
    if (username == NULL || password == NULL) return 0;

    for (int i = 0; i < ACCOUNT_COUNT; i++) {
        if (strcmp(username, ACCOUNTS[i].username) == 0 &&
            strcmp(password, ACCOUNTS[i].password) == 0) {
            if (outRole != NULL) {
                *outRole = ACCOUNTS[i].role;
            }
            return 1;
        }
    }
    return 0;
}

const char *authRoleName(UserRole role)
{
    switch (role) {
        case ROLE_ADMIN:      return "Administrator";
        case ROLE_STAFF:      return "Store Staff";
        case ROLE_MANAGEMENT: return "Management";
        default:              return "Unknown";
    }
}

UserRole authLogin(void)
{
    char username[32];
    char password[32];
    UserRole role = ROLE_NONE;

    for (int attempt = 1; attempt <= 3; attempt++) {
        uiClear();
        uiPrintBanner("INVENTORY MANAGEMENT SYSTEM",
                      "Console Stock, Supplier & Transaction Control");
        uiPrintSectionHeader("SYSTEM LOGIN");

        printf("  Demo: admin/admin123 | staff/staff123 | manager/manager123\n");
        uiPrintDivider(62);
        printf("  Attempt %d of 3\n\n", attempt);

        if (!uiReadLine("Username : ", username, sizeof(username))) {
            return ROLE_NONE;
        }
        uiReadMaskedPassword("Password : ", password, (int)sizeof(password));

        if (authVerifyCredentials(username, password, &role)) {
            char msg[80];
            snprintf(msg, sizeof(msg), "Login successful! Welcome, %s (%s).",
                     username, authRoleName(role));
            uiSuccess(msg);
            uiPause();
            return role;
        }

        uiError("Invalid username or password.");
        if (attempt < 3) {
            uiPause();
        }
    }

    uiError("Maximum login attempts (3) exceeded. Exiting program.");
    return ROLE_NONE;
}
