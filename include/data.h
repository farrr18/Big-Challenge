#ifndef DATA_H
#define DATA_H

typedef struct {
    char *word;
    int length;
    int frequency;
} Word;

typedef struct {
    char alphabet;
    int word_count;
    Word *words;
} AlphabetGroup;

typedef struct {
    int total_unique_words;
    AlphabetGroup daftar[26];
} WordDatabase;

#endif