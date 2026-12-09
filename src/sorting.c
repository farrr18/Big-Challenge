#include <string.h>
#include "sorting.h"

void sort_database(WordDatabase *database){
    int i, j, max_index;
    int group;

    Word temp;
    AlphabetGroup *current_group;

    for( group = 0; group < 26; group++){
        current_group = &database->daftar[group];

        for(i = 0; i < current_group->word_count - 1; i++){
            max_index = i;
            
            for(j = i + 1; j < current_group->word_count; j++){
                if(current_group->words[j].frequency > current_group->words[max_index].frequency){
                    max_index = j;
                }
                else if(current_group->words[j].frequency == current_group->words[max_index].frequency){
                    if(current_group->words[j].length > current_group->words[max_index].length){
                        max_index = j;
                    }

                    else if(current_group->words[j].length == current_group->words[max_index].length){
                        if(strcmp(current_group->words[j].word, current_group->words[max_index].word) < 0){
                            max_index = j;
                        }
                    }
                }
            }

            if(max_index != i){
                temp = current_group->words[i];
                current_group->words[i] = current_group->words[max_index];
                current_group->words[max_index] = temp;
            }
        }
    }
}