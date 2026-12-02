#ifndef TERMINAL_H
#define TERMINAL_H

#include <stdbool.h>
#include <stddef.h>

#include "header.h"

/* Reads an integer into out; returns false only when input closes or out is
 * NULL. Invalid lines are rejected and prompted again. */
bool terminal_read_int(int *out);
int terminal_validate_board_size(int size);
void terminal_init_board(GameState *game);
void terminal_print_board(const GameState *game);
void terminal_clear_screen(void);
/* Reads up to size-1 letters, numbers, or spaces into out; an empty line gives
 * fallback. Returns 0 if input has closed. */
int terminal_read_name(char *out, size_t size, const char *fallback);
/* Returns col -3 for invalid input and writes its message to error when given. */
Move terminal_read_move(const GameState *game, int undos_left,
                        char *error, size_t error_size);

#endif