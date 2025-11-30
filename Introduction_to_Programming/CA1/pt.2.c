#include <stdio.h>
int main(void)
{
    int n = 0;     /*number of days*/
    int total = 0; /*the total amount of calories*/
    int FoodType;  /*the number of the eaten food*/
    printf("please enter the number of days, then enter the numbers of the food you've eaten\n");
    scanf("%d", &n);
    int i = 0;
    for (i; i < n; i++)
    {
        scanf("%d", &FoodType);
        switch (FoodType)
        {
        case 1:
            total = total + 329;
            break;
        case 2:
            total = total + 127;
            break;
        case 3:
            total = total + 61;
            break;
        case 4:
            total = total + 83;
            break;
        case 5:
            total = total + 156;
            break;
        case 6:
            total = total + 296;
            break;
        case 7:
            total = total + 496;
            break;
        case 8:
            total = total + 73;
            break;
        case 9:
            total = total + 34;
            break;
        case 10:
            total = total + 16;
            break;
        }
    }

    total = total - 100 * n;
    if (total > 0)
    {
        printf("chagh");
    }
    if (total < 0)
    {
        printf("laghar");
    }
    if (total == 0)
    {
        printf("bedoon taghir");
    }
}