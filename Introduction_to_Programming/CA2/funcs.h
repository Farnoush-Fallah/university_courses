#include "funcs.c"
void shuffle_card(int *card);
void choose_magic_sign(char LettPlayer[4][11], int NumPlayer[4][11], char *MagicSign);
void table_and_board(char LettPlayer[4][11], int NumPlayer[4][11], char letter[4], int number[4], int *team1points, int *team2points);
void player1(char LettPlayer[4][11], int NumPlayer[4][11], char letter[4], int number[4], int winner);
void OtherPlayers(char letter[4], int number[4], char *MagicSign, char LettPlayer[4][11], int NumPlayer[4][11], int *winner, int player);
void decide(char letter[4], int number[4], char *MagicSign, int *winner, int *team1points, int *team2points);