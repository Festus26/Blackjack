#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

enum IsPlaying {false, true};

typedef struct{
    int isGameOn;
    char turn;
    int gameType;
}game;

typedef struct {
    char name[50];
    int *cards;
    int score;
    int numCards;
    enum IsPlaying isPlaying;
}player;

void drawCard(player *, int *, int *);
void calculateScore(player *);
void printCards(player *);
void printGame(player *, player *);
void checkGame(player *, player *, int *);
void loseGame(player *, int*);
void winGame(player *, int*);
void computerDrawCard(player *, int *, int *);
int isComputerDrawing(player*, player*);

int main () 
{
    srand(time(NULL));
    int cards[53] = {
                    1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10, 
                    1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10,
                    1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10,
                    1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10
                    };
    int initializedCards[53] = {0};

    game game;
    player player1;
    player player2;

    printf("Choose Game Type: \n1. PvE\n2. PvP\n");
    scanf("%d", &game.gameType);

    printf("Enter player 1 name: ");
    scanf("%s", player1.name);
    if(game.gameType == 1) {
        strcpy(player2.name, "Computer");
    }else {
        printf("Enter player 2 name: ");
        scanf("%s", player2.name);
    }

    player1.score = 0;
    player2.score = 0;
    player1.cards = malloc(4 * sizeof(int));
    player2.cards = malloc(4 * sizeof(int));
    player1.numCards = 0;
    player2.numCards = 0;
    player1.isPlaying = true;
    player2.isPlaying = true;

    drawCard(&player1, cards, initializedCards);
    drawCard(&player2, cards, initializedCards);
    drawCard(&player1, cards, initializedCards);
    drawCard(&player2, cards, initializedCards);
    

    char choice;
    game.turn = 0;
    game.isGameOn = 1;
    
    printGame(&player1, &player2);
    checkGame(&player1, &player2, &game.isGameOn);

    while (game.isGameOn) {
        if(game.turn == 0) {
            if(player1.isPlaying == true) {
                printf("%s's turn\n", player1.name);
                printf("Hit or Stand (1/2):\n1. Hit\n2. Stand\n");
                scanf(" %c", &choice);
                if (choice == '1') {
                    drawCard(&player1, cards, initializedCards);
                } else {
                    player1.isPlaying = false;
                }     
            }
            game.turn = 1;
        } 
        else {
            if(player2.isPlaying == true) {
                printf("%s's turn\n", player2.name);
                if(game.gameType == 1) {
                    if(isComputerDrawing(&player1, &player2)) {
                        drawCard(&player2, cards, initializedCards);
                    } else {
                        player2.isPlaying = false;
                    }
                } 
                else {
                    printf("Hit or Stand (1/2):\n1. Hit\n2. Stand\n");
                    scanf(" %c", &choice);
                    if (choice == '1') {
                        drawCard(&player2, cards, initializedCards);
                    } else {
                        player2.isPlaying = false;
                    }
                }
            }
            game.turn = 0;
        }
        printGame(&player1, &player2);
        checkGame(&player1, &player2, &game.isGameOn);
    }



    free(player1.cards);
    free(player2.cards);
    printf("Game Over!\n");

    return 0;
}
void drawCard(player *player, int *cards, int *initializedCards) {
    int card;
    do {
        card = rand() % 52;
    } while (initializedCards[card] == 1);
    initializedCards[card] = 1;
    
    player->score += cards[card];
    
    int *temp = realloc(player->cards, sizeof(int) * (player->numCards + 1));
    if (temp != NULL) {
        player->cards = temp;
        player->cards[player->numCards] = cards[card];
        player->numCards++;
        printf("%s drawn: %d\n", player->name,cards[card]);
        calculateScore(player);
        int i;
        if(player->score + 10 <= 21) {
            for(i = 0; i < player->numCards; i++) {
                if(player->cards[i] == 1) {
                    player->score += 10;
                    break;
                }
            }
        }
    } else {
        printf("Error allocating memory!\n");
        exit(0);
    }
    if(player->score == 21) {
        player->isPlaying = false;
    }
}
int rollDice(int faces, int num) {
    int total = 0;
    int i;
    for(i = 0; i < num; i++) {
        total += ((rand() % faces) + 1);
    }
    return total;
}
int isComputerDrawing(player *player1, player *computer) {
    if(player1->score > computer->score) {
        return 1;
    }
    switch (computer->score) {
    case 0 ... 10:
        return 1;
    case 11 ... 15:
        return rollDice(6, 2) >= 7 ? 1 : 0;
    case 16 ... 17:
        return rollDice(6, 2) >= 10 ? 1 : 0;
    case 18 ... 19:
        return rollDice(6, 3) >= 17 ? 1 : 0;
    case 20:
        return rollDice(6, 3) == 18 ? 1 : 0;
    case 21:
        return 0;
    default:
        return 0;
    }
}
void calculateScore(player *player) {
    int i;
    player->score = 0;
    for (i = 0; i < player->numCards; i++) {
        player->score += player->cards[i];
    }
}
void checkGame(player *player1, player *player2, int *isGameOn) {
    if(player1->score > 21) {
        winGame(player2, isGameOn);
    } else if(player2->score > 21) {
        winGame(player1, isGameOn);
    } else {
        if(player1->isPlaying == false && player2->isPlaying == false){
            if(player1->score > player2->score) {
                winGame(player1, isGameOn);
            } else if(player1->score < player2->score) {
                winGame(player2, isGameOn);
            } else {
                printf("It's a draw!\n");
                *isGameOn = 0;
            }
        }
    }
}
void printCards(player *player) {
    printf("%s's cards: ", player->name);
    int i;
    for (i = 0; i < player->numCards; i++) {
        printf("%d ", player->cards[i]);
    }
    printf("\n");
    printf("%s's score: %d\n", player->name, player->score);
}
void printGame(player *player1, player *player2) {
    printCards(player1);
    printCards(player2);
}
void loseGame(player *player, int *isGameOn) {
    printf("%s lost the game!\n", player->name);
    *isGameOn = 0;
}
void winGame(player *player, int *isGameOn) {
    if(player->score == 21)
        printf("BlackJack!\n");
    printf("%s won the game!\n", player->name);
    *isGameOn = 0;
}
