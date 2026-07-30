typedef struct {
    char name[50];
    char username[30];
    char password[30];
    char role[10];
} User;

void registerUser(User *user);
int loginUser(char username[], char password[]);
