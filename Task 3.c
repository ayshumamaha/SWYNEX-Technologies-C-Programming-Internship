#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>
#include <math.h>

#define MAX_ITEMS 100
#define NAME_LENGTH 50
#define INPUT_LENGTH 100

typedef struct {
    char name[NAME_LENGTH];
    int quantity;
    double price;
} Item;

Item items[MAX_ITEMS];
int itemCount = 0;

/* Read input safely */
int getInput(const char *prompt, char *buffer, size_t size) {
    int ch;

    printf("%s", prompt);

    if (fgets(buffer, (int)size, stdin) == NULL)
        return 0;

    if (strchr(buffer, '\n') == NULL) {
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        printf("Input too long. Please try again.\n");
        return -1;
    }

    buffer[strcspn(buffer, "\n")] = '\0';

    char *start = buffer;
    while (isspace((unsigned char)*start))
        start++;

    if (start != buffer)
        memmove(buffer, start, strlen(start) + 1);

    size_t length = strlen(buffer);
    while (length > 0 &&
           isspace((unsigned char)buffer[length - 1])) {
        buffer[--length] = '\0';
    }

    return 1;
}

/* Validate integer input */
int readInteger(const char *prompt, int *value) {
    char input[INPUT_LENGTH];
    char *end;
    long number;

    if (getInput(prompt, input, sizeof(input)) != 1)
        return 0;

    errno = 0;
    number = strtol(input, &end, 10);

    if (input[0] == '\0' || end == input ||
        *end != '\0' || errno == ERANGE ||
        number < 0 || number > 1000000) {
        printf("Invalid input. Enter a whole number between 0 and 1000000.\n");
        return 0;
    }

    *value = (int)number;
    return 1;
}

/* Validate price input */
int readPrice(const char *prompt, double *value) {
    char input[INPUT_LENGTH];
    char *end;
    double price;

    if (getInput(prompt, input, sizeof(input)) != 1)
        return 0;

    errno = 0;
    price = strtod(input, &end);

    if (input[0] == '\0' || end == input ||
        *end != '\0' || errno == ERANGE ||
        !isfinite(price) || price < 0.0 ||
        price > 1000000000.0) {
        printf("Invalid price. Enter a valid non-negative amount.\n");
        return 0;
    }

    *value = price;
    return 1;
}

/* Find a product */
int findItem(const char *name) {
    for (int i = 0; i < itemCount; i++) {
        if (strcmp(items[i].name, name) == 0)
            return i;
    }

    return -1;
}

/* Add product */
void addProduct(void) {
    char name[NAME_LENGTH];
    int quantity;
    double price;

    if (itemCount >= MAX_ITEMS) {
        printf("Inventory is full!\n");
        return;
    }

    if (getInput("Enter product name: ", name, sizeof(name)) != 1 ||
        name[0] == '\0') {
        printf("Product name cannot be empty.\n");
        return;
    }

    if (findItem(name) != -1) {
        printf("Product already exists!\n");
        return;
    }

    if (!readInteger("Enter quantity: ", &quantity))
        return;

    if (!readPrice("Enter unit price: ", &price))
        return;

    strcpy(items[itemCount].name, name);
    items[itemCount].quantity = quantity;
    items[itemCount].price = price;

    itemCount++;

    printf("Product added successfully!\n");
}

/* View inventory */
void viewInventory(void) {
    if (itemCount == 0) {
        printf("Inventory is empty!\n");
        return;
    }

    printf("\n--------- INVENTORY RECORDS ---------\n");
    printf("%-20s %-10s %-12s\n",
           "Product", "Quantity", "Price");

    for (int i = 0; i < itemCount; i++) {
        printf("%-20s %-10d Rs. %-10.2f\n",
               items[i].name,
               items[i].quantity,
               items[i].price);
    }

    printf("-------------------------------------\n");
}

/* Search product */
void searchProduct(void) {
    char name[NAME_LENGTH];
    int index;

    if (getInput("Enter product name to search: ",
                 name, sizeof(name)) != 1 ||
        name[0] == '\0') {
        printf("Please enter a valid product name.\n");
        return;
    }

    index = findItem(name);

    if (index == -1) {
        printf("Product not found!\n");
    } else {
        printf("\nProduct Found!\n");
        printf("Name: %s\n", items[index].name);
        printf("Quantity: %d\n", items[index].quantity);
        printf("Price: Rs. %.2f\n", items[index].price);
    }
}

/* Update product quantity */
void updateQuantity(void) {
    char name[NAME_LENGTH];
    int quantity;
    int index;

    if (getInput("Enter product name: ",
                 name, sizeof(name)) != 1 ||
        name[0] == '\0') {
        printf("Please enter a valid product name.\n");
        return;
    }

    index = findItem(name);

    if (index == -1) {
        printf("Product not found!\n");
        return;
    }

    if (!readInteger("Enter new quantity: ", &quantity))
        return;

    items[index].quantity = quantity;

    printf("Quantity updated successfully!\n");
}

/* Display menu */
void displayMenu(void) {
    printf("\n===== INVENTORY BILLING CLI =====\n");
    printf("1. Add Product\n");
    printf("2. View Inventory\n");
    printf("3. Search Product\n");
    printf("4. Update Quantity\n");
    printf("5. Exit\n");
}

/* Main function */
int main(void) {
    char input[INPUT_LENGTH];
    char *end;
    long choice;

    while (1) {
        displayMenu();

        if (getInput("Enter your choice (1-5): ",
                     input, sizeof(input)) != 1) {
            printf("Invalid menu input!\n");
            continue;
        }

        errno = 0;
        choice = strtol(input, &end, 10);

        if (input[0] == '\0' || end == input ||
            *end != '\0' || errno == ERANGE ||
            choice < 1 || choice > 5) {
            printf("Invalid choice! Enter a number from 1 to 5.\n");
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
                printf("Exiting Inventory Billing CLI. Goodbye!\n");
                return 0;
        }
    }

    return 0;
}