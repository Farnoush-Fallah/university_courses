#include "functions.c"
void checkMemory(void *memory);
int whichOrder(char *order, char *str2, char *str3);
void whichAction(int status, char *str2, char *str3, PROFILE *profileHead, int *activeUser, int *AlreadyInFunction);
void signup(PROFILE *profileHead, char *userName, char *password, int AlreadyInFunction);
void login(PROFILE *profileHead, int *activeUser, char *userName, char *password, int *AlreadyInFunction);
void getTextTillSpace(char **destination);
int getOrder(char **order, char **str2, char **str3);
void getLine(char **destination);
void post(PROFILE *profileHead, int activeUser);
void like(PROFILE *profileHead, int activeUser, char *username, char *postID);
void delete(PROFILE *profileHead, int activeUser, char *postID);
void logout(int *activeUSer, int *AlreadyInFunction);
void info(PROFILE *profileHead, int activeUser, int alreadyInFunction);
void find_user(PROFILE *profileHead, char *userName, int activeUser);
void writeIntoFile(PROFILE *profileHead, FILE *accounts, FILE *posts);