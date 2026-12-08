#include <stdio.h>
#include "display.h"

void tampilkanData(const WordDatabase *database, int n) {
    for (int i = 0; i < 26; i++) {
        printf("%c\t{", database->daftar[i].alphabet);

        for (int j = 0; j < database->daftar[i].word_count && j < n; j++) {
            printf("%s (%d)", database->daftar[i].words[j].word, database->daftar[i].words[j].frequency);
            if (j < database->daftar[i].word_count - 1 && j < n - 1) {
                printf(", ");
            }
        }

        printf("}\n");
    }

printf("Total kata unik: %d\n", database->total_unique_words);

}
