#include <stdio.h>
#include <string.h>
#include "search.h"

void tampilanHasil(const WordDatabase *database, const char *word) {
    if (word == NULL || word[0] == '\0') {
        printf("Kata tidak valid!\n");
        return;
    }
    if (word[0] < 'a' || word[0] > 'z') {
        printf("Kata tidak valid!\n");
        return;
    }
    if (database == NULL) {
        printf("Database tidak tersedia!\n");
        return;
    }
    
    int index = word[0] - 'a';
    
    int jumlah = database->daftar[index].word_count;

    if (jumlah < 0 || (jumlah > 0 && database->daftar[index].words == NULL)) {
        printf("Data kelompok huruf tidak valid!\n");
        return;
    }
    
    int ditemukan = 0;
    for (int j = 0; j < jumlah; j++) {
        if (database->daftar[index].words[j].word == NULL) {
                printf("Data kata tidak valid!\n");
                return;
        }

        if (strcmp(database->daftar[index].words[j].word, word) == 0) {
            printf("Kata ditemukan: %s\n", word);
            printf("Frekuensi: %d\n", database->daftar[index].words[j].frequency);
            printf("Peringkat: %d\n", j + 1);

            ditemukan = 1; 
            return;
        }
            
    }

    if (ditemukan == 0) {
        printf("Kata tidak ditemukan!\n");
    }
}

   
