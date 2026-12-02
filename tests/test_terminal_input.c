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
    fputs("\ninvalid\n-1\n42\nAlice@1\nAlice 1\n", file);
    assert(fclose(file) == 0);

    assert(freopen(TEST_FILE, "r", stdin) != NULL);

    int value;
    assert(terminal_read_int(&value) && value == -1);
    assert(terminal_read_int(&value) && value == 42);
    char name[16];
    assert(terminal_read_name(name, sizeof name, "Player"));
    assert(strcmp(name, "Alice 1") == 0);
    assert(!terminal_read_int(&value));

    assert(fclose(stdin) == 0);
    assert(remove(TEST_FILE) == 0);
    puts("All terminal input tests passed.");
    return 0;
}
