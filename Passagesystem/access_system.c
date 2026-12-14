#include "access_system.h"
#include "input.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>

/* Starta systemet */
int initialize_system(AccessSystem *system)
{
    system->card_count = 0;
    system->capacity = 4;

    system->cards = malloc(
        system->capacity * sizeof(Card)
    );

    if (system->cards == NULL) {
        printf("Fel: Kunde inte allokera minne.\n");
        system->capacity = 0;
        return 0;
    }

    return 1;
}

/* Frigör minne */
void free_system(AccessSystem *system)
{
    free(system->cards);

    system->cards = NULL;
    system->card_count = 0;
    system->capacity = 0;
}

/* Sök efter ett kort */
Card *find_card(AccessSystem *system,
                const char *card_number)
{
    for (size_t i = 0; i < system->card_count; i++) {

        if (strcmp(system->cards[i].card_number,
                   card_number) == 0) {

            return &system->cards[i];
        }
    }

    return NULL;
}

/* Öka arrayens kapacitet */
static int resize_cards(AccessSystem *system)
{
    if (system->capacity > SIZE_MAX / 2) {
        return 0;
    }

    size_t new_capacity = system->capacity * 2;

    if (new_capacity > SIZE_MAX / sizeof(Card)) {
        return 0;
    }

    Card *temp = realloc(
        system->cards,
        new_capacity * sizeof(Card)
    );

    if (temp == NULL) {
        printf("Fel: Kunde inte utöka minnet.\n");
        return 0;
    }

    system->cards = temp;
    system->capacity = new_capacity;

    return 1;
}

/* Visa alla registrerade kort */
void list_cards(const AccessSystem *system)
{
    printf("\n========== KORTREGISTER ==========\n");

    if (system->card_count == 0) {
        printf("Det finns inga registrerade kort.\n");
        return;
    }

    for (size_t i = 0; i < system->card_count; i++) {

        printf("\nKortnummer: %s\n",
               system->cards[i].card_number);

        printf("Behörighet: %s\n",
               system->cards[i].authorized
               ? "Ja" : "Nej");

        printf("Registreringsdatum: %s\n",
               system->cards[i].registration_date);
    }

    printf("\nTotalt antal kort: %zu\n",
           system->card_count);
}

/* Lägg till ett nytt kort */
void add_card(AccessSystem *system)
{
    char number[CARD_NUMBER_LENGTH];
    int authorization;

    if (!read_line("Ange kortnummer: ",
                   number, sizeof(number))) {
        return;
    }

    if (strlen(number) == 0) {
        printf("Kortnumret får inte vara tomt.\n");
        return;
    }

    if (find_card(system, number) != NULL) {
        printf("Kortet finns redan registrerat.\n");
        return;
    }

    if (system->card_count == system->capacity) {
        if (!resize_cards(system)) {
            return;
        }
    }

    printf("\n1. Ge behörighet\n");
    printf("2. Ingen behörighet\n");

    if (!read_int("Välj behörighet: ", &authorization)) {
        return;
    }

    if (authorization != 1 && authorization != 2) {
        printf("Ogiltigt val.\n");
        return;
    }

    Card new_card;

    strcpy(new_card.card_number, number);

    new_card.authorized = (authorization == 1);

    time_t now = time(NULL);
    struct tm *date = localtime(&now);

    if (date == NULL ||
        strftime(new_card.registration_date,
                 DATE_LENGTH,
                 "%Y-%m-%d",
                 date) == 0) {

        strcpy(new_card.registration_date, "Okänt datum");
    }

    system->cards[system->card_count] = new_card;
    system->card_count++;

    printf("\nKortet har registrerats!\n");
}

/* Ändra behörighet */
void change_authorization(AccessSystem *system)
{
    char number[CARD_NUMBER_LENGTH];
    int choice;

    if (!read_line("Ange kortnummer: ",
                   number, sizeof(number))) {
        return;
    }

    Card *card = find_card(system, number);

    if (card == NULL) {
        printf("Kortet kunde inte hittas.\n");
        return;
    }

    printf("\nNuvarande behörighet: %s\n",
           card->authorized ? "Ja" : "Nej");

    printf("\n1. Ge behörighet\n");
    printf("2. Återkalla behörighet\n");

    if (!read_int("Välj alternativ: ", &choice)) {
        return;
    }

    if (choice == 1) {
        card->authorized = 1;
        printf("Behörighet har beviljats.\n");
    }
    else if (choice == 2) {
        card->authorized = 0;
        printf("Behörighet har återkallats.\n");
    }
    else {
        printf("Ogiltigt val.\n");
    }
}

/* Simulera kortskanning */
void scan_card(const AccessSystem *system)
{
    char number[CARD_NUMBER_LENGTH];

    if (!read_line("Skanna kort (ange kortnummer): ",
                   number, sizeof(number))) {
        return;
    }

    const Card *card = NULL;

    for (size_t i = 0; i < system->card_count; i++) {

        if (strcmp(system->cards[i].card_number,
                   number) == 0) {

            card = &system->cards[i];
            break;
        }
    }

    printf("\n========== KORTLÄSARE ==========\n");

    if (card == NULL) {
        printf("[RÖD STATUSLAMPA]\n");
        printf("Okänt kort! Tillträde nekas.\n");
    }
    else if (card->authorized) {
        printf("[GRÖN STATUSLAMPA]\n");
        printf("Kortet är godkänt. Dörren öppnas.\n");
    }
    else {
        printf("[RÖD STATUSLAMPA]\n");
        printf("Kortet saknar behörighet. Tillträde nekas.\n");
    }
}

/* Öppna dörren på distans */
void open_door(void)
{
    printf("\nFjärröppning aktiverad!\n");
    printf("[GRÖN STATUSLAMPA]\n");
    printf("Dörren är öppen.\n");

    printf("Dörren stängs om 3 sekunder...\n");

    time_t start = time(NULL);

    while (time(NULL) - start < 3) {
        /* Väntar i tre sekunder */
    }

    printf("\nDörren är stängd.\n");
    printf("[SLÄCKT STATUSLAMPA]\n");
}