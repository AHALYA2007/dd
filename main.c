#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "data_structures.h"

// ---------------- AUTHENTICATION ----------------
void registerUser(User *user) {
    FILE *fp = fopen("database.txt", "a");
    fprintf(fp, "%s,%s,%s,%s\n", user->name, user->username, user->password, user->role);
    fclose(fp);
}

int loginUser(char username[], char password[], char role[]) {
    FILE *fp = fopen("database.txt", "r");
    char line[200];
    while (fgets(line, sizeof(line), fp)) {
        char name[50], uname[30], pass[30], r[10];
        sscanf(line, "%[^,],%[^,],%[^,],%[^\n]", name, uname, pass, r);
        if (strcmp(username, uname) == 0 && strcmp(password, pass) == 0) {
            strcpy(role, r);
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

// ---------------- SUGGESTION ----------------
void addSuggestion(Suggestion *s) {
    FILE *fp = fopen("suggestions.txt", "a");
    fprintf(fp, "%s|%s|%s|%d|%d|%s\n", s->title, s->description, s->topic, s->upvotes, s->downvotes, s->status);
    fclose(fp);
}

// ---------------- VOTING ----------------
void voteSuggestion(char title[], int upvote) {
    FILE *fp = fopen("suggestions.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    char line[500];
    while (fgets(line, sizeof(line), fp)) {
        char t[100], d[300], topic[30], status[20];
        int up, down;
        sscanf(line, "%[^|]|%[^|]|%[^|]|%d|%d|%[^\n]", t, d, topic, &up, &down, status);
        if (strcmp(t, title) == 0) {
            if (upvote) up++; else down++;
        }
        fprintf(temp, "%s|%s|%s|%d|%d|%s\n", t, d, topic, up, down, status);
    }
    fclose(fp); fclose(temp);
    remove("suggestions.txt");
    rename("temp.txt", "suggestions.txt");
}

// ---------------- FEEDBACK ----------------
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

// ---------------- POLITICIAN ----------------
void viewTopSuggestions() {
    FILE *fp = fopen("suggestions.txt", "r");
    char line[500];
    printf("Top Suggestions:\n");
    while (fgets(line, sizeof(line), fp)) {
        char t[100], d[300], topic[30], status[20];
        int up, down;
        sscanf(line, "%[^|]|%[^|]|%[^|]|%d|%d|%[^\n]", t, d, topic, &up, &down, status);
        if (up - down > 0) {
            printf("%s (%s): %s [Votes: %d] Status: %s\n", t, topic, d, up - down, status);
        }
    }
    fclose(fp);
}

// ---------------- MAIN ----------------
int main() {
    printf("Welcome to DIGITAL DEMOCRACY\n");

    // Sample usage
    User u = {"Aishu", "aishu123", "pass123", "citizen"};
    registerUser(&u);

    char role[10];
    if (loginUser("aishu123", "pass123", role)) {
        printf("Login successful as %s\n", role);
    } else {
        printf("Login failed\n");
    }

    Suggestion s = {"Free Education", "Provide free education for all", "Education", 0, 0, "Pending"};
    addSuggestion(&s);

    voteSuggestion("Free Education", 1);
    updateStatus("Free Education", "Reviewed");

    viewTopSuggestions();

    return 0;
}
