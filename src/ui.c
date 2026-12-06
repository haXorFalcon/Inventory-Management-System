#include "ui.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#else
#include <termios.h>
#include <unistd.h>
#endif

/* ANSI color codes */
#define CLR_RESET   "\033[0m"
#define CLR_BOLD    "\033[1m"
#define CLR_DIM     "\033[2m"
#define CLR_CYAN    "\033[36m"
#define CLR_B_CYAN  "\033[96m"
#define CLR_GREEN   "\033[92m"
#define CLR_RED     "\033[91m"
#define CLR_YELLOW  "\033[93m"
#define CLR_BLUE    "\033[94m"
#define CLR_WHITE   "\033[97m"

static int g_ansiEnabled = 0;

void uiInit(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            if (SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING)) {
                g_ansiEnabled = 1;
            }
        }
    }
#else
    g_ansiEnabled = 1;
#endif
}

static const char *clr(const char *code)
{
    return g_ansiEnabled ? code : "";
}

void uiClear(void)
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

static int readSingleChar(void)
{
#ifdef _WIN32
    int ch = _getch();
    if (ch == 0 || ch == 224) {
        (void)_getch(); /* Consume extended key second byte */
        return -1;
    }
    return ch;
#else
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= (tcflag_t)~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
#endif
}

void uiPause(void)
{
    printf("\n%s  Press any key to continue...%s", clr(CLR_DIM), clr(CLR_RESET));
    fflush(stdout);
    (void)readSingleChar();
    putchar('\n');
}

void uiPrintDivider(int width)
{
    printf("  ");
    for (int i = 0; i < width; i++) {
        printf("\xE2\x94\x80"); /* ─ */
    }
    printf("\n");
}

void uiPrintBanner(const char *title, const char *subtitle)
{
    const int width = 62;
    printf("\n");
    printf("  %s\xE2\x95\x94", clr(CLR_B_CYAN)); /* ╔ */
    for (int i = 0; i < width; i++) printf("\xE2\x95\x90"); /* ═ */
    printf("\xE2\x95\x97\n"); /* ╗ */

    printf("  \xE2\x95\x91%s  %-60s%s\xE2\x95\x91\n",
           clr(CLR_BOLD CLR_WHITE), title, clr(CLR_B_CYAN));

    if (subtitle != NULL && subtitle[0] != '\0') {
        printf("  \xE2\x95\x91%s  %-60s%s\xE2\x95\x91\n",
               clr(CLR_YELLOW), subtitle, clr(CLR_B_CYAN));
    }

    printf("  \xE2\x95\x9A"); /* ╚ */
    for (int i = 0; i < width; i++) printf("\xE2\x95\x90"); /* ═ */
    printf("\xE2\x95\x9D%s\n\n", clr(CLR_RESET)); /* ╝ */
}

void uiPrintSectionHeader(const char *title)
{
    printf("\n  %s%s%s\n", clr(CLR_BOLD CLR_B_CYAN), title, clr(CLR_RESET));
    printf("  %s", clr(CLR_CYAN));
    for (int i = 0; i < 62; i++) printf("\xE2\x94\x80"); /* ─ */
    printf("%s\n", clr(CLR_RESET));
}

void uiSuccess(const char *msg)
{
    printf("\n  %s[OK] %s%s\n", clr(CLR_GREEN), msg, clr(CLR_RESET));
}

void uiError(const char *msg)
{
    printf("\n  %s[ERROR] %s%s\n", clr(CLR_RED), msg, clr(CLR_RESET));
}

void uiWarning(const char *msg)
{
    printf("\n  %s[WARN] %s%s\n", clr(CLR_YELLOW), msg, clr(CLR_RESET));
}

void uiInfo(const char *msg)
{
    printf("  %s[INFO] %s%s\n", clr(CLR_B_CYAN), msg, clr(CLR_RESET));
}

int uiReadMenuChoice(const char *prompt)
{
    printf("  %s", prompt);
    fflush(stdout);

    int ch = readSingleChar();
    if (ch >= '0' && ch <= '9') {
        printf("%c\n", ch);
        return ch - '0';
    }
    putchar('\n');
    return -1;
}

int uiReadLine(const char *prompt, char *buf, int size)
{
    if (buf == NULL || size <= 0) return 0;

    printf("  %s", prompt);
    fflush(stdout);

    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return 0;
    }

    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else {
        /* Flush remaining characters on the line */
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }

    /* Trim leading/trailing whitespace */
    char *start = buf;
    while (*start && isspace((unsigned char)*start)) start++;
    if (start != buf) {
        memmove(buf, start, strlen(start) + 1);
    }
    len = strlen(buf);
    while (len > 0 && isspace((unsigned char)buf[len - 1])) {
        buf[--len] = '\0';
    }
    return 1;
}

int uiReadInt(const char *prompt, int *outVal)
{
    char line[64];
    char *endptr = NULL;
    long val;

    if (!uiReadLine(prompt, line, sizeof(line)) || line[0] == '\0') {
        return 0;
    }

    errno = 0;
    val = strtol(line, &endptr, 10);
    if (errno != 0 || endptr == line || *endptr != '\0') {
        return 0;
    }
    if (val < INT_MIN || val > INT_MAX) {
        return 0;
    }

    *outVal = (int)val;
    return 1;
}

int uiReadPositiveInt(const char *prompt, int *outVal)
{
    int v = 0;
    if (!uiReadInt(prompt, &v) || v <= 0) {
        return 0;
    }
    *outVal = v;
    return 1;
}

int uiReadNonNegativeInt(const char *prompt, int *outVal)
{
    int v = 0;
    if (!uiReadInt(prompt, &v) || v < 0) {
        return 0;
    }
    *outVal = v;
    return 1;
}

int uiReadPositiveFloat(const char *prompt, float *outVal)
{
    char line[64];
    char *endptr = NULL;
    double val;

    if (!uiReadLine(prompt, line, sizeof(line)) || line[0] == '\0') {
        return 0;
    }

    errno = 0;
    val = strtod(line, &endptr);
    if (errno != 0 || endptr == line || *endptr != '\0' || val <= 0.0) {
        return 0;
    }

    *outVal = (float)val;
    return 1;
}

void uiReadMaskedPassword(const char *prompt, char *buf, int maxLen)
{
    int idx = 0;
    printf("  %s", prompt);
    fflush(stdout);

#ifdef _WIN32
    while (1) {
        int ch = _getch();
        if (ch == '\r' || ch == '\n') {
            putchar('\n');
            break;
        } else if (ch == '\b' || ch == 127) {
            if (idx > 0) {
                idx--;
                printf("\b \b");
                fflush(stdout);
            }
        } else if (ch == 0 || ch == 224) {
            /* Consume extended key second byte */
            (void)_getch();
        } else if (isprint((unsigned char)ch) && idx < maxLen - 1) {
            buf[idx++] = (char)ch;
            putchar('*');
            fflush(stdout);
        }
    }
#else
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= (tcflag_t)~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    while (1) {
        int ch = getchar();
        if (ch == '\n' || ch == '\r' || ch == EOF) {
            putchar('\n');
            break;
        } else if (ch == 127 || ch == '\b') {
            if (idx > 0) {
                idx--;
                printf("\b \b");
                fflush(stdout);
            }
        } else if (isprint((unsigned char)ch) && idx < maxLen - 1) {
            buf[idx++] = (char)ch;
            putchar('*');
            fflush(stdout);
        }
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
#endif

    buf[idx] = '\0';
}

int uiConfirm(const char *prompt)
{
    char line[16];
    if (!uiReadLine(prompt, line, sizeof(line))) {
        return 0;
    }
    return (line[0] == 'y' || line[0] == 'Y');
}

void uiGetCurrentDateTime(char *buf, int size)
{
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    if (t != NULL) {
        strftime(buf, (size_t)size, "%d-%m-%Y %H:%M", t);
    } else {
        strncpy(buf, "00-00-0000 00:00", (size_t)(size - 1));
        buf[size - 1] = '\0';
    }
}

int uiContainsIgnoreCase(const char *haystack, const char *needle)
{
    if (haystack == NULL || needle == NULL) return 0;
    if (needle[0] == '\0') return 1;

    size_t nLen = strlen(needle);
    size_t hLen = strlen(haystack);
    if (nLen > hLen) return 0;

    for (size_t i = 0; i <= hLen - nLen; i++) {
        size_t j = 0;
        while (j < nLen &&
               tolower((unsigned char)haystack[i + j]) ==
               tolower((unsigned char)needle[j])) {
            j++;
        }
        if (j == nLen) return 1;
    }
    return 0;
}
