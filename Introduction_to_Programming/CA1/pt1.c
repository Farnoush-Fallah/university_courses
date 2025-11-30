#include<stdio.h>
int main(void)
{

    int number; /*the number entered by user*/
    int floor_number; /*the number of the floor*/
    int room_number; /*the number of the room*/
    int area; /*ناحیه*/
    float jump; /*the height of the first jump, entered by user*/
    int height; /*the height parsa has to jump*/
    int count=0; /*تعداد دفعات پرش*/
    float total_height; /*the height of the jump*/

    printf("Please enter the room number and the height of the first jump\n");
    scanf("%d\n%f" , &number, &jump);

    floor_number = number/100;
    /*مثلا عدد 214 تقسیم بر 100 میشود 2.14 که چون به صورت صحیح ذخیره شده همان 2 را تحویل می دهد*/

    room_number = number - (100 * floor_number); /* for example : 14 = 214 - ( 100 * 2) */

    if (1 <= room_number && room_number <= 4) {
        area = 1;

    }
    if ( 5 <= room_number && room_number <= 8) {
        area = 2;

    }
    if ( 9 <= room_number && room_number <= 12) {
        area = 3;

    }
    if ( 13 <= room_number && room_number <= 16) {
        area = 4;
    }

    height = (2 * floor_number) + 1; /*مثلا برای 6 طبقه باید 13 متر بپرد*/


    while(total_height < height - jump) {
        total_height = total_height + jump/2;
        count++;
    }
    /*در این برنامه پرش اولیه هم جزو تعداد پرش ها شمرده نمی شود*/

    printf("the area you should jump is: %d\nthe number of times you have to jump is: %d" , area , count);

    }