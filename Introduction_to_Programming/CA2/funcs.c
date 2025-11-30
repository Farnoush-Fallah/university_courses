#include <stdio.h>
#include <stdlib.h>
#include <time.h>
void table_and_board(char LettPlayer[4][11], int NumPlayer[4][11], char letter[4], int number[4], int *team1points, int *team2points);
void shuffle_card(int *card);
void choose_magic_sign(char LettPlayer[4][11], int NumPlayer[4][11], char *MagicSign);
void player1(char LettPlayer[4][11], int NumPlayer[4][11], char letter[4], int number[4], int winner);
void OtherPlayers(char letter[4], int number[4], char *MagicSign, char LettPlayer[4][11], int NumPlayer[4][11], int *winner, int Player);
void decide(char letter[4], int number[4], char *MagicSign, int *winner, int *team1points, int *team2points);

void shuffle_card(int *card)
{
    int i, r, temp;
    for (temp = 0, i = 0; temp < 44; i++, temp++)
        card[temp] = i;
    srand(time(NULL));
    for (i = 43; i > 0; i--)
    {
        r = rand() % i;
        temp = card[i];
        card[i] = card[r];
        card[r] = temp;
    }
}

void choose_magic_sign(char LettPlayer[4][11], int NumPlayer[4][11], char *MagicSign)
{
    int p = 0;
    for (p = 0; p < 5; p++)
    {
        printf("%c%d  ", LettPlayer[0][p] , NumPlayer[0][p]);
    }
    printf("\nHere are your first five cards!\nYou get to pick the magic sign...pick one out of A, B, C and D:\n");
    scanf("%c", MagicSign);
    if (*MagicSign != 'A' && *MagicSign != 'B' && *MagicSign != 'C' && *MagicSign != 'D')
    {
        fflush(stdin);
        printf ("\nInvalid entry!\n");
        choose_magic_sign(LettPlayer , NumPlayer , MagicSign);
        return;
    }
    else
    {
        printf("Perfect, so %c is the magic sign throughout the whole game!\n", *MagicSign);
    }
}

void table_and_board(char LettPlayer[4][11], int NumPlayer[4][11], char letter[4], int number[4], int *team1points, int *team2points)
{ /*designing the game board*/
    system("cls");
    int i = 0, j = 0, z = 0, h = 0, u = 0;
    printf("This is the game board and will be updated during the rounds!\n");
    for (i = 0; i < 27; i++) /*number of lines is 27*/
    {
        if (i == 12 || i == 24 || i == 3)
        {
            if (i == 3)
            {
                printf("  |");
                if (letter[2] != '0' && number[2] != 0)
                {
                    for (u = 0; u < 23; u++)
                    {
                        printf(" ");
                    }
                    printf("%c%2d", letter[2], number[2]);
                    for (u = 0; u < 22; u++)
                    {
                        printf(" ");
                    }
                    printf("|\n");
                }
                else
                {
                    for (u = 0; u < 48; u++)
                    {
                        printf(" ");
                    }
                    printf("|\n");
                }
            }
            if (i == 12) /*P2 and P4 are in the 12th line; also the cards they play each round*/
            {
                printf("P2|");
                if (letter[1] != '0' && number[1] != 0)
                {
                    printf("%c%2d", letter[1], number[1]);
                }
                else
                {
                    printf("   ");
                }
                for (u = 0; u < 42; u++)
                {
                    printf(" ");
                }
                if (letter[3] != '0' && number[3] != 0)
                {
                    printf("%c%2d", letter[3], number[3]);
                }
                else
                {
                    printf("   ");
                }

                printf("|P4");
                printf("\n");
            }
            if (i == 24)
            {
                printf("  |");
                if (letter[0] != '0' && number[0] != 0)
                {
                    for (u = 0; u < 23; u++)
                    {
                        printf(" ");
                    }
                    printf("%c%.2d", letter[0], number[0]);
                    for (u = 0; u < 22; u++)
                    {
                        printf(" ");
                    }
                    printf("|\n");
                }
                else
                {
                    for (u = 0; u < 48; u++)
                    {
                        printf(" ");
                    }

                    printf("|\n");
                }
            }
        }
        else
        {
            /*in the first and last line we need to print P1 and P3*/
            if (i == 0)
            {
                printf("                        P3                 ");
                printf("\n");
            }
            if (i == 26)
            {
                printf("                        P1                 ");
                printf("\n");
            }
            if (i == 1 || i == 25)
            {
                printf("  ");
                for (j = 0; j < 50; j++)
                {
                    printf("-");
                }
                if (i == 1)
                {
                    printf("    Team 1: %d", *team1points);
                }
                if (i == 25)
                {
                    printf("    Team 2: %d", *team2points);
                }
                printf("\n");
            }
            if (i != 0 && i != 1 && i != 25 && i != 26 && i != 12)
            {
                printf("  ");
                for (h = 0; h < 50; h++)
                {
                    if (h == 0 || h == 49)
                    {
                        printf("|");
                    }
                    else
                    {
                        printf(" ");
                    }
                }
                printf("\n");
            }
        }
    }
    printf("\n\n"); /*we print the table below the table after this*/

    /*here starts the design of the table below the board of the game...*/
    printf("These are all your cards and this table will be updated after each of your moves!\n");
    int k = 0, t = 0, r = 0, l = 0, m = 0, n = 0;

    for (k = 0; k < 6; k++) /*k represents the number of lines...according to the given instructions, we needed 6 lines to design the table*/
    {
        /*if the number of the line is even, we need a row of '-'s*/
        if (k % 2 == 0)
        {

            printf("        ");
            for (t = 0; t < 44; t++) /*44 was my choice... representing the number of '-'s*/
            {
                printf("-");
            }
            printf("\n");
        }
        /*if the number of the line is odd, we have 3 cases: k=1 , k=3, k=5*/
        if (k % 2 == 1)
        {
            if (k != 5)
            {
                if (k == 1)
                {
                    printf("symbol ");
                    for (r = 0; r < 33; r++)
                    {
                        if (r % 3 == 0) /*every three spots, we need one | */
                        {
                            printf("| ");
                        }
                        if (r % 3 == 2)
                        {
                            printf("%c ", LettPlayer[0][m]);
                            m++;
                        }
                    }
                    printf("|\n");
                }
            }
            if (k == 3)
            {
                printf("number ");

                for (r = 0; r < 33; r++)
                {
                    /*different cases because if the associated number has 2 digits, 2 spots will be dedicated to it*/
                    if (NumPlayer[0][n] <= 9)
                    {
                        if (r % 3 == 0) /*every three spots, we need one | */
                        {
                            printf("| ");
                        }
                        if (r % 3 == 2)
                        {
                            printf("%d ", NumPlayer[0][n]);
                            n++;
                            continue;
                        }
                    }
                    if (NumPlayer[0][n] >= 10) /*as could be seen, for the | printf, we don't have a space after | */
                    {
                        if (r % 3 == 0)
                        {
                            printf("|");
                        }
                        if (r % 3 == 2)
                        {
                            printf("%d ", NumPlayer[0][n]);
                            n++;
                        }
                    }
                }
                printf("|\n");
            }
            if (k == 5)
            {
                printf("         ");
                /*we need to print numbers 0 to 10 in a row... pretty simple*/
                for (r = 0; r < 33; r += 3)
                {
                    printf("%d   ", l);
                    l++;
                }
            }
        }
    }
}

void player1(char LettPlayer[4][11], int NumPlayer[4][11], char letter[4], int number[4], int winner)
{
    printf("\n\n");
    printf("choose the number of the card you want to play from the ones available:\n");
    int CardChoice;    /*the user's chosen card every round*/
    int gotNumber = 0; /*is zero at initialization. later stores scanf's return value*/
    gotNumber = scanf("%d", &CardChoice);
    if (gotNumber == 0)
    {
        fflush(stdin);
        printf("Invalid entry!\n");
        player1(LettPlayer, NumPlayer, letter, number, winner);
        return;
    }
    int flag[11]; /*to keep record of the cards that have been used; the initial amounts are 0*/
    if (flag[CardChoice] == 1 || CardChoice > 10 || CardChoice < 0)
    {
        fflush(stdin);
        printf("This move is not allowed!\n");
        player1(LettPlayer, NumPlayer, letter, number, winner);
        return;
    }
    letter[0] = LettPlayer[0][CardChoice];
    number[0] = NumPlayer[0][CardChoice];
    if (winner != 1)
    {
        int flag = 0;
        int k = 0;
        if (letter[0] != letter[winner - 1])
        {
            for (k = 0; k < 11; k++)
            {
                if (LettPlayer[0][k] == letter[winner - 1])
                    flag = 1;
            }
            if (flag == 1)
            {
                printf("this move is against the rules!\n");
                flag = 0;
                player1(LettPlayer, NumPlayer, letter, number, winner);
                return;
            }
        }
    }

    switch (CardChoice) /*making the required changes in the game board as in putting '-' in place of letters and '0' in place of numbers*/
    {
    case 0:
        LettPlayer[0][0] = '-';
        NumPlayer[0][0] = 0;
        flag[0] = 1;
        break;
    case 1:
        LettPlayer[0][1] = '-';
        NumPlayer[0][1] = 0;
        flag[1] = 1;
        break;
    case 2:
        LettPlayer[0][2] = '-';
        NumPlayer[0][2] = 0;
        flag[2] = 1;
        break;
    case 3:
        LettPlayer[0][3] = '-';
        NumPlayer[0][3] = 0;
        flag[3] = 1;
        break;
    case 4:
        LettPlayer[0][4] = '-';
        NumPlayer[0][4] = 0;
        flag[4] = 1;
        break;
    case 5:
        LettPlayer[0][51] = '-';
        NumPlayer[0][5] = 0;
        flag[5] = 1;
        break;
    case 6:
        LettPlayer[0][6] = '-';
        NumPlayer[0][6] = 0;
        flag[6] = 1;
        break;
    case 7:
        LettPlayer[0][7] = '-';
        NumPlayer[0][7] = 0;
        flag[7] = 1;
        break;
    case 8:
        LettPlayer[0][8] = '-';
        NumPlayer[0][8] = 0;
        flag[8] = 1;
        break;
    case 9:
        LettPlayer[0][9] = '-';
        NumPlayer[0][9] = 0;
        flag[9] = 1;
        break;
    case 10:
        LettPlayer[0][10] = '-';
        NumPlayer[0][10] = 0;
        flag[10] = 1;
        break;
    }
}

/*moves done by other players*/
void OtherPlayers(char letter[4], int number[4], char *MagicSign, char LettPlayer[4][11], int NumPlayer[4][11], int *winner, int player)
{
    int i = 0, j = 0;
    if (*winner == player + 1)
    {
        int index = -1;
        int largest = -1;
        int flag = 0;
        for (i = 0; i < 11; i++)
        {
            if (LettPlayer[player][i] != *MagicSign && LettPlayer[player][i] != '-')
            {
                /*find the biggest number*/
                if (LettPlayer[player][i] != *MagicSign && NumPlayer[player][i] > largest)
                {
                    largest = NumPlayer[player][i];
                    index = i;
                }

                flag = 1;
            }
        }
        if (flag == 1)
        {

            number[player] = NumPlayer[player][index];
            letter[player] = LettPlayer[player][index];
            LettPlayer[player][index] = '-';
            NumPlayer[player][index] = 0;
        }
        if (flag == 0)
        {
            largest = -1;
            /*find the biggest number*/
            for (i = 0; i < 11; i++)
            {
                if (LettPlayer[player][i] == *MagicSign && LettPlayer[player][i] != '-')
                {
                    /*find the biggest number*/
                    if (LettPlayer[player][i] == *MagicSign && NumPlayer[player][i] > largest)
                    {
                        largest = NumPlayer[player][i];
                        index = i;
                    }

                    flag = 1;
                }
            }
            if (flag == 1)
            {
                number[player] = NumPlayer[player][index];
                letter[player] = LettPlayer[player][index];
                LettPlayer[player][index] = '-';
                NumPlayer[player][index] = 0;
            }
        }
    }
    else
    {
        int flag = 0;
        for (i = 0; i < 11; i++)
        {
            if (LettPlayer[player][i] == letter[*winner - 1] && LettPlayer[player][i] != '-')
            {
                flag = 1;
                number[player] = NumPlayer[player][i];
                letter[player] = letter[*winner - 1];
                LettPlayer[player][i] = '-';
                NumPlayer[player][i] = 0;
                break;
            }
        }
        if (flag == 0)
        {
            int largest = -1;
            int index = -1;
            flag = 0;
            for (i = 0; i < 11; i++)
            {
                if (LettPlayer[player][i] == *MagicSign && LettPlayer[player][i] != '-')
                {
                    flag = 1;
                    /*find the biggest number*/
                    if (NumPlayer[player][i] > largest)
                    {
                        largest = NumPlayer[player][i];
                        index = i;
                    }
                }
            }
            if (flag == 1)
            {
                number[player] = NumPlayer[player][index];
                letter[player] = LettPlayer[player][index];
                LettPlayer[player][index] = '-';
                NumPlayer[player][index] = 0;
            }

            if (flag == 0)
            {
                int smallest = 100;
                int index = -1;
                /*the smallest number possible*/
                for (i = 0; i < 11; i++)
                {
                    if (NumPlayer[player][i] < smallest && NumPlayer[player][i] != 0)
                    {
                        smallest = NumPlayer[player][i];
                        index = i;
                    }
                }
                number[player] = NumPlayer[player][index];
                letter[player] = LettPlayer[player][index];
                LettPlayer[player][index] = '-';
                NumPlayer[player][index] = 0;
            }
        }
    }
}

/*deciding the winner of the round*/
void decide(char letter[4], int number[4], char *MagicSign, int *winner, int *team1points, int *team2points)
{
    if (letter[0] == letter[1] && letter[1] == letter[2] && letter[2] == letter[3])
    {
        /*find the biggest number*/
        int largest = -1;
        int index;
        int i = 0;
        for (i = 0; i < 4; i++)
        {
            if (number[i] > largest)
            {
                largest = number[i];
                index = i;
            }
        }
        *winner = index + 1; /*for example if number[0] is the largest, player 1 is the winner*/
        /*deciding the team points*/
        int NextStarter;
        if (index % 2 == 0)
        {
            (*team1points)++;
            NextStarter = 1;
        }
        else
        {
            (*team2points)++;
            NextStarter = 2;
        }
        printf("\n\nWell... player %d had the most valuable card, so team %d won this round!\nPlayer %d will start the next round.\n\n", *winner, NextStarter, *winner);
    }
    else
    {
        if (letter[0] == *MagicSign || letter[1] == *MagicSign || letter[2] == *MagicSign || letter[3] == *MagicSign)
        {
            int i = 0;
            int largest = -1;
            int index;
            for (i = 0; i < 4; i++)
            {
                if (letter[i] == *MagicSign)
                {
                    if (number[i] > largest)
                    {
                        largest = number[i];
                        index = i;
                    }
                }
            }
            *winner = index + 1; /*for example if number[0] is the largest, player 1 is the winner*/
            /*deciding the team points*/
            int NextStarter; /*the team that starts the next round*/
            if (index % 2 == 0)
            {
                (*team1points)++;
                NextStarter = 1;
            }
            else
            {
                (*team2points)++;
                NextStarter = 2;
            }
            printf("\n\nWell... player %d had the most valuable card, so team %d won this round!\nPlayer %d will start the next round.", *winner, NextStarter, *winner);
        }
        else
        {
            int count = 0; /*to count the cards with the same sign as the starter's card*/
            int i = 0;
            for (i = 0; i < 4; i++) /*we know that count is 1 at least*/
            {
                if (letter[i] == letter[*winner - 1])
                {
                    count++;
                }
            }
            if (count == 1)
            {
                /*winner is the same person so is not changed*/
                if (*winner == 1 || *winner == 3)
                {
                    *team1points++;
                }
                else
                {
                    *team2points++;
                }
                printf("player %d had the most valuable card and their team won this round\n", *winner);
            }
            else
            {
                int i = 0;
                int largest = -1;
                int index;
                for (i = 0; i < 4; i++)
                {
                    if (letter[i] == letter[*winner - 1])
                    {
                        if (number[i] > largest)
                        {
                            largest = number[i];
                            index = i;
                        }
                    }
                }
                *winner = index + 1; /*ex. if index is 0, player one is the winner*/
                int NextStarter;
                if (index % 2)
                {
                    (*team1points)++;
                    NextStarter = 1;
                }
                else
                {
                    (*team2points)++;
                    NextStarter = 2;
                }
                printf("\n\nWell... player %d had the most valuable card, so team %d won this round!\nPlayer %d will start the next round.", *winner, NextStarter, *winner);
            }
        }
    }
}