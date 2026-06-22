<div align="center">

# DEVBOX

**Developer Productivity Toolbox**

![Language](https://img.shields.io/badge/Language-C11-blue?style=flat-square)
![Build](https://img.shields.io/badge/Build-GCC%20%7C%20Make-green?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux-lightgrey?style=flat-square)
![Files](https://img.shields.io/badge/Source%20Files-19-orange?style=flat-square)

*Built in C · No Frameworks · Zero Dependencies*

<br>

<!-- ↓ REPLACE your-username and your-repo below ↓ -->
[![Download PDF](https://img.shields.io/badge/⬇%20Download%20README-PDF-00B4D8?style=for-the-badge&logo=adobeacrobatreader&logoColor=white)](https://github.com/arnav-rath11/devbox/raw/main/DEVBOX_README.pdf)

</div>

---

## What is DEVBOX?

DEVBOX is an all-in-one terminal productivity suite built entirely in C. No frameworks, no external libraries — just raw systems programming delivering a tool developers can actually use every day.

It combines task management, encrypted notes, a Pomodoro focus timer, file utilities, developer helpers, and project scaffolding into a single compiled binary. Run it with a command or drop into the interactive menu for a complete productivity environment right inside your terminal.

Every feature is written from scratch: XOR file encryption, Levenshtein-distance typo correction, live progress bars, binary file I/O, cross-platform terminal handling, and analytics tracking — all in under 19 source files with zero external dependencies.

---

## Technical Arsenal

### C Concepts Used

| Concept | Where Used |
|---|---|
| `struct` | `Task`, `Note`, `FocusStats` data structures in `common.h` |
| Binary File I/O | `fread` / `fwrite` in tasks, notes, and focus modules |
| Dynamic Memory | `malloc` / `free` in lock and hash modules |
| String Manipulation | `strcspn`, `strstr`, `snprintf` throughout codebase |
| Bubble Sort | Command frequency ranking in `analytics.c` |
| Levenshtein Distance | Typo suggestion engine in `help.c` |
| XOR Encryption | File lock / unlock in `lock.c` |
| Time & Date Functions | `time()`, `localtime()`, `strftime()` in `common.c` |
| Modular Programming | 15 `.c` source files, 14 `.h` headers |
| CLI Argument Parsing | `argc` / `argv` routing in `main.c` |
| Cross-platform Guards | `#ifdef _WIN32` in file utils and focus timer |
| ANSI Terminal Colors | Color output macros defined in `common.h` |
| Live Progress Bar | `\r` carriage overwrite in Pomodoro timer |

### Project Structure

```
devbox/
├── src/
│   ├── main.c          ← Entry point, command router, interactive menu
│   ├── common.c        ← Shared utilities & color macros
│   ├── tasks.c         ← Task CRUD (add, list, done, delete)
│   ├── notes.c         ← Notes CRUD + keyword search
│   ├── password.c      ← Random password generator
│   ├── lock.c          ← XOR file encryption
│   ├── hash.c          ← File checksum hashing
│   ├── focus.c         ← Pomodoro timer with live progress bar
│   ├── dashboard.c     ← Productivity overview
│   ├── file_utils.c    ← File stats, search, diff
│   ├── dev_tools.c     ← JSON, UUID, calc, converter
│   ├── project_gen.c   ← Project scaffolding templates
│   ├── analytics.c     ← Usage stats & command ranking
│   ├── backup.c        ← Backup and CSV export
│   └── help.c          ← Help + Levenshtein typo correction
├── include/            ← 14 header files
├── data/               ← Runtime data (auto-created)
├── build/
└── Makefile
```

---

## GCC Setup & Build

### Step 1 — Verify GCC

```cmd
gcc --version
```

If not found, install via MSYS2:

```bash
pacman -S mingw-w64-ucrt-x86_64-gcc
```

> **Alternative:** Download pre-built GCC binaries directly from [winlibs.com](https://winlibs.com) — no MSYS2 required.

### Step 2 — Add GCC to PATH

1. `Win + S` → **Environment Variables**
2. System variables → **Path** → Edit → New
3. Add your GCC bin path, e.g. `D:\msys64\ucrt64\bin`
4. OK → OK → OK → reopen CMD

### Step 3 — Compile

```cmd
cd D:\devbox
gcc -Wall -Iinclude -std=c11 -o devbox src/*.c -lm
```

### Step 4 — Add devbox to PATH

Add your devbox folder to PATH (same process as Step 2):

```
D:\devbox
```

Now `devbox` works from any directory in CMD.

---

## How to Use

### Interactive Menu

```cmd
devbox
```

Opens a numbered menu. Type a number and press Enter.

### Tasks

```cmd
devbox task add
devbox task list
devbox task done 1
devbox task delete 1
```

### Notes

```cmd
devbox note add
devbox note list
devbox note search "keyword"
devbox note delete 2
```

### Password Generator

```cmd
devbox password 20
# Generates a cryptographically random 20-character password
```

### Focus Timer (Pomodoro)

```cmd
devbox focus start 25
# Live progress bar counts down in the terminal

devbox focus stats
# Total sessions, time focused, and streaks
```

### Dashboard

```cmd
devbox dashboard
# Productivity overview: tasks, notes, focus, and recent activity
```

### File Encryption

```cmd
devbox lock secret.txt
# Encrypts file using XOR cipher → secret.txt.enc

devbox unlock secret.txt.enc
# Decrypts the .enc file back to original

devbox hash report.txt
# Outputs checksum hash of the file
```

### Developer Tools

```cmd
devbox uuid
devbox time now
devbox time 1781913600
devbox calc
devbox convert
devbox color "#00FF00"
devbox json data.json
devbox encode file.txt
devbox stats main.c
devbox compare a.txt b.txt
```

### Project Generator

```cmd
devbox create cproject
devbox create webapp
devbox create cli
# Scaffolds a full project directory with boilerplate files
```

### Analytics & Backup

```cmd
devbox usage
devbox report
devbox backup
devbox export notes
```

### Help System + Typo Correction

```cmd
devbox help
devbox help task
devbox manual
```

```cmd
devbox taks
# Unknown command: 'taks'
# Did you mean: task
```

---

## Full Command Reference

| Command | Description |
|---|---|
| `devbox` | Open interactive menu |
| `devbox dashboard` | Productivity overview panel |
| `devbox task add/list/done/delete` | Task management (CRUD) |
| `devbox note add/list/search/delete` | Notes management (CRUD) |
| `devbox password <len>` | Random password generator |
| `devbox lock <file>` | Encrypt file with XOR cipher |
| `devbox unlock <file.enc>` | Decrypt an encrypted file |
| `devbox hash <file>` | Compute file checksum hash |
| `devbox focus start <mins>` | Pomodoro timer with live bar |
| `devbox focus stats` | Focus session statistics |
| `devbox stats <file>` | File line / word / char statistics |
| `devbox search <pattern>` | Search files by regex pattern |
| `devbox explorer` | Interactive file browser |
| `devbox compare <f1> <f2>` | File diff comparison |
| `devbox json <file>` | Pretty-print JSON formatter |
| `devbox encode/decode <file>` | Base64 encode / decode |
| `devbox uuid` | Generate random UUID v4 |
| `devbox time now/<unix>` | Show or convert Unix timestamp |
| `devbox calc` | Interactive calculator REPL |
| `devbox convert` | Unit converter (length, weight, temp) |
| `devbox color <#hex>` | Terminal color preview |
| `devbox create cproject/webapp/cli` | Scaffold a new project directory |
| `devbox usage` | Command usage analytics |
| `devbox report` | Weekly productivity report |
| `devbox backup/restore` | Backup and restore all data |
| `devbox export notes` | Export notes to CSV file |
| `devbox help [cmd]` | Help for all or a specific command |
| `devbox manual` | Full manual with all commands |

---

## Data Storage

> All data stored locally in `data/`. Nothing leaves your machine.

| File | Contents |
|---|---|
| `data/tasks.dat` | Binary Task records (struct array) |
| `data/notes.dat` | Binary Note records (struct array) |
| `data/focus.dat` | Focus session stats and streak data |
| `data/locked.dat` | Encrypted file registry log |
| `data/usage.dat` | Command usage frequency counters |

---

## Roadmap — v2.0

- System Monitor (CPU, RAM, Disk usage in real time)
- Git Statistics dashboard (commits, branches, log viewer)
- Local SQLite Database Manager
- API Tester — mini Postman for the terminal
- QR Code Generator
- Terminal Kanban Board with drag-and-drop columns
- Markdown Viewer with syntax highlighting
- Plugin System for third-party extensions
- Themes and custom terminal UI color schemes

---

<div align="center">

**DEVBOX** · Built with raw C · No frameworks · No external libraries · Just systems programming

v1.0 · MIT License · Contributions welcome

</div>