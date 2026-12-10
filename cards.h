#ifndef CARDS_H
#define CARDS_H

//structure for a singular card
typedef struct{
    char suit[10];
    char name[10];
    char value;

} card;

void createDeck(card deck[]);
void shuffleDeck(card deck[]);
void displayCard(card card);
void displayHand(card hand[], int size);
int calculateTotal(card hand[], int size);


#endif