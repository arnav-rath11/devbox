#include "../include/password.h"
#include "../include/common.h"

void generate_password(int length) {
    if (length < 4) length = 12;
    if (length > 128) length = 128;

    const char upper[]  = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char lower[]  = "abcdefghijklmnopqrstuvwxyz";
    const char digits[] = "0123456789";
    const char syms[]   = "!@#$%^&*()_+-=[]{}|;:,.<>?";

    char all[120]; int idx = 0;
    for (int i = 0; upper[i]; i++) all[idx++] = upper[i];
    for (int i = 0; lower[i]; i++) all[idx++] = lower[i];
    for (int i = 0; digits[i]; i++) all[idx++] = digits[i];
    for (int i = 0; syms[i];  i++) all[idx++] = syms[i];

    srand((unsigned)time(NULL));
    char pass[129];

    pass[0] = upper[rand() % 26];
    pass[1] = lower[rand() % 26];
    pass[2] = digits[rand() % 10];
    pass[3] = syms[rand() % (int)strlen(syms)];

    for (int i = 4; i < length; i++)
        pass[i] = all[rand() % idx];

    /* Fisher-Yates shuffle */
    for (int i = length - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char tmp = pass[i]; pass[i] = pass[j]; pass[j] = tmp;
    }
    pass[length] = '\0';

    const char *strength;
    const char *scolor;
    if (length >= 16) { strength = "STRONG";  scolor = GREEN; }
    else if (length >= 10) { strength = "MEDIUM"; scolor = YELLOW; }
    else { strength = "WEAK";   scolor = RED; }

    printf(BOLD "\nGenerated Password (%d chars):\n" RESET, length);
    printf(CYAN "%s\n" RESET, pass);
    printf("Strength: %s%s%s\n\n", scolor, strength, RESET);
}