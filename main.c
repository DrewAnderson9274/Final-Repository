//contains the main menu, the blackjack game display itself, and the saved balance.
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "cards.h"
#include <assert.h>

#define STARTING_BALANCE 500
#define SCORE_LIMIT 10


//Gets user input using fgets, returns the user input.
int getInput(){
    char input[50];

    if (fgets(input, sizeof(input), stdin) == NULL){
        return -1;
    }

    return atoi(input);
}

// Loads the players balance, returns the saved balance.
int loadBalance(){
    FILE *file;
    char input[50];
    int balance = 500;

    file = fopen("balance.txt", "r");

    if (file != NULL){
        if (fgets(input, sizeof(input), file) != NULL){
            balance = atoi(input);
        }

        fclose(file);
    }

    return balance;
}

// Adds a completed run to the scoreboard
void addScore(int balance)
{
    FILE *file;
    int scores[11];
    int count = 0;
    int i, j, temp;

    file = fopen("scores.txt", "r");

    if (file != NULL){
        while (count < 10 && fscanf(file, "%d", &scores[count]) == 1){
            count++;
        }

        fclose(file);
    }

    scores[count] = balance;
    count++;

    // Sorts scores from highest to lowest
    for (i = 0; i < count - 1; i++){
        for (j = i + 1; j < count; j++){
            if (scores[j] > scores[i]){
                temp = scores[i];
                scores[i] = scores[j];
                scores[j] = temp;
            }
        }
    }

    if (count > 10){
        count = 10;
    }

    file = fopen("scores.txt", "w");

    if (file != NULL){
        for (i = 0; i < count; i++){
            fprintf(file, "%d\n", scores[i]);
        }

        fclose(file);
    }
}

// Displays your best runs.
void showScoreboard(){
    FILE *file;
    int score;
    int rank = 1;

    printf("================ BEST RUNS ================\n");

    file = fopen("scores.txt", "r");

    if (file == NULL){
        printf("No completed runs yet.\n");
    }
    else{
        while (rank <= 10 && fscanf(file, "%d", &score) == 1){
            printf("%d. $%d\n", rank, score);
            rank++;
        }

        fclose(file);
    }

    printf("===============================================\n");
}

// Saves the players balance
void saveBalance(int balance){
    FILE *file;

    file = fopen("balance.txt", "w");

    if (file != NULL){
        fprintf(file, "%d\n", balance);
        fclose(file);
    }
    else{
        printf("Could not save balance.\n");
    }
}


int main(){
    srand(time(NULL));

    // Allocates memory for the deck
    card *deck = malloc(52 * sizeof(card));

    if (deck == NULL){
        printf("Memory allocation failed.\n");
        return 1;
    }

    card playerHand[52];
    card dealerHand[52];

    int balance;
    int bet;
    int choice;
    int menuChoice;
    int hasSave;
    int deckPosition;
    int playerCards;
    int dealerCards;
    int playerTotal;
    int dealerTotal;

    int playing;
    int playerTurn;

    createDeck(deck);

    printf("Welcome to Blackjack!\n");

    // Main menu
    while (1){

        FILE *file = fopen("balance.txt", "r");

        hasSave = (file != NULL);

        if (file != NULL){
            fclose(file);
        }

        printf("\n========== BLACKJACK ==========\n");

        if (hasSave){
            printf("1. Continue Game ($%d)\n", loadBalance());
        }
        else{
            printf("1. Continue Game (No saved game)\n");
        }

        printf("2. New Game\n");
        printf("3. View Scoreboard\n");
        printf("4. Exit\n");
        printf("Choose: ");

        menuChoice = getInput();

        // Continue saved game
        if (menuChoice == 1){

            if (hasSave){
                balance = loadBalance();
                playing = 1;
            }
            else{
                printf("No saved game found.\n");
                continue;
            }
        }

        // Start a new game
        else if (menuChoice == 2){

            if (hasSave){
                printf("This will erase your saved game.\n");
                printf("1. Start new game\n");
                printf("2. Cancel\n");
                printf("Choose: ");

                choice = getInput();

                if (choice != 1){
                    continue;
                }
            }

            balance = STARTING_BALANCE;
            playing = 1;

            remove("balance.txt");

            printf("\nStarting a new game with $%d!\n", balance);
        }

        // View scoreboard
        else if (menuChoice == 3){
            showScoreboard();
            continue;
        }

        // Exit
        else if (menuChoice == 4){
            break;
        }

        else{
            printf("Invalid choice.\n");
            continue;
        }

        // Blackjack game
        while (playing == 1 && balance > 0){

            printf("\nCurrent balance: $%d\n", balance);

            // Player places a bet
            printf("Enter your bet: $");
            bet = getInput();

            while (bet <= 0 || bet > balance){
                printf("Invalid bet. Enter another amount: $");
                bet = getInput();
            }

            // Shuffle deck and reset round
            shuffleDeck(deck);

            deckPosition = 0;
            playerCards = 0;
            dealerCards = 0;

            // Deal two cards to player and dealer
            playerHand[playerCards] = deck[deckPosition++];
            playerCards++;

            dealerHand[dealerCards] = deck[deckPosition++];
            dealerCards++;

            playerHand[playerCards] = deck[deckPosition++];
            playerCards++;

            dealerHand[dealerCards] = deck[deckPosition++];
            dealerCards++;

            // Display player's cards
            printf("\nYour hand:\n");
            displayHand(playerHand, playerCards);

            // Display dealer's first card
            printf("\nDealer's hand:\n");
            displayCard(dealerHand[0]);
            printf("[Hidden Card]\n");

            // Player's turn
            playerTotal = calculateTotal(playerHand, playerCards);
            playerTurn = 1;

            while (playerTotal < 21 && playerTurn == 1){

                printf("\nYour total: %d\n", playerTotal);

                printf("1. Hit\n");
                printf("2. Stand\n");
                printf("Choose: ");

                choice = getInput();

                if (choice == 1){

                    playerHand[playerCards] = deck[deckPosition++];
                    playerCards++;

                    printf("\nYou drew:\n");
                    displayCard(playerHand[playerCards - 1]);

                    playerTotal = calculateTotal(playerHand, playerCards);
                }

                else if (choice == 2){
                    playerTurn = 0;
                }

                else{
                    printf("Invalid choice.\n");
                }
            }

            // Check if player busted
            if (playerTotal > 21){

                printf("\nYou busted!\n");
                balance -= bet;
            }

            else{

                // Dealer's turn
                printf("\nDealer's hand:\n");
                displayHand(dealerHand, dealerCards);

                dealerTotal = calculateTotal(dealerHand, dealerCards);

                // Dealer must hit until reaching 17
                while (dealerTotal < 17){

                    dealerHand[dealerCards] = deck[deckPosition++];
                    dealerCards++;

                    printf("\nDealer drew:\n");
                    displayCard(dealerHand[dealerCards - 1]);

                    dealerTotal = calculateTotal(dealerHand, dealerCards);
                }

                // Display final hands
                printf("\nYour final hand:\n");
                displayHand(playerHand, playerCards);

                printf("\nDealer's final hand:\n");
                displayHand(dealerHand, dealerCards);

                // Determine winner
                if (dealerTotal > 21){

                    printf("\nDealer busted! You win!\n");
                    balance += bet;
                }

                else if (playerTotal > dealerTotal){

                    printf("\nYou win!\n");
                    balance += bet;
                }

                else if (playerTotal < dealerTotal){

                    printf("\nDealer wins!\n");
                    balance -= bet;
                }

                else{
                    printf("\nIt's a tie!\n");
                }
            }

            // Save balance after each round
            saveBalance(balance);

            printf("\nYour new balance: $%d\n", balance);

            // Ask if player wants another round
            if (balance > 0){

                printf("\nPlay another round?\n");
                printf("1. Yes\n");
                printf("2. No\n");
                printf("Choose: ");

                choice = getInput();

                if (choice != 1){
                    playing = 0;
                }
            }

            else{
                printf("\nYou ran out of money!\n");
                playing = 0;
            }
        }

        // Save completed run to scoreboard
        addScore(balance);

        // Remove completed game save
        remove("balance.txt");

        printf("\nYour run has been added to the scoreboard!\n");
    }

    // Free allocated memory
    free(deck);

    printf("\nThanks for playing Blackjack!\n");

    return 0;
}
