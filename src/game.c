#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "game.h"
#include "module3.h"
#include "rules.h"
#include "saveload.h"
#include "stats.h"
#include "terminal.h"

int saveGame(const GameState *game, const GameConfig *config)
{
    if (!game || !config) return 0;

    int slot = config->save_slot;
    if (slot < 1 || slot > SAVE_SLOTS) {
        time_t oldest = 0;
        slot = 0;
        for (int s = 1; s <= SAVE_SLOTS; s++) {
            char path[64];
            GameState tmp;
            int mode, diff;
            time_t when;
            save_slot_path(s, path, sizeof path);
            if (load_game_file(path, &tmp, NULL, NULL, &mode, &diff, &when) != 1) {
                slot = s;
                break;
            }
            if (slot == 0 || when < oldest) {
                slot = s;
                oldest = when;
            }
        }
    }

    char path[64];
    save_slot_path(slot, path, sizeof path);
    if (!save_game_file(path, game, &config->history,
                        config->names[PLAYER_ONE], config->names[PLAYER_TWO],
                        config->ai_mode, config->ai_difficulty)) {
        printf("Save failed.\n");
        return 0;
    }
    printf("Game saved to slot %d.\n", slot);
    return 1;
}

typedef struct {
    GameState game;
    MoveHistory history;
    char names[MAX_PLAYERS + 1][NAME_LEN];
    int ai_mode;
    int ai_difficulty;
    int slot;
    time_t saved_at;
} SaveInfo;

int loadGame(GameState *game, GameConfig *config)
{
    SaveInfo saves[SAVE_SLOTS];
    int count = 0;

    for (int s = 1; s <= SAVE_SLOTS; s++) {
        char path[64];
        SaveInfo info;
        save_slot_path(s, path, sizeof path);
        if (load_game_file(path, &info.game, &info.history, info.names,
                           &info.ai_mode, &info.ai_difficulty, &info.saved_at) != 1) {
            continue;
        }
        info.slot = s;
        int i = count++;
        while (i > 0 && saves[i - 1].saved_at < info.saved_at) {
            saves[i] = saves[i - 1];
            i--;
        }
        saves[i] = info;
    }

    if (count == 0) {
        printf("No saved games found.\n");
        return 0;
    }

    printf("\nSaved games (newest first):\n");
    for (int i = 0; i < count; i++) {
        char when[64] = "unknown time";
        struct tm *local = localtime(&saves[i].saved_at);
        if (local) strftime(when, sizeof when, "%d %b %Y, %H:%M", local);
        printf("%d. %s  %s vs %s  (%dx%d%s, %d move%s)\n", i + 1, when,
               saves[i].names[PLAYER_ONE], saves[i].names[PLAYER_TWO],
               saves[i].game.rows, saves[i].game.cols,
               saves[i].game.powerups ? ", power-ups" : "",
               saves[i].game.move_count,
               saves[i].game.move_count == 1 ? "" : "s");
    }
    printf("0. Start a new game\nEnter your choice: ");

    int choice = terminal_read_int();
    while (choice < 0 || choice > count) {
        if (choice == -1) return 0;
        printf("Enter 0-%d: ", count);
        choice = terminal_read_int();
    }
    if (choice == 0) return 0;

    SaveInfo *picked = &saves[choice - 1];
    *game = picked->game;
    config->ai_mode = picked->ai_mode;
    config->ai_difficulty = picked->ai_difficulty;
    config->save_slot = picked->slot;
    config->history = picked->history;
    memcpy(config->names, picked->names, sizeof config->names);
    config->win = false;
    config->tie = false;
    printf("\n");
    return 1;
}