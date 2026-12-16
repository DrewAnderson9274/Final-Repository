#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "cards.h"

//creates the deck
void createDeck(card deck[]){

    char suit[4][10] = {
        "Hearts" "Spades" "Diamonds" "Clubs"
    };

    char name[13][20] = {
        "ace of" "2" "3" "4" "5" "6" "7" "8" "9" "10" "Jack of" "Queen of" "King of"
    };
    
    char value[14] = {
        "1" "2" "3" "4" "5" "6" "7" "8" "9" "10" "10" "10" "10" "10" "11"
    };
    
    int position = 0;

      for (int i = 0; i < 4; i++){
        
        for (int j = 0; j < 13; j++){
            strcpy(deck[position].suit, suit[i]);
            strcpy(deck[position].name, name[j]);

            deck[position].value = value[j];

            position++;
        }
    }
}

//shuffles the deck
void shuffleDeck(card deck[]){

    for (int i = 51; i > 0; i--)
    {
        int randomPosition = rand() % (i + 1);

        card temp = deck[i];

        deck[i] = deck[randomPosition];
        deck[randomPosition] = temp;
    }
}

//displays a card
void displayCard(card Card1){
    printf("%s of %s\n", Card1.name, Card1.suit);
}

//displays the current hand
void displayHand(card hand[], int size){

    for (int i = 0; i < size; i++){
        displayCard(hand[i]);
    }

    printf("Total: %d\n", calculateTotal(hand, size));
}

// Calculates the total value of a hand
int calculateTotal(card hand[], int size){
    int total = 0;
    int aces = 0;

    for (int i = 0; i < size; i++){
        total += hand[i].value;

        if (strcmp(hand[i].name, "Ace") == 0)
        {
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