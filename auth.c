#include <stdio.h>
#include <string.h>
#include "auth.h"

void registerUser(User *user) {
    FILE *fp = fopen("database.txt", "a");
    fprintf(fp, "%s,%s,%s,%s\n", user->name, user->username, user->password, user->role);
    fclose(fp);
}

int loginUser(char username[], char password[]) {
    FILE *fp = fopen("database.txt", "r");
    char line[200];
    while (fgets(line, sizeof(line), fp)) {
        char name[50], uname[30], pass[30], role[10];
        sscanf(line, "%[^,],%[^,],%[^,],%[^\n]", name, uname, pass, role);
        if (strcmp(username, uname) == 0 && strcmp(password, pass) == 0) {
            fclose(fp);
            return strcmp(role, "citizen") == 0 ? 1 : 2;
        }
    }
    fclose(fp);
    return 0;
}

