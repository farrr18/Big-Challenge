#include <string.h>
#include "sorting.h"

void sort_database(WordDatabase *database){
    int i, j, max_index;
    int gruop;

    Word temp;
    alphabetGruop *current_group;

    for( gruop = 0; gruop < 26; gruop++){
        current_gruop = &database->gruops[gruop];

        for(i = 0; i < current_gruop->size - 1; i++){
            max_index = i;
            
            for(j = i + 1; j < current_gruop->word_count; j++){
                if(current_gruop->words[j].frequency > current_gruop->words[max_index].frequency){
                    max_index = j;
                }
                else if(current_gruop->words[j].frequency == current_gruop->words[max_index].frequency){
                    if(strcmp(current_gruop->words[j].word, current_gruop->words[max_index].word) < 0){
                        max_index = j;
                    }
                }
            }

            if(max_index != i){
                temp = current_gruop->words[i];
                current_gruop->words[i] = current_gruop->words[max_index];
                current_gruop->wods[max_index] = temp;
            }
        }
    }
}