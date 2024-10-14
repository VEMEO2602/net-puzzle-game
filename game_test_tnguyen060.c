#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "game.h"
#include "game_aux.h"

int test_dummy() {
    return EXIT_SUCCESS;
}

int main(int argcount, char* argv[]) {
    int test = EXIT_FAILURE;

    if (argcount == 2) {
        if (strcmp(argv[1], "dummy") == 0) {
            test = test_dummy();
        }
    }

    return test;
}

