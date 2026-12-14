#ifndef ACCESS_SYSTEM_H
#define ACCESS_SYSTEM_H

#include <stddef.h>
#include "card.h"

typedef struct {
    Card *cards;
    size_t card_count;
    size_t capacity;
} AccessSystem;

int initialize_system(AccessSystem *system);
void free_system(AccessSystem *system);

void list_cards(const AccessSystem *system);
void add_card(AccessSystem *system);
void change_authorization(AccessSystem *system);
void scan_card(const AccessSystem *system);
void open_door(void);

Card *find_card(AccessSystem *system,
                const char *card_number);

#endif