#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "data.h"
#include "input.h"
#include "processing.h"
#include "sorting.h"
#include "binary.h"
#include "display.h"
#include "search.h"

void remove_newline(char *text){
    text[strcspn(text, "\n")] = '\0';
}

int read_integer(int *number){
    char buffer[100];
    int value;

    if(fgets(buffer, sizeof(buffer), stdin) == NULL){
        return 0;
    }

    if(sscanf(buffer, "%d", &value) != 1){
        return -1;
    }

    *number = value;
    return 1;
}

int main(void){
    WordDatabase database;
    char filename[100];
    char word[100];
    int choice;
    int n;
    int i;
    int status;
    int binary_saved;

    binary_saved = 0;
    initialize_database(&database);

    printf("Masukan nama file input (txt): ");

    if(fgets(filename, sizeof(filename), stdin) == NULL){
        free_database(&database);
        return 1;
    }

    remove_newline(filename);

    if(filename[0] == '\0'){
        printf("Nama file tidak boleh kosong.\n");
        free_database(&database);
        return 1;
    }

    if(!read_input_file(filename, &database)){
        printf("Gagal membaca file input.\n");
        free_database(&database);
        return 1;
    }

    sort_database(&database);

    printf("\nFile berhasil dibaca dan diproses\n");
    printf("Total kata unik: %d\n", database.total_unique_words);

    while (1){
        printf("\n====================================\n");
        printf("          BIG CHALLENGE\n");
        printf("====================================\n");
        printf("1. Simpan luaran dalam file binary\n");
        printf("2. Tampilkan kata\n");
        printf("3. Cari kata\n");
        printf("4. Selesai\n");
        printf("====================================\n");
        printf("Pilihan anda: ");

        status = read_integer(&choice);

        if(status == 0){
            break;
        }

        if(status == -1){
            printf("Input harus berupa angka\n");
            continue;
        }

        switch(choice){
            
            case 1 :
                if(simpanBinary(&database)){
                    binary_saved = 1;
                    printf("Proses penyimpanan binary berhasil.\n");
                }
                else {
                    binary_saved = 0;
                    printf("Proses penyimpanan binary gagal.\n");
                }
                break;
            
            case 2 :
                if(!binary_saved){
                    printf("Menyimpan data ke file binary terlebih dahulu....\n");
                    
                    if(!simpanBinary(&database)){
                        printf("Gagal menyimpan data binary.\n");
                        break;
                    }
                    binary_saved = 1;
                }

                printf("Masukan jumlah kata (1-20): ");
                status = read_integer(&n);

                if(status == 0){
                    free_database(&database);
                    return 0;
                }

                if(status == -1 || n < 1 || n > 20){
                    printf("Jumlah kata harus antara 1 sampai 20.\n");
                    break;
                }

                free_database(&database);
                initialize_database(&database);
                
                if(!bacaBinary(&database)){
                    printf("Gagal membaca file binary\n");
                    free_database(&database);
                    initialize_database(&database);
                    break;
                }

                tampilkanData(&database, n);
                break;

            case 3 :
                if(!binary_saved){
                    printf("Menyimpan data ke file binary terlebih dahulu....\n");
                    
                    if(!simpanBinary(&database)){
                        printf("Gagal menyimpan data binary\n");
                        break;
                    }

                    binary_saved = 1;
                }

                printf("Masukan kata yang ingin dicari: ");

                if(fgets(word, sizeof(word), stdin) == NULL){
                    free_database(&database);
                    return 0;
                }

                remove_newline(word);

                if(word[0] == '\0'){
                    printf("Kata tidak boleh kosong.\n");
                    break;
                }

                for(i = 0; word[i] != '\0'; i++){
                    word[i] = (char)tolower((unsigned char)word[i]);
                }

                free_database(&database);
                initialize_database(&database);
                
                if(!bacaBinary(&database)){
                    printf("Gagal membaca file binary\n");
                    free_database(&database);
                    initialize_database(&database);
                    break;
                }

                tampilanHasil(&database, word);
                break;

            case 4 :
                printf("Progam selesai.\n");
                free_database(&database);
                return 0;

            default :
                printf("Pilihan tidak tersedia. Silahkan pilih 1-4.\n");
                break;
        }
    }

    free_database(&database);
    return 0;

}