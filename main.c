#include <stdio.h>
#include <stdlib.h>
#include <time.h>


char* deck = NULL;
int deckSize = 0;
int cardPosition = 0;

char* dealerHand = NULL;
char dealerHandSize;
char dealerHandTotal = 0;
char dealerHasAce = 0;

#define maxNumHands 1000

char numPlayerHands = 0;
char** playerHands;
char* playerHandSize;
char* playerHandTotal;
char* playerHasAce;
int* playerHandBet;
char* playerHandFinished;
int totalBet = 0;

char currentHandAsk = 1;

int currentCount = 0;

// global settings
char sameRNGEachGame = 0;
int shoeSizeInDecks = 6;
int shoePenetration = 3 * 52;
int minAutoStandHard = 21;
int minAutoStandSoft = 21;
int minDealerStandHard = 17;
int minDealerStandSoft = 17;
char blackjackPays3To2 = 1;
double handTieBetRewardRatio = 0.0;
int maxNumPlayerHands = 5;
char allowDebt = 0;
char autoPlayEnabled = 0;
char autoBetEnabled = 1;
char autoBetSize = 10;
char printRoundNumbers = 1;
char printNumberCardsLeft = 0;
char printShufflingDeck = 1;
char printAutoPlayActions = 1;
char printAutoPlayConditions = 1;
char showBasicStrategyPlay = 0;
char showRunningCount = 1;
char showTrueCount = 1;

// Note: auto play allows debt and splits and doubles whenever told by the currentPlayingStrategySheet

int roundNumber = 0;
int playerChips = 1000;
int handWins = 0;
int handTies = 0;
int handLosses = 0;
int blackjacks = 0;
int hits = 0;
int doubles = 0;
int splits = 0;
int stands = 0;
int cardFrequency[13];

char in[100];

char strategyCoding[4] = {'h','d','s','-'}; // characters symbolizing hit, double, split, stand so the program can read them in the tables

// first 20 rows hard, next 9 rows soft, next 10 rows splits. columns are for dealer card 23456789TA
char modifiableStrategySheet[39][10] =
{
    {'-','-','-','-','-','-','-','-','-','-'}, // H21
    {'-','-','-','-','-','-','-','-','-','-'}, // H20
    {'-','-','-','-','-','-','-','-','-','-'}, // H19
    {'-','-','-','-','-','-','-','-','-','-'}, // H18
    {'-','-','-','-','-','-','-','-','-','-'}, // H17
    {'h','h','h','h','h','h','h','h','h','h'}, // H16
    {'h','h','h','h','h','h','h','h','h','h'}, // H15
    {'h','h','h','h','h','h','h','h','h','h'}, // H14
    {'h','h','h','h','h','h','h','h','h','h'}, // H13
    {'h','h','h','h','h','h','h','h','h','h'}, // H12
    {'h','h','h','h','h','h','h','h','h','h'}, // H11
    {'h','h','h','h','h','h','h','h','h','h'}, // H10
    {'h','h','h','h','h','h','h','h','h','h'}, // H9
    {'h','h','h','h','h','h','h','h','h','h'}, // H8
    {'h','h','h','h','h','h','h','h','h','h'}, // H7
    {'h','h','h','h','h','h','h','h','h','h'}, // H6
    {'h','h','h','h','h','h','h','h','h','h'}, // H5
    {'h','h','h','h','h','h','h','h','h','h'}, // H4
    {'h','h','h','h','h','h','h','h','h','h'}, // H3
    {'h','h','h','h','h','h','h','h','h','h'}, // H2
    
    {'-','-','-','-','-','-','-','-','-','-'}, // S21 (A10)
    {'-','-','-','-','-','-','-','-','-','-'}, // S20 (A9)
    {'-','-','-','-','-','-','-','-','-','-'}, // S19 (A8)
    {'-','-','-','-','-','-','-','-','-','-'}, // S18 (A7)
    {'-','-','-','-','-','-','-','-','-','-'}, // S17 (A6)
    {'h','h','h','h','h','h','h','h','h','h'}, // S16 (A5)
    {'h','h','h','h','h','h','h','h','h','h'}, // S15 (A4)
    {'h','h','h','h','h','h','h','h','h','h'}, // S14 (A3)
    {'h','h','h','h','h','h','h','h','h','h'}, // S13 (A2)

    {'h','h','h','h','h','h','h','h','h','h'}, // AA
    {'-','-','-','-','-','-','-','-','-','-'}, // 1010
    {'-','-','-','-','-','-','-','-','-','-'}, // 99
    {'h','h','h','h','h','h','h','h','h','h'}, // 88
    {'h','h','h','h','h','h','h','h','h','h'}, // 77
    {'h','h','h','h','h','h','h','h','h','h'}, // 66
    {'h','h','h','h','h','h','h','h','h','h'}, // 55
    {'h','h','h','h','h','h','h','h','h','h'}, // 44
    {'h','h','h','h','h','h','h','h','h','h'}, // 33
    {'h','h','h','h','h','h','h','h','h','h'}, // 22
};
char basicStrategySheet[39][10] =
{
    {'-','-','-','-','-','-','-','-','-','-'}, // H21
    {'-','-','-','-','-','-','-','-','-','-'}, // H20
    {'-','-','-','-','-','-','-','-','-','-'}, // H19
    {'-','-','-','-','-','-','-','-','-','-'}, // H18
    {'-','-','-','-','-','-','-','-','-','-'}, // H17
    {'-','-','-','-','-','h','h','h','h','h'}, // H16
    {'-','-','-','-','-','h','h','h','h','h'}, // H15
    {'-','-','-','-','-','h','h','h','h','h'}, // H14
    {'-','-','-','-','-','h','h','h','h','h'}, // H13
    {'h','h','-','-','-','h','h','h','h','h'}, // H12
    {'d','d','d','d','d','d','d','d','d','d'}, // H11
    {'d','d','d','d','d','d','d','d','h','h'}, // H10
    {'h','d','d','d','d','h','h','h','h','h'}, // H9
    {'h','h','h','h','h','h','h','h','h','h'}, // H8
    {'h','h','h','h','h','h','h','h','h','h'}, // H7
    {'h','h','h','h','h','h','h','h','h','h'}, // H6
    {'h','h','h','h','h','h','h','h','h','h'}, // H5
    {'h','h','h','h','h','h','h','h','h','h'}, // H4
    {'h','h','h','h','h','h','h','h','h','h'}, // H3
    {'h','h','h','h','h','h','h','h','h','h'}, // H2
    
    {'-','-','-','-','-','-','-','-','-','-'}, // S21 (A10)
    {'-','-','-','-','-','-','-','-','-','-'}, // S20 (A9)
    {'-','-','-','-','d','-','-','-','-','-'}, // S19 (A8)
    {'d','d','d','d','d','-','-','h','h','h'}, // S18 (A7)
    {'h','d','d','d','d','h','h','h','h','h'}, // S17 (A6)
    {'h','h','d','d','d','h','h','h','h','h'}, // S16 (A5)
    {'h','h','d','d','d','h','h','h','h','h'}, // S15 (A4)
    {'h','h','h','d','d','h','h','h','h','h'}, // S14 (A3)
    {'h','h','h','d','d','h','h','h','h','h'}, // S13 (A2)

    {'s','s','s','s','s','s','s','s','s','s'}, // AA
    {'-','-','-','-','-','-','-','-','-','-'}, // 1010
    {'s','s','s','s','s','-','s','s','-','-'}, // 99
    {'s','s','s','s','s','s','s','s','s','s'}, // 88
    {'s','s','s','s','s','s','h','h','h','h'}, // 77
    {'s','s','s','s','s','h','h','h','h','h'}, // 66
    {'d','d','d','d','d','d','d','d','h','h'}, // 55
    {'h','h','h','s','s','h','h','h','h','h'}, // 44
    {'s','s','s','s','s','s','h','h','h','h'}, // 33
    {'s','s','s','s','s','s','h','h','h','h'}, // 22
};
char currentPlayingStrategySheet[39][10] =
{
    {'-','-','-','-','-','-','-','-','-','-'}, // H21
    {'-','-','-','-','-','-','-','-','-','-'}, // H20
    {'-','-','-','-','-','-','-','-','-','-'}, // H19
    {'-','-','-','-','-','-','-','-','-','-'}, // H18
    {'-','-','-','-','-','-','-','-','-','-'}, // H17
    {'-','-','-','-','-','h','h','h','h','h'}, // H16
    {'-','-','-','-','-','h','h','h','h','h'}, // H15
    {'-','-','-','-','-','h','h','h','h','h'}, // H14
    {'-','-','-','-','-','h','h','h','h','h'}, // H13
    {'h','h','-','-','-','h','h','h','h','h'}, // H12
    {'d','d','d','d','d','d','d','d','d','d'}, // H11
    {'d','d','d','d','d','d','d','d','h','h'}, // H10
    {'h','d','d','d','d','h','h','h','h','h'}, // H9
    {'h','h','h','h','h','h','h','h','h','h'}, // H8
    {'h','h','h','h','h','h','h','h','h','h'}, // H7
    {'h','h','h','h','h','h','h','h','h','h'}, // H6
    {'h','h','h','h','h','h','h','h','h','h'}, // H5
    {'h','h','h','h','h','h','h','h','h','h'}, // H4
    {'h','h','h','h','h','h','h','h','h','h'}, // H3
    {'h','h','h','h','h','h','h','h','h','h'}, // H2
    
    {'-','-','-','-','-','-','-','-','-','-'}, // S21 (A10)
    {'-','-','-','-','-','-','-','-','-','-'}, // S20 (A9)
    {'-','-','-','-','d','-','-','-','-','-'}, // S19 (A8)
    {'d','d','d','d','d','-','-','h','h','h'}, // S18 (A7)
    {'h','d','d','d','d','h','h','h','h','h'}, // S17 (A6)
    {'h','h','d','d','d','h','h','h','h','h'}, // S16 (A5)
    {'h','h','d','d','d','h','h','h','h','h'}, // S15 (A4)
    {'h','h','h','d','d','h','h','h','h','h'}, // S14 (A3)
    {'h','h','h','d','d','h','h','h','h','h'}, // S13 (A2)

    {'s','s','s','s','s','s','s','s','s','s'}, // AA
    {'-','-','-','-','-','-','-','-','-','-'}, // 1010
    {'s','s','s','s','s','-','s','s','-','-'}, // 99
    {'s','s','s','s','s','s','s','s','s','s'}, // 88
    {'s','s','s','s','s','s','h','h','h','h'}, // 77
    {'s','s','s','s','s','h','h','h','h','h'}, // 66
    {'d','d','d','d','d','d','d','d','h','h'}, // 55
    {'h','h','h','s','s','h','h','h','h','h'}, // 44
    {'s','s','s','s','s','s','h','h','h','h'}, // 33
    {'s','s','s','s','s','s','h','h','h','h'}, // 22
};


int random(int mod) {
	return (rand() * 32768 + rand()) % mod;
}

void printStats(){
    printf("Round Number: %i\n", roundNumber);
    printf("Chips: %i\n", playerChips);
    printf("Hand Wins: %i\n", handWins);
    printf("Hand Ties: %i\n", handTies);
    printf("Hand Losses: %i\n", handLosses);
    printf("Blackjack: %i\n", blackjacks);
    printf("Hits: %i\n", hits);
    printf("Doubles: %i\n", doubles);
    printf("Splits: %i\n", splits);
    printf("Stands: %i\n", stands);
    printf("Card Frequency:\n");
    printf("A - %i\n", cardFrequency[1]);
    printf("10 - %i\n", cardFrequency[10]);
    printf("9 - %i\n", cardFrequency[9]);
    printf("8 - %i\n", cardFrequency[8]);
    printf("7 - %i\n", cardFrequency[7]);
    printf("6 - %i\n", cardFrequency[6]);
    printf("5 - %i\n", cardFrequency[5]);
    printf("4 - %i\n", cardFrequency[4]);
    printf("3 - %i\n", cardFrequency[3]);
    printf("2 - %i\n", cardFrequency[2]);
}

void shuffleDeck(){
    if(printShufflingDeck){
        printf("Shuffling deck.\n");
    }
    char* shuffled = malloc(deckSize);
    
    for(int i=0;i<deckSize;i++){
        int r = random(deckSize - i);
        shuffled[i] = deck[r];
        for(int j=r;j<deckSize-i-1;j++){
            deck[j] = deck[j+1];
        }
    }
    
    for(int i=0;i<deckSize;i++){
        deck[i] = shuffled[i];
    }
    cardPosition = 0;
    currentCount = 0;
}

void printDeck(){
    printf("Deck: ");
    for(int i=0;i<deckSize;i++){
        printf("%i ", deck[i]);
    }
    printf("\n\n");
}

void resetDeck(int newSizeInDecks){
    if(newSizeInDecks < 1 || newSizeInDecks > 100000){
        printf("The new size when resetting the deck must be between 1 and 100000 decks.\n\n");
        exit(1);
    }

    deckSize = newSizeInDecks * 52;
    deck = malloc(deckSize);
    for(int i=0;i<deckSize;i++){
        deck[i] = ((i % 52) / 4) + 1;
        if(deck[i] > 10) deck[i] = 10;
    }

    shuffleDeck();

    //printStats();
}

void resetTable(){
    dealerHand = NULL;
    dealerHandSize = 0;
    dealerHandTotal = 0;
    dealerHasAce = 0;

    numPlayerHands = 1;
    for(int i=0;i<maxNumHands;i++){
        playerHands[i] = NULL;
        playerHandSize[i] = 0;
        playerHandTotal[i] = 0;
        playerHasAce[i] = 0;
        playerHandBet[i] = 0;
        playerHandFinished[i] = 0;
    }
    totalBet = 0;

    if(showRunningCount){
        printf("Running count: %i\n", currentCount);
    }
    if(showTrueCount){
        printf("True count: %f\n", (double)currentCount / ((double)(deckSize - cardPosition) / 52.0));
    }
}

int getCard(){
    if(cardPosition >= deckSize){
        printf("Reached the end of the deck when drawing a card.\n\n");
        exit(1);
    }
    int card = deck[cardPosition];
    cardPosition++;

    if(card > 1 && card <= 6){
        currentCount++;
    }else{
        if(card == 1 || card == 10) currentCount--;
    }

    cardFrequency[card]++;

    return card;
}

void playerDraw(int hand){
    char card = getCard();

    playerHandSize[hand]++;
    playerHands[hand] = realloc(playerHands[hand], playerHandSize[hand]);
    int last = playerHandSize[hand] - 1;

    if(card == 1) playerHasAce[hand] = 1;
    playerHands[hand][last] = card;
    playerHandTotal[hand] += card;

    // evaluate outcome
    if(playerHandTotal[hand] > 21){
        if(numPlayerHands > 1){
            printf("Player hand %i bust.\n\n", hand);
        }else{
            printf("Player hand bust: ");
        }
        for(int i=0;i<playerHandSize[hand];i++){
            printf("%i ", playerHands[hand][i]);
        }
        printf("(%i", playerHandTotal[hand]);
        if(playerHasAce[hand]){
            printf(" with ace");
        }
        printf(")\n");

        handLosses++;
        playerChips -= playerHandBet[hand];
        playerHandFinished[hand] = 1;
        currentHandAsk = 0;
        return;
    }

    if(playerHandTotal[hand] == 11 && playerHasAce[hand] && playerHandSize[hand] == 2){
        printf("Blackjack.\n\n");
        handWins++;
        blackjacks++;
        if(blackjackPays3To2){
            playerChips += (playerHandBet[hand] * 3) / 2;
        }else{
            playerChips += (playerHandBet[hand] * 6) / 5;
        }
        playerHandFinished[hand] = 1;
        currentHandAsk = 0;
        return;
    }

    if(playerHandTotal[hand] >= minAutoStandHard && !playerHasAce[hand]){
        currentHandAsk = 0;
        return;
    }

    if(playerHandTotal[hand] + 10 >= minAutoStandSoft && playerHandTotal[hand] <= 11 && playerHasAce[hand]){
        currentHandAsk = 0;
        return;
    }
}

void dealerDraw(){
    char card = getCard();
    dealerHandSize++;
    dealerHand = realloc(dealerHand, dealerHandSize);
    switch(card){
        case 0:
        case 11:
        case 12:
            dealerHand[dealerHandSize - 1] = 10;
            dealerHandTotal += 10;
            break;
        case 1:
            dealerHand[dealerHandSize - 1] = 1;
            dealerHandTotal++;
            dealerHasAce = 1;
            break;
        default:
            dealerHand[dealerHandSize - 1] = card;
            dealerHandTotal += card;
            break;
    }
}

void printPlayerHand(int hand){
    if(numPlayerHands == 1){
        printf("Player's hand: ");
    }else{
        printf("Player's hand %i: ", hand + 1);
    }
    
    for(int i=0;i<playerHandSize[hand];i++){
        printf("%i ", playerHands[hand][i]);
    }
    printf("(%i", playerHandTotal[hand]);
    if(playerHasAce[hand]){
        printf(" with ace");
    }
    printf(")\n");
}

void printDealerHand(){
    for(int i=0;i<dealerHandSize;i++){
        printf("%i ", dealerHand[i]);
    }
    printf("(%i", dealerHandTotal);
    if(dealerHasAce){
        printf(" with ace");
    }
    printf(")\n");
}

void getPlayerInput(int hand){
    printPlayerHand(hand);

    char split = 0;
    char doub = playerHandBet[hand] + totalBet <= playerChips;
    if(allowDebt) doub = 1;
    if(playerHandSize[hand] == 2 && numPlayerHands < maxNumPlayerHands && doub){
        if(playerHands[hand][0] == playerHands[hand][1]) split = 1;
    }

    char playerAction = ' ';
    if(autoPlayEnabled){
        int row = 0, col = 0;

        // calculate spot on strategy sheet
        char autoSplit = 0;
        if(!playerHasAce[hand] || playerHandTotal[hand] > 11){
            row = 21 - playerHandTotal[hand]; // hard total
        }else{
            row = 20 + 11 - playerHandTotal[hand]; // soft total
        }
        if(playerHandSize[hand] == 2){
            if(playerHands[hand][0] == playerHands[hand][1]){ // split total (can KQ split??)
                autoSplit = 1;
                if(playerHands[hand][0] == 1){
                    row = 29;
                }else{
                    row = 40 - playerHands[hand][0];
                }
            }
        }
        if(dealerHandTotal == 1){
            col = 9;
        }else{
            col = dealerHandTotal - 2;
        }
        
        if(printAutoPlayConditions){
            if(autoSplit){
                printf("Split %i - %i\n", playerHandTotal[hand], dealerHandTotal);
            }else{
                if(!playerHasAce[hand] || playerHandTotal[hand] > 11){
                    printf("Hard %i - %i\n", playerHandTotal[hand], dealerHandTotal);
                }else{
                    printf("Soft %i - %i\n", playerHandTotal[hand] + 10, dealerHandTotal);
                }
            }
        }
        
        playerAction = currentPlayingStrategySheet[row][col];
    }else{
        char input[50];
        char invalid = 1;
        while(invalid){
            if(split){
                if(doub){
                    printf("Hit (h), double (d), split (s), or stand (else): ");
                }else{
                    printf("Hit (h), split (s), or stand (else): ");
                }
            }else{
                if(doub){
                    printf("Hit (h), double (d), or stand (else): ");
                }else{
                    printf("Hit (h) or stand (else): ");
                }
            }
            
            int r = scanf_s("%s", &input);
            printf("\n");

            invalid = 0;
            if(r <= 0){
                invalid = 1;
                printf("Invalid input. Enter only one character or none.\n");
            }
        }

        currentHandAsk = 1;
        if(input[0] == 'h' || input[0] == 'H'){
            playerAction = strategyCoding[0];
        }else{
            if((input[0] == 'd' || input[0] == 'D') && doub){
                playerAction = strategyCoding[1];
            }else{
                if((input[0] == 's' || input[0] == 'S') && split){
                    playerAction = strategyCoding[2];
                }else{
                    playerAction = strategyCoding[3];
                }
            }
        }
    }

    if(playerAction == strategyCoding[0]){
        hits++;
        if(autoPlayEnabled) printf("Hit\n");
        playerDraw(hand);
    }
    if(playerAction == strategyCoding[1]){
        doubles++;
        if(autoPlayEnabled) printf("Double\n");
        playerHandBet[hand] *= 2;
        playerDraw(hand);
        totalBet += playerHandBet[hand];
        currentHandAsk = 0;
    }
    if(playerAction == strategyCoding[2]){
        splits++;
        if(autoPlayEnabled) printf("Split\n");
        // move all hands down to make space for new hand
        for(int i = numPlayerHands; i > hand; i--){
            playerHands[i] = playerHands[i-1];
            playerHandSize[i] = playerHandSize[i-1];
            playerHandTotal[i] = playerHandTotal[i-1];
            playerHasAce[i] = playerHasAce[i-1];
            playerHandBet[i] = playerHandBet[i-1];
            playerHandFinished[i] = playerHandFinished[i-1];
        }
        char* h1 = calloc(1, 1);
        char* h2 = calloc(1, 1);
        h1[0] = playerHands[hand][0];
        h2[0] = playerHands[hand][0];
        playerHands[hand] = h1;
        playerHands[hand+1] = h2;
        playerHandSize[hand] = 1;
        playerHandSize[hand+1] = 1;
        playerHandTotal[hand] /= 2;
        playerHandTotal[hand+1] = playerHandTotal[hand];
        playerHandFinished[hand] = 0;
        playerHandFinished[hand+1] = 0;
        totalBet += playerHandBet[hand];
        numPlayerHands++;
    }
    if(playerAction == strategyCoding[3]){
        stands++;
        if(autoPlayEnabled) printf("Stand\n");
        currentHandAsk = 0;
    }
}

void playRound(){

    roundNumber++;
    if(printRoundNumbers){
        printf("-------------------- Round %i --------------------\n", roundNumber);
    }
    if(printNumberCardsLeft){
        printf("Cards left: %i\n", deckSize - cardPosition);
    }

    if(autoBetEnabled){
        if(autoBetSize < 0 || autoBetSize > 1000000){
            printf("Automatic bet size must be in the range [0, 1000000].\n\n");
            exit(1);
        }
        printf("You have %i chips. Automatically betting %i chips.\n", playerChips, autoBetSize);
        playerHandBet[0] = autoBetSize;
    }else{
        char invalid = 1;
        while(invalid){
            invalid = 0;
            printf("You have %i chips. Enter your bet: ", playerChips);
            
            int r = scanf("%i", &playerHandBet[0]);

            if(r <= 0){
                invalid = 1;
                printf("Invalid input. Enter only numbers.\n");
            }else{
                if(playerHandBet[0] < 0){
                    invalid = 1;
                    printf("Bet must be at least 0 and is %i.\n", playerHandBet[0]);
                }else{
                    if(playerHandBet[0] > playerChips && !allowDebt){
                        invalid = 1;
                        printf("Bet must be at most %i and is %i.\n", playerChips, playerHandBet[0]);
                    }
                }
            }
        }
    }
    totalBet = playerHandBet[0];

    dealerDraw();
    printf("Dealer's hand: ");
    printDealerHand();

    numPlayerHands = 1;

    // draw until stand or forced to stop for all player hands
    for(int hand = 0; hand < numPlayerHands; hand++){

        currentHandAsk = 1;
        while(currentHandAsk){
            while(playerHandSize[hand] < 2){
                // draw until 2 cards - for first draw and splitting
                playerDraw(hand);
            }
            if(!currentHandAsk) break; // for blackjack, player hand bust, and auto standing
            getPlayerInput(hand);
        }
    }

    // dealer plays
    while(1){
        dealerDraw();
        if(dealerHandTotal > 21){
            printf("Dealer hand bust: ");
            printDealerHand();
            break;
        }
        if(dealerHandTotal >= minDealerStandHard && !dealerHasAce){
            printf("Dealer's hand: ");
            printDealerHand();
            break;
        }
        if(dealerHandTotal + 10 >= minDealerStandSoft && dealerHandTotal <= 11 && dealerHasAce){
            printf("Dealer's hand: ");
            printDealerHand();
            break;
        }
    }

    if(dealerHasAce && dealerHandTotal <= 11) dealerHandTotal += 10;

    // evaluate final outcome for unfinished hands
    for(int hand = 0; hand < numPlayerHands; hand++){
        if(!playerHandFinished[hand]){
            if(playerHasAce[hand] && playerHandTotal[hand] <= 11) playerHandTotal[hand] += 10;

            if(playerHandTotal[hand] > dealerHandTotal || dealerHandTotal > 21){
                if(numPlayerHands > 1){
                    printf("Player hand %i win (%i-%i).\n", hand + 1, playerHandTotal[hand], dealerHandTotal);
                }else{
                    printf("Player hand win (%i-%i).\n", playerHandTotal[hand], dealerHandTotal);
                }
                handWins++;
                playerChips += playerHandBet[hand];
            }else{
                if(playerHandTotal[hand] < dealerHandTotal){
                    if(numPlayerHands > 1){
                        printf("Player hand %i loss (%i-%i).\n", hand + 1, playerHandTotal[hand], dealerHandTotal);
                    }else{
                        printf("Player hand loss (%i-%i).\n", playerHandTotal[hand], dealerHandTotal);
                    }
                    handLosses++;
                    playerChips -= playerHandBet[hand];
                }else{
                    if(numPlayerHands > 1){
                        printf("Player hand %i push (%i-%i).\n", hand + 1, playerHandTotal[hand], dealerHandTotal);
                    }else{
                        printf("Player hand push (%i-%i).\n", playerHandTotal[hand], dealerHandTotal);
                    }
                    handTies++;
                    playerChips += handTieBetRewardRatio * (double)playerHandBet[hand];
                }
            }
        }
    }
    printf("\n");
}

void setup(){
    if(!sameRNGEachGame){
        srand(time(0));
    }

    dealerHand = NULL;
    dealerHandSize = 0;
    dealerHandTotal = 0;
    dealerHasAce = 0;

    playerHands = calloc(maxNumHands, sizeof(char*));
    playerHandSize = calloc(maxNumHands, 1);
    playerHandTotal = calloc(maxNumHands, 1);
    playerHasAce = calloc(maxNumHands, 1);
    playerHandBet = calloc(maxNumHands, 4);
    playerHandFinished = calloc(maxNumHands, 1);
    totalBet = 0;

    for(int i=0;i<13;i++) cardFrequency[i] = 0;
}

void gameLoop(){
    setup();

    while(1){
        resetDeck(shoeSizeInDecks);
        //printDeck();

        while(cardPosition < shoePenetration){
            resetTable();
            playRound();
        }
    }
}

int main(void) {

    gameLoop();

    return 0;
}
