#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stddef.h>
#include "processing.h"

void initialize_database(WordDatabase *database){
    int i;
    database->total_unique_words = 0;

    for (i = 0; i < 26; i++){
        database->daftar[i].alphabet = (char)('a' + i);
        database->daftar[i].word_count = 0;
        database->daftar[i].words = NULL;
    }
     
}

static int add_word(WordDatabase *database, const char *word){
    int alphabet_index;
    int i;
    size_t word_length;
    AlphabetGroup *group;
    char *word_copy;
    Word *new_word;

    alphabet_index = word[0] - 'a';

    if (alphabet_index < 0 || alphabet_index >= 26){
        return 1;
    }

    group = &database->daftar[alphabet_index];
    
    //memeriksa apakah kata sudah ada//
    for (i = 0; i < group->word_count; i++){
        if(strcmp(group->words[i].word, word) == 0){
            group->words[i].frequency++;
            return 1;
        }
    }

    //membuat salinan kata baru//
    word_length = strlen(word);
    word_copy = malloc(word_length + 1);

    if (word_copy == NULL){
        return 0;
    }

    memcpy(word_copy, word, word_length + 1);

    //menambahkan kapasitas array word//
    new_word = realloc(group->words, sizeof(Word) * (size_t)(group->word_count + 1));

    if (new_word == NULL){
        free(word_copy);
        return 0;
    }

    group->words = new_word;

    //menyimpan data kata baru//
    group->words[group->word_count].word = word_copy;
    group->words[group->word_count].length = (int)word_length;
    group->words[group->word_count].frequency = 1;
    group->word_count++;
    database->total_unique_words++;

    return 1;
}

void processing_line(const char *line, WordDatabase *database){
    const char *body_start;
    const char *body_end;
    ptrdiff_t body_length;
    char *body_content;
    size_t i;
    unsigned char character;
    char *token;
    size_t token_length;

    if(line == NULL || database == NULL){
        return;
    }

    body_start = strstr(line, "<body>");
    body_end = strstr(line, "</body>");

    if(body_start == NULL || body_end == NULL){
        return;
    }

    if(body_end < body_start){
        return;
    }

    body_start += strlen("<body>");

    if(body_end < body_start){
        return;
    }

    body_length = body_end - body_start;
    body_content = malloc((size_t)body_length + 1);

    if(body_content == NULL){
        return;
    }

    memcpy(body_content, body_start, (size_t)body_length);
    body_content[(size_t)body_length] = '\0';

    for(i = 0; body_content[i] != '\0'; i++){
        character = (unsigned char)body_content[i];

        if(isalpha(character)){
            body_content[i] = (char)tolower(character);
        }
        else {
            body_content[i] = ' ';
        }
    }

    token = strtok(body_content, " \t\r\n");

    while (token != NULL){
        token_length = strlen(token);

        if(token_length >= 4){
            if(!add_word(database,token)){
                free(body_content);
                return;
            }
        }

        token = strtok(NULL, " \t\r\n");
    }

    free(body_content);
}

void free_database(WordDatabase *database){
    int i;
    int j;

    if(database == NULL){
        return;
    }

    for(i = 0; i < 26; i++){
        for(j = 0; j < database->daftar[i].word_count; j++){
            free(database->daftar[i].words[j].word);
        }
        free(database->daftar[i].words);

        database->daftar[i].words = NULL;
        database->daftar[i].word_count = 0;
    }
    database->total_unique_words = 0;
}