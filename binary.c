#include <stdlib.h>
#include <stdio.h>
#include "binary.h"


void simpanBinary(const WordDatabase *database){

    FILE *file;
    file = fopen("data.bin", "wb");
    if (file == NULL) {
        printf("FILE GAGAL DIBUKA!\n");
        return;
    } else {
        printf("FILE BERHASIL DIBUKA!\n");
    }

    if (fwrite(&database->total_unique_words, sizeof(int), 1, file) != 1) {
        printf("Gagal menulis data!\n");
        fclose(file);
        return;
    }

    for (int i = 0; i < 26; i++){
        if (fwrite(&database->daftar[i].alphabet, sizeof(char), 1, file) != 1) {
            printf("Gagal menulis alphabet!\n");
            fclose(file);
            return;
        }
        if (fwrite(&database->daftar[i].word_count, sizeof(int), 1, file) !=1){
            printf("Gagal menulis jumlah kata!\n");
            fclose(file);
            return;
        }
    
    for(int j = 0; j < database-> daftar[i].word_count; j++){
        if (fwrite(&database->daftar[i].words[j].length, sizeof(int), 1, file) != 1) {
            printf("Gagal menulis length!\n");
            fclose(file);
            return;
        }

        if (fwrite(database->daftar[i].words[j].word, sizeof(char), database->daftar[i].words[j].length, file) != database->daftar[i].words[j].length) {
            printf("Gagal menulis kata!\n");
            fclose(file);
            return;
        }
        if (fwrite(&database->daftar[i].words[j].frequency, sizeof(int), 1, file) != 1) {
            printf("Gagal menulis frekuensi!\n");
            fclose(file);
            return;
        }
        
    }
}

fclose(file);

}

void bacaBinary(WordDatabase *database) {
    FILE *file;
    file = fopen("data.bin", "rb");
    if (file == NULL) {
        printf("FILE GAGAL DIBUKA!\n");
        return;
    } else {
        printf("FILE BERHASIL DIBUKA!\n");
    }

    if (fread(&database->total_unique_words, sizeof(int), 1, file) != 1) {
        printf("Gagal membaca data!\n");
        fclose(file);
        return;
    }

    if (database->total_unique_words < 0) {
        printf("Total kata tidak valid!\n");
        fclose(file);
        return;
    }

    int jumlah_dibaca = 0;
    for (int i = 0; i < 26; i++){
        if (fread(&database->daftar[i].alphabet, sizeof(char), 1, file) != 1){
            printf("Gagal membaca alphabet!\n");
            fclose(file);
            return;
        }

        if (fread(&database->daftar[i].word_count, sizeof(int), 1, file) != 1){
            printf("Gagal membaca jumlah kata!\n");
            fclose(file);
            return;
        }

        if (database->daftar[i].word_count < 0) {
            printf("Jumlah kata tidak valid!\n");
            fclose(file);
            return;
        }

        if (database->daftar[i].word_count > database->total_unique_words) {
            printf("Jumlah kata melebihi total kata!\n");
            fclose(file);
            return;
        }
        jumlah_dibaca += database->daftar[i].word_count;

        if (database->daftar[i].word_count > 0) {
            database->daftar[i].words = malloc(database->daftar[i].word_count * sizeof(Word));
            
            if (database->daftar[i].words == NULL) {
                printf("Gagal mengalokasikan memori!\n");
                fclose(file);
                return;
            }
        } else {
            database->daftar[i].words = NULL;
        }

        for(int j = 0; j < database-> daftar[i].word_count; j++){
            if (fread(&database->daftar[i].words[j].length, sizeof(int), 1, file) != 1) {
                printf("Gagal membaca lenght!\n");
                fclose(file);
                return;
            }

            if (database->daftar[i].words[j].length < 4) {
                printf("Panjang kata tidak valid!\n");
                fclose(file);
                return;
            }

            database->daftar[i].words[j].word = malloc(database->daftar[i].words[j].length + 1);
            
            if (database->daftar[i].words[j].word == NULL) {
                printf("Gagal mengalokasikan memori!\n");
                fclose(file);
                return;
            }
            
            if (fread(database->daftar[i].words[j].word, sizeof(char), database->daftar[i].words[j].length, file) != database->daftar[i].words[j].length){
                printf("Gagal membaca kata!\n");
                fclose(file);
                return;
            }
            
            database->daftar[i].words[j].word[database->daftar[i].words[j].length] = '\0';

            if (fread(&database->daftar[i].words[j].frequency, sizeof(int), 1, file) != 1) {
                printf("Gagal membaca frekuensi!\n");
                fclose(file);
                return;
            }
            
            if (database->daftar[i].words[j].frequency <= 0) {
                printf("Frekuensi tidak valid!\n");
                fclose(file);
                return;
            }
        }
    }

    if (jumlah_dibaca != database->total_unique_words) {
        printf("Total jumlah kata tidak sesuai!\n");
        fclose(file);
        return;
    }

    fclose(file);

    return;
    }
