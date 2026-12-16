#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "cards.h"

//gets user input using fgets
int getInput(){
    char input[50];

    if (fgets(input, sizeof(input), stdin) == NULL)
    {
        return -1;
    }

    return atoi(input);
}

int main(){

    //declares the ints.
    int playerTotal;
    int dealerTotal;
    int balance = 1000;
    int bet;



}