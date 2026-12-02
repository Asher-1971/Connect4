#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "terminal.h"

#define TEST_FILE "test_terminal_input.txt"

int main(void)
{
    FILE *file = fopen(TEST_FILE, "w");
    assert(file != NULL);
    fputs("\ninvalid\n-1\n42\nAlice@1\nAlice 1\nx\n99\nu\nb\n2\n1\n2\na\n",
          file);
    assert(fclose(file) == 0);

    assert(freopen(TEST_FILE, "r", stdin) != NULL);

    int value;
    assert(terminal_read_int(&value) && value == -1);
    assert(terminal_read_int(&value) && value == 42);
    char name[16];
    assert(terminal_read_name(name, sizeof name, "Player"));
    assert(strcmp(name, "Alice 1") == 0);

    GameState game = {0};
    game.rows = 6;
    game.cols = 7;
    game.win_length = 4;
    game.powerups = true;
    terminal_init_board(&game);
    char error[128];
    Move move = terminal_read_move(&game, 0, error, sizeof error);
    assert(move.col == -3 && strcmp(error, "Invalid input.") == 0);
    move = terminal_read_move(&game, 0, error, sizeof error);
    assert(move.col == -3 && strcmp(error, "Invalid column.") == 0);
    move = terminal_read_move(&game, 0, error, sizeof error);
    assert(move.col == -3 && strcmp(error, "You can't undo right now.") == 0);
    move = terminal_read_move(&game, 0, error, sizeof error);
    assert(move.col == 1 && move.type == MOVE_BOMB);

    GameState full_column = {0};
    full_column.rows = 6;
    full_column.cols = 7;
    full_column.win_length = 4;
    terminal_init_board(&full_column);
    for (int row = 0; row < full_column.rows; row++) {
        full_column.board[row][0] = row % 2 == 0 ? P1 : P2;
    }
    full_column.move_count = full_column.rows;
    full_column.piece_count = full_column.rows;
    move = terminal_read_move(&full_column, 0, error, sizeof error);
    assert(move.col == -3 && strcmp(error, "That column is full.") == 0);
    move = terminal_read_move(&full_column, 0, error, sizeof error);
    assert(move.col == 1 && move.type == MOVE_NORMAL);

    move = terminal_read_move(&game, 0, error, sizeof error);
    assert(move.col == -1);

    assert(!terminal_read_int(&value));

    assert(fclose(stdin) == 0);
    assert(remove(TEST_FILE) == 0);
    puts("All terminal input tests passed.");
    return 0;
}
