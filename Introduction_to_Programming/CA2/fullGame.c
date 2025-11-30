#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "funcs.h"
int main(void)
{
    int i = 0, j = 0, c = 0;
    char MagicSign;
    int cards[44];
    int card[4][11];
    int flag = 0;
    int winner = 1; /*winner is the player that starts the game each round, which at first is P1*/
    int player = 0; /*the player choosing their card*/
    int team1points = 0, team2points = 0;
    shuffle_card(cards);
    /*the following two arrays are for making the required changes in the game board; 4 is the number of players*/
    char letter[5] = "0000";
    int number[4] = {0};
    /*this action is so that we the next step would be possible*/
    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < 11; j++)
        {
            card[i][j] = cards[c];
            c++;
        }
    }

    /*the first dimension represents the number of players and the second dimension represents the numbers/letters associated with each card*/
    int NumPlayer[4][11];   /*the number of each player's cards*/
    char LettPlayer[4][11]; /*the letter of each player's card: */
    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < 11; j++)
        {
            NumPlayer[i][j] = (card[i][j] % 11) + 1; /*according to the instructions given*/
        }
    }
    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < 11; j++)
        {
            int quotient;
            quotient = card[i][j] / 11; /*according to the instructions given*/
            /*switch case for different states of the quotient*/
            switch (quotient)
            {
            case 0:
                LettPlayer[i][j] = 'A';
                break;
            case 1:
                LettPlayer[i][j] = 'B';
                break;
            case 2:
                LettPlayer[i][j] = 'C';
                break;
            case 3:
                LettPlayer[i][j] = 'D';
            }
        }
    }
    /*first round initializations*/
    choose_magic_sign(LettPlayer, NumPlayer, &MagicSign);

    winner = 1;
    int rounds = 0; /*the number of rounds is 11 tops*/
    for (rounds = 0; rounds < 11; rounds++)
    {
        /*needed initializations for each round*/
        for (i = 0; i < 4; i++)
        {
            letter[i] = '0';
            number[i] = 0;
        }
        printf("\n\n");
        table_and_board(LettPlayer, NumPlayer, letter, number, &team1points, &team2points);
        fflush(stdin);
        switch (winner)
        {
        case 1:
            player1(LettPlayer, NumPlayer, letter, number, winner);
            table_and_board(LettPlayer, NumPlayer, letter, number, &team1points, &team2points);
            for (i = 0; i < 3; i++)
            {
                fflush(stdin);
                printf("\npress the 'Enter' key to see the next player's move!\n");
                if (getchar() == '\n')
                {
                    player = i + 1;
                    OtherPlayers(letter, number, &MagicSign, LettPlayer, NumPlayer, &winner, player);
                    table_and_board(LettPlayer, NumPlayer, letter, number, &team1points, &team2points);
                }
                else
                {
                    printf("Not that key! The 'Enter' key\n");
                    i--;
                    continue;
                }
            }
            decide(letter, number, &MagicSign, &winner, &team1points, &team2points);
            printf("\npress the 'Enter' key to start the next round!\n");
            if (getchar() != '\n')
            {
                fflush(stdin);
                table_and_board(LettPlayer, NumPlayer, letter, number, &team1points, &team2points);
            }
            break;
        case 2:
            for (i = 0; i < 3; i++)
            {
                printf("\npress the 'Enter' key to see the next player's move!\n");
                if (getchar() == '\n')
                {
                    fflush(stdin);
                    player = i + 1;
                    OtherPlayers(letter, number, &MagicSign, LettPlayer, NumPlayer, &winner, player);
                    table_and_board(LettPlayer, NumPlayer, letter, number, &team1points, &team2points);
                }
                else
                {
                    fflush(stdin);
                    printf("Not that key! The 'Enter' key\n");
                    i--;
                    continue;
                }
            }
            player1(LettPlayer, NumPlayer, letter, number, winner);
            table_and_board(LettPlayer, NumPlayer, letter, number, &team1points, &team2points);
            decide(letter, number, &MagicSign, &winner, &team1points, &team2points);
            printf("\npress the 'Enter' key to start the next round and see the updated points!\n");
            if (getchar() != '\n')
            {
                fflush(stdin);
                table_and_board(LettPlayer, NumPlayer, letter, number, &team1points, &team2points);
            }
            break;
        case 3:
            player = 2; /*P3 has to start the round*/
            printf("\npress the 'Enter' key to see your teammate's move!\n");
            if (getchar() == '\n')
            {
                fflush(stdin);
                OtherPlayers(letter, number, &MagicSign, LettPlayer, NumPlayer, &winner, player);
                table_and_board(LettPlayer, NumPlayer, letter, number, &team1points, &team2points);
            }
            player = 3; /*now P4*/
            printf("\npress the 'Enter' key to see the next player's move!\n");
            if (getchar() == '\n')
            {
                fflush(stdin);
                OtherPlayers(letter, number, &MagicSign, LettPlayer, NumPlayer, &winner, player);
                table_and_board(LettPlayer, NumPlayer, letter, number, &team1points, &team2points);
            }
            player1(LettPlayer, NumPlayer, letter, number, winner); /*user's turn*/
            fflush(stdin);
            table_and_board(LettPlayer, NumPlayer, letter, number, &team1points, &team2points);
            player = 1; /*P2 's turn*/
            printf("\npress the 'Enter' key to see the next player's move!\n");
            if (getchar() == '\n')
            {
                fflush(stdin);
                OtherPlayers(letter, number, &MagicSign, LettPlayer, NumPlayer, &winner, player);
                table_and_board(LettPlayer, NumPlayer, letter, number, &team1points, &team2points);
            }
            decide(letter, number, &MagicSign, &winner, &team1points, &team2points);
            printf("\npress the 'Enter' key to start the next round!\n");
            if (getchar() != '\n')
            {
                fflush(stdin);
                table_and_board(LettPlayer, NumPlayer, letter, number, &team1points, &team2points);
            }
            break;
        case 4:
            player = 3; /*P4 to start*/
            printf("\npress the 'Enter' key to see P4 's move!\n");
            if (getchar() == '\n')
            {
                fflush(stdin);
                OtherPlayers(letter, number, &MagicSign, LettPlayer, NumPlayer, &winner, player);
                table_and_board(LettPlayer, NumPlayer, letter, number, &team1points, &team2points);
            }
            player1(LettPlayer, NumPlayer, letter, number, winner); /*user's turn*/
            fflush(stdin);
            table_and_board(LettPlayer, NumPlayer, letter, number, &team1points, &team2points);
            player = 1; /*P2's turn*/
            printf("\npress the 'Enter' key to see the next player's move!\n");
            if (getchar() == '\n')
            {
                fflush(stdin);
                OtherPlayers(letter, number, &MagicSign, LettPlayer, NumPlayer, &winner, player);
                table_and_board(LettPlayer, NumPlayer, letter, number, &team1points, &team2points);
            }
            player = 2; /*P3's turn*/
            printf("\npress the 'Enter' key to see the next player's move!\n");
            if (getchar() == '\n')
            {
                fflush(stdin);
                OtherPlayers(letter, number, &MagicSign, LettPlayer, NumPlayer, &winner, player);
                table_and_board(LettPlayer, NumPlayer, letter, number, &team1points, &team2points);
            }
            decide(letter, number, &MagicSign, &winner, &team1points, &team2points);
            printf("\npress the 'Enter' key to start the next round!\n");
            if (getchar() != '\n')
            {
                fflush(stdin);
                table_and_board(LettPlayer, NumPlayer, letter, number, &team1points, &team2points);
            }
            break;
        }
        if (team1points >= 6)
        {
            printf("\nThe game is OVER!\nTeam1 reached 6 points!\nCONGRATS!! You and your teammate are the CHAMPIONS!!\n\npress any KEY to end the program");
            int k = 0;
            scanf("%d", &k);
            break;
        }
        if (team2points >= 6)
        {
            printf("\nThe game is OVER!\nTeam2 reached 6 points!\nUnfortunately you and your teammate lost...\n\npress any KEY to end the program");
            int k = 0;
            scanf("%d", &k);
            break;
        }
    }
}
