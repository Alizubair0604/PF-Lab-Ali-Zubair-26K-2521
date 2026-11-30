#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LEN 200

// Helper to inspect which character categories exist in a string using ASCII ranges
void analyzeCategories(const char *str, int *hasUpper, int *hasLower, int *hasDigit, int *hasSpecial) {
    *hasUpper = 0;
    *hasLower = 0;
    *hasDigit = 0;
    *hasSpecial = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        unsigned char ch = (unsigned char)str[i];
        if (ch >= 'A' && ch <= 'Z') {
            *hasUpper = 1;
        } else if (ch >= 'a' && ch <= 'z') {
            *hasLower = 1;
        } else if (ch >= '0' && ch <= '9') {
            *hasDigit = 1;
        } else if (ch > 32 && ch < 127) {
            // Printable non-alphanumeric characters (like !, @, #, $, %, etc.)
            *hasSpecial = 1;
        }
    }
}

// Computes similarity percentage based on how many pattern categories are matched
float calculateSimilarity(const char *pattern, const char *attempt) {
    int pUpper, pLower, pDigit, pSpecial;
    int aUpper, aLower, aDigit, aSpecial;

    analyzeCategories(pattern, &pUpper, &pLower, &pDigit, &pSpecial);
    analyzeCategories(attempt, &aUpper, &aLower, &aDigit, &aSpecial);

    int patternCategoryCount = pUpper + pLower + pDigit + pSpecial;
    if (patternCategoryCount == 0) {
        return 0.0f;
    }

    int matchedCategories = 0;
    if (pUpper && aUpper) matchedCategories++;
    if (pLower && aLower) matchedCategories++;
    if (pDigit && aDigit) matchedCategories++;
    if (pSpecial && aSpecial) matchedCategories++;

    return ((float)matchedCategories / patternCategoryCount) * 100.0f;
}

int main() {
    int numParticipants;
    printf("Enter the number of participants: ");
    scanf("%d", &numParticipants);
    getchar(); // Clear trailing newline

    if (numParticipants <= 0) {
        printf("Number of participants must be greater than 0.\n");
        return 1;
    }

    char tempBuffer[MAX_INPUT_LEN];

    // Read password pattern and store it dynamically
    printf("Enter the password pattern string (e.g., Aa#91!): ");
    fgets(tempBuffer, MAX_INPUT_LEN, stdin);
    tempBuffer[strcspn(tempBuffer, "\n")] = '\0';

    char *pattern = (char *)malloc((strlen(tempBuffer) + 1) * sizeof(char));
    if (pattern == NULL) {
        printf("Memory allocation failed for pattern string!\n");
        return 1;
    }
    strcpy(pattern, tempBuffer);

    // Allocate pointer array for participant passwords and array for similarity scores
    char **attempts = (char **)malloc(numParticipants * sizeof(char *));
    float *scores = (float *)malloc(numParticipants * sizeof(float));

    if (attempts == NULL || scores == NULL) {
        printf("Memory allocation failed for participant arrays!\n");
        free(pattern);
        free(attempts);
        free(scores);
        return 1;
    }

    // Read each participant's attempt using DMA and compute similarity
    for (int i = 0; i < numParticipants; i++) {
        printf("Enter password attempt for participant %d: ", i + 1);
        fgets(tempBuffer, MAX_INPUT_LEN, stdin);
        tempBuffer[strcspn(tempBuffer, "\n")] = '\0';

        attempts[i] = (char *)malloc((strlen(tempBuffer) + 1) * sizeof(char));
        if (attempts[i] == NULL) {
            printf("Memory allocation failed for participant %d!\n", i + 1);
            for (int j = 0; j < i; j++) {
                free(attempts[j]);
            }
            free(attempts);
            free(scores);
            free(pattern);
            return 1;
        }
        strcpy(attempts[i], tempBuffer);

        scores[i] = calculateSimilarity(pattern, attempts[i]);
    }

    // Display results and track the highest similarity score
    int bestIndex = 0;
    printf("\n--- Similarity Results (Pattern: %s) ---\n", pattern);
    for (int i = 0; i < numParticipants; i++) {
        printf("Participant %d | Password: %-15s | Similarity: %.2f%%\n",
               i + 1, attempts[i], scores[i]);
        if (scores[i] > scores[bestIndex]) {
            bestIndex = i;
        }
    }

    printf("\nHighest Similarity:\n");
    printf("Participant %d with password \"%s\" (%.2f%%)\n",
           bestIndex + 1, attempts[bestIndex], scores[bestIndex]);

    // Release all dynamically allocated memory
    for (int i = 0; i < numParticipants; i++) {
        free(attempts[i]);
        attempts[i] = NULL;
    }
    free(attempts);
    attempts = NULL;

    free(scores);
    scores = NULL;

    free(pattern);
    pattern = NULL;

    return 0;
}
