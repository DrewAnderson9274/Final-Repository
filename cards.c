#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "cards.h"
// contains functions to create the deck, shuffle the deck, and to calc and display the card totals.

//creates the deck of 52 cards, an array of cards is sent to it, and it recieves nothing.
//this also includes the new macro I learned that wasnt covered in class or I didnt already know. The assert macro, which checks that a condition is true while the program runs.
void createDeck(card deck[]){

    assert(deck != NULL);

    char suit[4][10] = {
        "Hearts", "Spades", "Diamonds", "Clubs"
    };

    char name[13][20] = {
        "Ace", "2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King",
    };
    
    int value[13] = { 
    11, 2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10
    };
    
    int position = 0;

    card *ptr = deck;

    for (int i = 0; i < 4; i++){
        for (int j = 0; j < 13; j++){

            strcpy(ptr->suit, suit[i]);
            strcpy(ptr->name, name[j]);

            ptr->value = value[j];

            ptr++;

        }
    }
}

//shuffles the deck, recieves the deck and returns nothing
void shuffleDeck(card deck[]){

    for (int i = 51; i > 0; i--){
        int randomPosition = rand() % (i + 1);

        card temp = deck[i];

        deck[i] = deck[randomPosition];
        deck[randomPosition] = temp;
    }
}

//displays a card, recieves the card structure
void displayCard(card Card1){
    printf("%s of %s\n", Card1.name, Card1.suit);
}

//displays the current hand, it recieves an array of cards and its size, and returns the hands.
void displayHand(card hand[], int size){

    for (int i = 0; i < size; i++){
        displayCard(hand[i]);
    }

    printf("Total: %d\n", calculateTotal(hand, size));
}

// Calculates the total value of a hand, recieves the array of cards and returns its value.
int calculateTotal(card hand[], int size){
    int total = 0;
    int aces = 0;
    
    assert(hand != NULL);
    assert(size >= 0 && size <= 52);

    for (int i = 0; i < size; i++){
        total += hand[i].value;

        if (strcmp(hand[i].name, "Ace") == 0){
            aces++;
        }
    }

    // Aces initially count as 11.
    // Changes an Ace to 1 if the total exceeds 21.
    while (total > 21 && aces > 0){
        total -= 10;
        aces--;
    }

    return total;
}