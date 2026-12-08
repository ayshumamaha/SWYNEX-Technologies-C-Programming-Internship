#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define NAME_LENGTH 50
#define FILE_NAME "inventory.txt"

typedef struct {
    char name[NAME_LENGTH];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];
int count = 0;

void saveInventory() {
    FILE *fp = fopen(FILE_NAME, "w");

    if (fp == NULL) {
        printf("Error saving inventory!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s|%d|%.2f\n",
                items[i].name,
                items[i].quantity,
                items[i].price);
    }

    fclose(fp);
}

void loadInventory() {
    FILE *fp = fopen(FILE_NAME, "r");

    if (fp == NULL)
        return;

    while (count < MAX_ITEMS &&
           fscanf(fp, "%49[^|]|%d|%f\n",
                  items[count].name,
                  &items[count].quantity,
                  &items[count].price) == 3) {
        count++;
    }

    fclose(fp);
}

void addProduct() {
    if (count >= MAX_ITEMS) {
        printf("Inventory is full!\n");
        return;
    }

    Item newItem;

    printf("Enter product name: ");
    scanf(" %49s", newItem.name);

    for (int i = 0; i < count; i++) {
        if (strcmp(items[i].name, newItem.name) == 0) {
            printf("Product already exists!\n");
            return;
        }
    }

    printf("Enter quantity: ");
    if (scanf("%d", &newItem.quantity) != 1 ||
        newItem.quantity < 0) {
        printf("Invalid quantity!\n");
        while (getchar() != '\n');
        return;
    }

    printf("Enter unit price: ");
    if (scanf("%f", &newItem.price) != 1 ||
        newItem.price < 0) {
        printf("Invalid price!\n");
        while (getchar() != '\n');
        return;
    }

    items[count++] = newItem;
    saveInventory();

    printf("Product added and saved successfully!\n");
}

void viewInventory() {
    if (count == 0) {
        printf("Inventory is empty!\n");
        return;
    }

    printf("\n----- INVENTORY RECORDS -----\n");
    printf("%-15s %-10s %-10s\n",
           "Product", "Quantity", "Price");

    for (int i = 0; i < count; i++) {
        printf("%-15s %-10d Rs. %.2f\n",
               items[i].name,
               items[i].quantity,
               items[i].price);
    }
}

void searchProduct() {
    char name[NAME_LENGTH];

    printf("Enter product name to search: ");
    scanf(" %49s", name);

    for (int i = 0; i < count; i++) {
        if (strcmp(items[i].name, name) == 0) {
            printf("\nProduct Found!\n");
            printf("Name: %s\n", items[i].name);
            printf("Quantity: %d\n", items[i].quantity);
            printf("Price: Rs. %.2f\n", items[i].price);
            return;
        }
    }

    printf("Product not found!\n");
}

void updateQuantity() {
    char name[NAME_LENGTH];
    int quantity;

    printf("Enter product name: ");
    scanf(" %49s", name);

    for (int i = 0; i < count; i++) {
        if (strcmp(items[i].name, name) == 0) {
            printf("Enter new quantity: ");

            if (scanf("%d", &quantity) != 1 || quantity < 0) {
                printf("Invalid quantity!\n");
                while (getchar() != '\n');
                return;
            }

            items[i].quantity = quantity;
            saveInventory();

            printf("Quantity updated successfully!\n");
            return;
        }
    }

    printf("Product not found!\n");
}

int main() {
    int choice;

    loadInventory();

    printf("===== INVENTORY RECORD SYSTEM =====\n");
    printf("Loaded %d saved record(s).\n", count);

    do {
        printf("\n1. Add Product\n");
        printf("2. View Inventory\n");
        printf("3. Search Product\n");
        printf("4. Update Quantity\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                addProduct();
                break;
            case 2:
                viewInventory();
                break;
            case 3:
                searchProduct();
                break;
            case 4:
                updateQuantity();
                break;
            case 5:
                printf("Inventory saved. Goodbye!\n");
                break;
            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 5);

    return 0;
}