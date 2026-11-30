#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERNAME_LEN 100

// Returns 1 if the string has at least one digit (0-9), otherwise 0
int containsDigit(char *str) {
    if (str == NULL) {
        return 0;
    }

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] >= '0' && str[i] <= '9') {
            return 1;
        }
    }
    return 0;
}

int main() {
    int n;
    printf("How many usernames do you want to enter? ");
    scanf("%d", &n);
    getchar(); // Consume newline after number input

    if (n <= 0) {
        printf("Please enter a positive number of usernames.\n");
        return 1;
    }

    // Allocate memory for an array of char pointers
    char **usernames = (char **)malloc(n * sizeof(char *));
    if (usernames == NULL) {
        printf("Memory allocation failed for usernames array!\n");
        return 1;
    }

    // Allocate memory for each username individually and read input
    for (int i = 0; i < n; i++) {
        char temp[MAX_USERNAME_LEN];
        printf("Enter username %d: ", i + 1);
        fgets(temp, MAX_USERNAME_LEN, stdin);
        temp[strcspn(temp, "\n")] = '\0';

        usernames[i] = (char *)malloc((strlen(temp) + 1) * sizeof(char));
        if (usernames[i] == NULL) {
            printf("Memory allocation failed for username %d!\n", i + 1);
            for (int j = 0; j < i; j++) {
                free(usernames[j]);
            }
            free(usernames);
            return 1;
        }
        strcpy(usernames[i], temp);
    }

    // Remove usernames containing any digit and compact the array
    int validCount = 0;
    for (int i = 0; i < n; i++) {
        if (containsDigit(usernames[i])) {
            // Free memory of removed username right away to prevent memory leaks
            free(usernames[i]);
            usernames[i] = NULL;
        } else {
            usernames[validCount] = usernames[i];
            validCount++;
        }
    }

    // Display remaining usernames without digits
    printf("\n--- Valid Usernames (No Digits) ---\n");
    if (validCount == 0) {
        printf("No usernames without digits found.\n");
    } else {
        for (int i = 0; i < validCount; i++) {
            printf("%d. %s\n", i + 1, usernames[i]);
        }
    }

    // Clean up remaining allocated strings and the main array
    for (int i = 0; i < validCount; i++) {
        free(usernames[i]);
        usernames[i] = NULL;
    }
    free(usernames);
    usernames = NULL;

    return 0;
}
