#include <stdio.h>
#include <string.h>

void updateStatus(char title[], char newStatus[]) {
    FILE *fp = fopen("suggestions.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    char line[500];
    while (fgets(line, sizeof(line), fp)) {
        char t[100], d[300], topic[30], status[20];
        int up, down;
        sscanf(line, "%[^|]|%[^|]|%[^|]|%d|%d|%[^\n]", t, d, topic, &up, &down, status);
        if (strcmp(t, title) == 0) {
            strcpy(status, newStatus);
        }
        fprintf(temp, "%s|%s|%s|%d|%d|%s\n", t, d, topic, up, down, status);
    }
    fclose(fp); fclose(temp);
    remove("suggestions.txt");
    rename("temp.txt", "suggestions.txt");
}

