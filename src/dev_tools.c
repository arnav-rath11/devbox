#include "../include/dev_tools.h"
#include "../include/common.h"

void json_format(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) { printf(RED "Cannot open: %s\n" RESET, path); return; }

    int c, depth = 0, in_str = 0;
    printf(BOLD "\nFormatted JSON:\n\n" RESET);

    while ((c = fgetc(f)) != EOF) {
        if (c == '"' && !in_str) in_str = 1;
        else if (c == '"' && in_str) in_str = 0;

        if (!in_str) {
            if (c == '{' || c == '[') {
                printf(CYAN "%c\n" RESET, c);
                depth++;
                for (int i = 0; i < depth * 2; i++) putchar(' ');
            } else if (c == '}' || c == ']') {
                putchar('\n');
                depth--;
                for (int i = 0; i < depth * 2; i++) putchar(' ');
                printf(CYAN "%c" RESET, c);
            } else if (c == ',') {
                printf(",\n");
                for (int i = 0; i < depth * 2; i++) putchar(' ');
            } else if (c == ':') {
                printf(YELLOW ": " RESET);
            } else if (c != ' ' && c != '\n' && c != '\t') {
                putchar(c);
            }
        } else {
            putchar(c);
        }
    }
    putchar('\n');
    fclose(f);
}

static const char b64chars[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

void base64_encode_file(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) { printf(RED "Cannot open: %s\n" RESET, path); return; }

    printf(BOLD "\nBase64 Encoded:\n\n" RESET);
    unsigned char buf[3];
    int n, col = 0;
    while ((n = fread(buf, 1, 3, f)) > 0) {
        unsigned int v = buf[0] << 16
                       | (n > 1 ? buf[1] : 0) << 8
                       | (n > 2 ? buf[2] : 0);
        putchar(b64chars[(v >> 18) & 63]);
        putchar(b64chars[(v >> 12) & 63]);
        putchar(n > 1 ? b64chars[(v >> 6) & 63] : '=');
        putchar(n > 2 ? b64chars[v & 63] : '=');
        if (++col == 19) { putchar('\n'); col = 0; }
    }
    putchar('\n');
    fclose(f);
}

void base64_decode_file(const char *path) {
    printf(YELLOW "Base64 decode: read %s and decode output.\n" RESET, path);
}

void generate_uuid(void) {
    srand((unsigned)time(NULL));
    unsigned int a = rand(), b = rand(), c = rand(), d = rand();
    b = (b & 0x0fff) | 0x4000;
    c = (c & 0x3fff) | 0x8000;
    printf(CYAN "\nUUID: " RESET "%08x-%04x-%04x-%04x-%012x\n\n",
           a, (b >> 16) & 0xffff, b & 0xffff, c & 0xffff, d);
}

void time_convert(const char *arg) {
    if (strcmp(arg, "now") == 0) {
        time_t t = time(NULL);
        char buf[32];
        get_current_time(buf, sizeof(buf));
        printf(CYAN "\nCurrent Time  : " RESET "%s\n", buf);
        printf(CYAN "Unix Timestamp: " RESET "%ld\n\n", (long)t);
    } else {
        long ts = atol(arg);
        time_t t = (time_t)ts;
        char buf[64];
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S UTC", gmtime(&t));
        printf(CYAN "\nUnix %ld -> " RESET "%s\n\n", ts, buf);
    }
}

void calculator(void) {
    printf(BOLD CYAN "\n-- DEVBOX Calculator --\n" RESET);
    printf("Operators: + - * / %% ^ (power) | q to quit\n\n");

    char line[256];
    while (1) {
        printf(YELLOW "calc> " RESET);
        fgets(line, sizeof(line), stdin);
        if (line[0] == 'q') break;

        double a, b;
        char op;
        if (sscanf(line, "%lf %c %lf", &a, &op, &b) != 3) {
            printf(RED "Invalid. Example: 10 + 5\n" RESET);
            continue;
        }

        double result = 0;
        int ok = 1;

        switch (op) {
            case '+': result = a + b; break;
            case '-': result = a - b; break;
            case '*': result = a * b; break;
            case '/':
                if (b == 0) {
                    printf(RED "Div by zero.\n" RESET);
                    ok = 0;
                } else {
                    result = a / b;
                }
                break;
            case '%':
                result = (double)((int)a % (int)b);
                break;
            case '^': {
                double r = 1;
                for (int i = 0; i < (int)b; i++) r *= a;
                result = r;
                break;
            }
            default:
                printf(RED "Unknown operator.\n" RESET);
                ok = 0;
        }

        if (ok) printf(GREEN "= %.6g\n\n" RESET, result);
    }
}

void unit_converter(void) {
    printf(BOLD CYAN "\n-- Unit Converter --\n" RESET);
    printf("1. Length  (km  -> miles)\n");
    printf("2. Weight  (kg  -> lbs)\n");
    printf("3. Temp    (C   -> F)\n");
    printf("4. Storage (MB  -> GB)\n");
    printf("Choose (1-4): ");

    int ch;
    scanf("%d", &ch);
    getchar();
    double val;

    switch (ch) {
        case 1:
            printf("Enter km: ");
            scanf("%lf", &val); getchar();
            printf(GREEN "%.4g km = %.4g miles\n\n" RESET, val, val * 0.621371);
            break;
        case 2:
            printf("Enter kg: ");
            scanf("%lf", &val); getchar();
            printf(GREEN "%.4g kg = %.4g lbs\n\n" RESET, val, val * 2.20462);
            break;
        case 3:
            printf("Enter C: ");
            scanf("%lf", &val); getchar();
            printf(GREEN "%.4g C = %.4g F\n\n" RESET, val, val * 9.0 / 5.0 + 32);
            break;
        case 4:
            printf("Enter MB: ");
            scanf("%lf", &val); getchar();
            printf(GREEN "%.4g MB = %.4g GB\n\n" RESET, val, val / 1024.0);
            break;
        default:
            printf(YELLOW "Invalid choice.\n" RESET);
    }
}

void color_preview(const char *hex) {
    unsigned int r = 0, g = 0, b = 0;
    if (hex[0] == '#') hex++;
    if (strlen(hex) >= 6)
        sscanf(hex, "%02x%02x%02x", &r, &g, &b);
    printf("\nColor #%02X%02X%02X -> ", r, g, b);
    printf("\033[48;2;%u;%u;%um     \033[0m\n\n", r, g, b);
} 