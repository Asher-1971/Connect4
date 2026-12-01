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