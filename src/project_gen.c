#include "../include/project_gen.h"
#include "../include/common.h"

static void make_dir(const char *path) {
    char cmd[512];
    snprintf(cmd, sizeof(cmd), "if not exist \"%s\" mkdir \"%s\"", path, path);
    system(cmd);
}

static void touch(const char *path, const char *content) {
    FILE *f = fopen(path, "w");
    if (f) { if (content) fputs(content, f); fclose(f); }
}

void create_project(const char *type) {
    char name[256];
    printf(CYAN "Project name: " RESET);
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;

    if (strcmp(type, "cproject") == 0) {
        make_dir(name);
        char buf[512];
        snprintf(buf, sizeof(buf), "%s/src", name);     make_dir(buf);
        snprintf(buf, sizeof(buf), "%s/include", name); make_dir(buf);
        snprintf(buf, sizeof(buf), "%s/build", name);   make_dir(buf);
        snprintf(buf, sizeof(buf), "%s/docs", name);    make_dir(buf);
        snprintf(buf, sizeof(buf), "%s/tests", name);   make_dir(buf);

        snprintf(buf, sizeof(buf), "%s/README.md", name);
        char readme[512];
        snprintf(readme, sizeof(readme),
            "# %s\n\nA C project.\n\n## Build\n```\nmake\n```\n", name);
        touch(buf, readme);

        snprintf(buf, sizeof(buf), "%s/Makefile", name);
        touch(buf,
            "CC = gcc\nCFLAGS = -Wall -Wextra -Iinclude\n"
            "SRC = $(wildcard src/*.c)\nOBJ = $(SRC:src/%.c=build/%.o)\n\n"
            "all: $(OBJ)\n\t$(CC) $(CFLAGS) -o build/app $^\n\n"
            "build/%.o: src/%.c\n\t$(CC) $(CFLAGS) -c $< -o $@\n\n"
            "clean:\n\trm -rf build/*.o build/app\n");

        snprintf(buf, sizeof(buf), "%s/src/main.c", name);
        touch(buf,
            "#include <stdio.h>\n\nint main(void) {\n"
            "    printf(\"Hello, World!\\n\");\n    return 0;\n}\n");

        printf(GREEN "\n✔ C Project '%s' created!\n" RESET, name);
        printf("  src/  include/  build/  docs/  tests/  README.md  Makefile\n\n");

    } else if (strcmp(type, "webapp") == 0) {
        make_dir(name);
        char buf[512];
        snprintf(buf, sizeof(buf), "%s/assets", name); make_dir(buf);

        snprintf(buf, sizeof(buf), "%s/index.html", name);
        char html[1024];
        snprintf(html, sizeof(html),
            "<!DOCTYPE html>\n<html lang=\"en\">\n<head>\n"
            "  <meta charset=\"UTF-8\">\n  <title>%s</title>\n"
            "  <link rel=\"stylesheet\" href=\"style.css\">\n</head>\n"
            "<body>\n  <h1>%s</h1>\n"
            "  <script src=\"script.js\"></script>\n</body>\n</html>\n",
            name, name);
        touch(buf, html);

        snprintf(buf, sizeof(buf), "%s/style.css", name);
        touch(buf,
            "* { box-sizing: border-box; margin: 0; padding: 0; }\n"
            "body { font-family: sans-serif; }\n");

        snprintf(buf, sizeof(buf), "%s/script.js", name);
        touch(buf, "// Main script\nconsole.log('App loaded');\n");

        printf(GREEN "\n✔ Web Project '%s' created!\n" RESET, name);
        printf("  index.html  style.css  script.js  assets/\n\n");

    } else if (strcmp(type, "cli") == 0) {
        make_dir(name);
        char buf[512];
        snprintf(buf, sizeof(buf), "%s/main.c", name);
        char cli[512];
        snprintf(cli, sizeof(cli),
            "#include <stdio.h>\n#include <string.h>\n\n"
            "int main(int argc, char *argv[]) {\n"
            "    if (argc < 2) {\n"
            "        printf(\"Usage: %s <command>\\n\");\n"
            "        return 1;\n    }\n"
            "    if (strcmp(argv[1], \"help\") == 0)\n"
            "        printf(\"Available commands: help\\n\");\n"
            "    return 0;\n}\n", name);
        touch(buf, cli);

        printf(GREEN "\n✔ CLI Project '%s' created!\n" RESET, name);
        printf("  main.c\n\n");

    } else {
        printf(RED "Unknown project type: %s\n" RESET, type);
        printf(YELLOW "Use: cproject | webapp | cli\n" RESET);
    }
}