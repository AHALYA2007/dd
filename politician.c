#include <stdio.h>
#include <string.h>
#include "data_structures.h"

void reviewSuggestion(char title[], char newStatus[]) {
    Suggestion* temp = suggestionHead;
    while (temp) {
        if (strcmp(temp->title, title) == 0) {
            strcpy(temp->status, newStatus);
            printf("Suggestion '%s' marked as %s\n", title, newStatus);
            return;
        }
        temp = temp->next;
    }
    printf("Suggestion not found.\n");
}
