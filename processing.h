#ifndef PROCESSING_H
#define PROCESSING_H

#include "data.h"

void processing_line(const char *line, WordDatabase *database);
void initialize_database(WordDatabase *database);
void free_database(WordDatabase *database);

#endif