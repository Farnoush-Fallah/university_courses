#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include"functionsHeader.h"
#define TRUE 1
typedef struct profile PROFILE;
typedef struct post POST;

int main(void)
{
    int status, size2, size3;
    int activeUser = 0; /*the user who is actively logged in*/
    int AlreadyInFunction = 0;
    char *order;
    char *str2;
    char *str3;
    FILE *accounts;
    FILE *posts;
    /*creating the head of the profiles*/
    /*the head doesn't save a real profile info*/
    PROFILE *profileHead = (PROFILE *)malloc(sizeof(PROFILE));
    checkMemory((void *)profileHead);
    profileHead->profileID = 0;
    profileHead->next = NULL;
    order = (char *)malloc(sizeof(char));
    checkMemory((void *)order);
    str2 = (char *)malloc(sizeof(char));
    checkMemory((void *)str2);
    str3 = (char *)malloc(sizeof(char));
    checkMemory((void *)str3);

    /*start the program*/
    while (TRUE)
    {
        int endOrNot = 1;
        printf("\nEnter your order, 0 if you want to end the program!\n");
        // endOrNot = getOrder(&order, &str2, &str3);
        endOrNot = getOrder(&order, &str2, &str3);
        if (endOrNot == 0)
        {
            printf("\nThank you for using this program. See you soon!\n");
            free(order);
            PROFILE *curr = profileHead->next;
            PROFILE *prev = profileHead;
            while (curr != NULL)
            {
                prev = curr;
                curr = curr->next;
                free(prev->postHead);
            }
            free(profileHead->postHead);
            free(profileHead);
            return 0;
        }
        status = whichOrder(order, str2, str3);
        if (status == 0)
        {
            continue;
        }
        whichAction(status, str2, str3, profileHead, &activeUser, &AlreadyInFunction);
        fflush(stdin);
        writeIntoFile(profileHead, accounts, posts);
        free(order);
        writeIntoFile(profileHead, accounts, posts);
        order = (char *)malloc(sizeof(char));
        checkMemory((void *)order);
        str2 = (char *)malloc(sizeof(char));
        checkMemory((void *)str2);
        str3 = (char *)malloc(sizeof(char));
        checkMemory((void *)str3);
    }
}