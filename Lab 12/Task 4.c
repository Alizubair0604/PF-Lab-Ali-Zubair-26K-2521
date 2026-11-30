#include <stdio.h>
#include <stdlib.h>

int main() {
    int categories;
    printf("Enter the number of movie categories: ");
    scanf("%d", &categories);

    if (categories <= 0) {
        printf("Number of categories must be greater than 0.\n");
        return 1;
    }

    // Dynamically allocate integer array for rating counts
    int *ratings = (int *)malloc(categories * sizeof(int));
    if (ratings == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    // Input rating count per category
    for (int i = 0; i < categories; i++) {
        printf("Enter rating count for category %d: ", i);
        scanf("%d", &ratings[i]);
    }

    // Compute total, average, and highest-rated category
    int totalRatings = 0;
    int highestIndex = 0;

    for (int i = 0; i < categories; i++) {
        totalRatings += ratings[i];
        if (ratings[i] > ratings[highestIndex]) {
            highestIndex = i;
        }
    }

    float avgRatings = (float)totalRatings / categories;

    printf("\n--- Initial Rating Summary ---\n");
    printf("Total ratings: %d\n", totalRatings);
    printf("Average ratings per category: %.2f\n", avgRatings);
    printf("Highest rating count: Category %d (%d ratings)\n", highestIndex, ratings[highestIndex]);

    // Allow updating rating count of a selected category
    int selectedIndex, updatedCount;
    printf("\nEnter category index to update rating count (0 to %d): ", categories - 1);
    scanf("%d", &selectedIndex);

    if (selectedIndex >= 0 && selectedIndex < categories) {
        printf("Enter new rating count for category %d: ", selectedIndex);
        scanf("%d", &updatedCount);
        ratings[selectedIndex] = updatedCount;

        // Recalculate and display updated values
        totalRatings = 0;
        highestIndex = 0;

        for (int i = 0; i < categories; i++) {
            totalRatings += ratings[i];
            if (ratings[i] > ratings[highestIndex]) {
                highestIndex = i;
            }
        }
        avgRatings = (float)totalRatings / categories;

        printf("\n--- Updated Rating Summary ---\n");
        for (int i = 0; i < categories; i++) {
            printf("Category %d: %d ratings\n", i, ratings[i]);
        }
        printf("Total ratings: %d\n", totalRatings);
        printf("Average ratings per category: %.2f\n", avgRatings);
        printf("Highest rating count: Category %d (%d ratings)\n", highestIndex, ratings[highestIndex]);
    } else {
        printf("Invalid category index.\n");
    }

    // Free dynamically allocated memory
    free(ratings);
    ratings = NULL;

    return 0;
}
