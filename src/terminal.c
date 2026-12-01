#include <stdio.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#  include <windows.h>
#endif

#include "terminal.h"
#include "rules.h"

int terminal_read_int(void) {
    char input[128];

    while (1) {
        if (!fgets(input, sizeof input, stdin)) {
            return -1;
        }
        if (!strchr(input, '\n')) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            if (ch == EOF) return -1;
            printf("enter a valid number: ");
            continue;
        }

        errno = 0;
        char *end;
        long value = strtol(input, &end, 10);
        if (errno == ERANGE || value < INT_MIN || value > INT_MAX ||
            end == input) {
            printf("enter a valid number: ");
            continue;
        }

        while (*end == ' ' || *end == '\t') end++;
        if (*end != '\n' && *end != '\r' && *end != '\0') {
            printf("enter a valid number: ");
            continue;
        }
        return (int)value;
    }
}

int terminal_validate_board_size(int size) {
    return size >= MIN_SIZE && size <= MAX_SIZE;
}

void terminal_init_board(GameState *game) {
    if (!game || !terminal_validate_board_size(game->rows) ||
        !terminal_validate_board_size(game->cols)) {
        return;
    }

    for (int r = 0; r < game->rows; r++) {
        for (int c = 0; c < game->cols; c++) {
            game->board[r][c] = EMPTY;
        }
    }
    game->piece_count = 0;
    game->move_count = 0;
    game->current_player = PLAYER_ONE;
    for (int i = 0; i <= MAX_PLAYERS; i++) {
        game->bomb_used[i] = false;
        game->anvil_used[i] = false;
    }
}

void terminal_print_board(const GameState *game) {
    if (!game) return;

    //Two-digit column numbers need wider cells so pieces stay lined up//
    int width = game->cols > 9 ? 3 : 2;

    for (int c = 0; c < game->cols; c++) {
        printf("%-*d", width, c + 1);
    }
    printf("\n");

    for (int r = game->rows - 1; r >= 0; r--) {
        for (int c = 0; c < game->cols; c++) {
            char piece = game->board[r][c] == P1 ? 'X'
                       : game->board[r][c] == P2 ? 'O'
                       : '.';
            printf("%-*c", width, piece);
        }
        printf("\n");
    }
}

void terminal_clear_screen(void) {
#ifdef _WIN32
    static bool ready = false;
    if (!ready) {
        HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD mode;
        if (GetConsoleMode(out, &mode)) {
            SetConsoleMode(out, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
        }
        ready = true;
    }
#endif
    //2J = clear screen, 3J = clear scrollback, H = cursor to top left//
    printf("\033[2J\033[3J\033[H");
    fflush(stdout);
}

static char *read_line(char *buf, size_t size) {
    while (1) {
        if (!fgets(buf, (int)size, stdin)) return NULL;
        if (strchr(buf, '\n')) break;
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        if (ch == EOF) return NULL;
        printf("Too long, try again: ");
    }
    char *start = buf;
    while (isspace((unsigned char)*start)) start++;
    char *end = start + strlen(start);
    while (end > start && isspace((unsigned char)end[-1])) *--end = '\0';
    return start;
}

int terminal_read_name(char *out, size_t size, const char *fallback) {
    char line[128];
    while (1) {
        char *input = read_line(line, sizeof line);
        if (!input) return 0;
        if (input[0] == '\0') {               /* just Enter: use the default */
            snprintf(out, size, "%s", fallback);
            return 1;
        }
        size_t len = strlen(input);
        bool ok = len < size;
        for (size_t i = 0; ok && i < len; i++) {
            if (!isprint((unsigned char)input[i])) ok = false;
        }
        if (ok) {
            memcpy(out, input, len + 1);
            return 1;
        }
        printf("Names can be up to %d letters, numbers or spaces: ",
               (int)size - 1);
    }
}


