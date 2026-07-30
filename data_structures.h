
#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H

typedef struct {
    char name[50];
    char username[30];
    char password[30];
    char role[10]; // "citizen" or "politician"
} User;

typedef struct {
    char title[100];
    char description[300];
    char topic[30];
    int upvotes;
    int downvotes;
    char status[20]; // Pending, Reviewed, Accepted
} Suggestion;

#endif
