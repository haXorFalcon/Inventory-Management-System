#ifndef UI_H
#define UI_H

#include "models.h"

/* Initialize console (ANSI colors on Windows, etc.) */
void uiInit(void);

/* Screen & formatting helpers */
void uiClear(void);
void uiPause(void);
void uiPrintBanner(const char *title, const char *subtitle);
void uiPrintSectionHeader(const char *title);
void uiPrintDivider(int width);

/* Status messages */
void uiSuccess(const char *msg);
void uiError(const char *msg);
void uiWarning(const char *msg);
void uiInfo(const char *msg);

/* Safe input helpers (never crash on invalid input) */
int uiReadMenuChoice(const char *prompt);
int uiReadLine(const char *prompt, char *buf, int size);
int uiReadInt(const char *prompt, int *outVal);
int uiReadPositiveInt(const char *prompt, int *outVal);
int uiReadNonNegativeInt(const char *prompt, int *outVal);
int uiReadPositiveFloat(const char *prompt, float *outVal);
void uiReadMaskedPassword(const char *prompt, char *buf, int maxLen);
int uiConfirm(const char *prompt);

/* Date/Time helper: DD-MM-YYYY HH:MM */
void uiGetCurrentDateTime(char *buf, int size);

/* String helper: case-insensitive substring check */
int uiContainsIgnoreCase(const char *haystack, const char *needle);

#endif /* UI_H */
