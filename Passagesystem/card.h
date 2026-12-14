#ifndef CARD_H
#define CARD_H

#define CARD_NUMBER_LENGTH 20
#define DATE_LENGTH 11

typedef struct {
    char card_number[CARD_NUMBER_LENGTH];
    int authorized;
    char registration_date[DATE_LENGTH];
} Card;

#endif