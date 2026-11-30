#include <stdio.h>
#include <stdlib.h>

int main() {
    int numCategories;
    printf("Enter the number of book categories: ");
    scanf("%d", &numCategories);

    if (numCategories <= 0) {
        printf("Number of categories must be greater than 0.\n");
        return 1;
    }

    // Allocate memory on the heap for stock counts of each category
    int *stock = (int *)malloc(numCategories * sizeof(int));
    if (stock == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    // Get initial stock for every category
    for (int i = 0; i < numCategories; i++) {
        printf("Enter stock for category %d: ", i);
        scanf("%d", &stock[i]);
    }

    // Calculate total stock and find the index with the lowest stock
    int totalStock = 0;
    int lowestIndex = 0;

    for (int i = 0; i < numCategories; i++) {
        totalStock += stock[i];
        if (stock[i] < stock[lowestIndex]) {
            lowestIndex = i;
        }
    }

    float avgStock = (float)totalStock / numCategories;

    printf("\n--- Stock Summary ---\n");
    printf("Total stock: %d\n", totalStock);
    printf("Average stock per category: %.2f\n", avgStock);
    printf("Category with lowest stock: Index %d (Stock: %d)\n", lowestIndex, stock[lowestIndex]);

    // Allow the user to update stock for a chosen category
    int updateIndex, newStock;
    printf("\nEnter category index to update stock (0 to %d): ", numCategories - 1);
    scanf("%d", &updateIndex);

    if (updateIndex >= 0 && updateIndex < numCategories) {
        printf("Enter new stock for category %d: ", updateIndex);
        scanf("%d", &newStock);
        stock[updateIndex] = newStock;

        // Recalculate totals after updating so displayed stats stay accurate
        totalStock = 0;
        lowestIndex = 0;
        for (int i = 0; i < numCategories; i++) {
            totalStock += stock[i];
            if (stock[i] < stock[lowestIndex]) {
                lowestIndex = i;
            }
        }
        avgStock = (float)totalStock / numCategories;

        printf("\n--- Updated Stock Summary ---\n");
        printf("Updated stock at index %d: %d\n", updateIndex, stock[updateIndex]);
        printf("New total stock: %d\n", totalStock);
        printf("New average stock per category: %.2f\n", avgStock);
        printf("New lowest stock category: Index %d (Stock: %d)\n", lowestIndex, stock[lowestIndex]);
    } else {
        printf("Invalid category index. Skipping update.\n");
    }

    // Free allocated memory and avoid leaving a dangling pointer
    free(stock);
    stock = NULL;

    return 0;
}
