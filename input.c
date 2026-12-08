#include <stdio.h>
#include "input.h"
#include "processing.h"

int read_input_file(const char *filename, WordDatabase *database){
    FILE *file = fopen(filename, "r");
    if (file == NULL){
        fprintf(stderr, "Error Membuka File %s\n", filename);
        return  0;
    }

    char buffer[7000];
    while(fgets(buffer, sizeof(buffer), file) != NULL){
        processing_line(buffer, database);
    }

    if(ferror(file)){
        fprintf(stderr, "Error terjadi kesalahan saat membaca file %s\n", filename);
        fclose(file);
        return 0;
    }

    if(fclose(file)!= 0){
        fprintf(stderr, "Error Gagal menutup file %s\n", filename);
        return 0;
    }
    
    return 1;
}