#include <stdio.h>
#include <string.h>
#include "parser.h"

int load_targets(const char *filename, char targets[MAX_TARGETS][256]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening targets file");
        return 0;
    }

    int count = 0;
    while (fgets(targets[count], 256, file) && count < MAX_TARGETS) {
        // Remove the newline character at the end of each line
        targets[count][strcspn(targets[count], "\n")] = 0;
        count++;
    }

    fclose(file);
    return count;
}