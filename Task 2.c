#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 500

int main() {
    int n;
    printf("Enter the number of feedback entries: ");
    scanf("%d", &n);
    getchar(); // Clear leftover newline from scanf so fgets reads properly

    if (n <= 0) {
        printf("No feedback entries to process.\n");
        return 1;
    }

    // Start with a pointer array that grows as each feedback entry is added
    char **feedbacks = NULL;
    int count = 0;

    for (int i = 0; i < n; i++) {
        char buffer[MAX_LEN];
        printf("Enter feedback %d: ", i + 1);
        fgets(buffer, MAX_LEN, stdin);

        // Strip the trailing newline if fgets captured one
        buffer[strcspn(buffer, "\n")] = '\0';

        // Grow the array of string pointers dynamically using realloc
        char **temp = (char **)realloc(feedbacks, (count + 1) * sizeof(char *));
        if (temp == NULL) {
            printf("Failed to resize feedback list!\n");
            for (int j = 0; j < count; j++) {
                free(feedbacks[j]);
            }
            free(feedbacks);
            return 1;
        }
        feedbacks = temp;

        // Allocate exact memory needed for this individual feedback string
        int len = strlen(buffer);
        feedbacks[count] = (char *)malloc((len + 1) * sizeof(char));
        if (feedbacks[count] == NULL) {
            printf("Failed to allocate memory for feedback %d!\n", i + 1);
            for (int j = 0; j < count; j++) {
                free(feedbacks[j]);
            }
            free(feedbacks);
            return 1;
        }

        strcpy(feedbacks[count], buffer);
        count++;
    }

    // Count total characters and track the longest feedback using pointer traversal
    int totalChars = 0;
    char *longestMsg = feedbacks[0];
    int maxLen = 0;

    for (int i = 0; i < count; i++) {
        char *ptr = feedbacks[i];
        int currentLen = 0;

        // Walk through each character until the null terminator
        while (*ptr != '\0') {
            currentLen++;
            totalChars++;
            ptr++;
        }

        if (currentLen > maxLen) {
            maxLen = currentLen;
            longestMsg = feedbacks[i];
        }
    }

    // Display all entries and summary details
    printf("\n--- All Feedback Entries ---\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, feedbacks[i]);
    }

    printf("\nTotal characters across all feedback: %d\n", totalChars);
    printf("Longest feedback (%d characters): %s\n", maxLen, longestMsg);

    // Free each feedback string first, then the pointer array itself
    for (int i = 0; i < count; i++) {
        free(feedbacks[i]);
        feedbacks[i] = NULL;
    }
    free(feedbacks);
    feedbacks = NULL;

    return 0;
}
