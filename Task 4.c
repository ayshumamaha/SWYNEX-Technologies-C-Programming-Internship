#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <math.h>

#define MAX_ITEMS 100
#define NAME_LENGTH 100
#define INPUT_LENGTH 256

typedef struct {
    char name[NAME_LENGTH];
    long quantity;
    double unit_price;
    double total;
} Item;

int read_line(const char *prompt, char *buffer, size_t size) {
    int ch;
    printf("%s", prompt);

    if (fgets(buffer, (int)size, stdin) == NULL) return 0;

    if (strchr(buffer, '\n') == NULL) {
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        printf("Input is too long. Please try again.\n");
        return -1;
    }

    buffer[strcspn(buffer, "\n")] = '\0';
    return 1;
}

int read_long_value(const char *prompt, long *value) {
    char input[INPUT_LENGTH], *end;
    long result;

    if (read_line(prompt, input, sizeof(input)) != 1) return 0;

    errno = 0;
    result = strtol(input, &end, 10);
    while (*end == ' ' || *end == '\t' || *end == '\r') end++;

    if (input[0] == '\0' || end == input || *end != '\0' || errno == ERANGE) {
        printf("Invalid number. Enter a whole number.\n");
        return 0;
    }

    *value = result;
    return 1;
}

int read_double_value(const char *prompt, double *value) {
    char input[INPUT_LENGTH], *end;
    double result;

    if (read_line(prompt, input, sizeof(input)) != 1) return 0;

    errno = 0;
    result = strtod(input, &end);
    while (*end == ' ' || *end == '\t' || *end == '\r') end++;

    if (input[0] == '\0' || end == input || *end != '\0' ||
        errno == ERANGE || !isfinite(result)) {
        printf("Invalid amount. Enter a valid numeric value.\n");
        return 0;
    }

    *value = result;
    return 1;
}

int add_item(Item items[], int *count) {
    char name[NAME_LENGTH];
    long quantity;
    double price, total;
    int i;

    if (*count >= MAX_ITEMS) {
        printf("Invoice is full. Cannot add more items.\n");
        return 0;
    }

    if (read_line("Enter product name: ", name, sizeof(name)) != 1) return 0;
    if (name[0] == '\0') {
        printf("Product name cannot be empty.\n");
        return 0;
    }

    for (i = 0; i < *count; i++) {
        if (strcmp(items[i].name, name) == 0) {
            printf("This product is already in the invoice.\n");
            return 0;
        }
    }

    if (!read_long_value("Enter quantity (greater than 0): ", &quantity)) return 0;
    if (quantity <= 0) {
        printf("Quantity must be greater than zero.\n");
        return 0;
    }

    if (!read_double_value("Enter unit price (0 or greater): ", &price)) return 0;
    if (price < 0.0) {
        printf("Unit price cannot be negative.\n");
        return 0;
    }

    total = (double)quantity * price;
    if (!isfinite(total) || total > 1.0e12) {
        printf("Line total is too large. Item was not added.\n");
        return 0;
    }

    strcpy(items[*count].name, name);
    items[*count].quantity = quantity;
    items[*count].unit_price = price;
    items[*count].total = total;
    (*count)++;

    printf("Item added successfully.\n");
    return 1;
}

void display_invoice(const Item items[], int count, double tax_rate) {
    double subtotal = 0.0, tax, grand_total;
    int i;

    if (count == 0) {
        printf("\nNo items have been added. Invoice is empty.\n");
        return;
    }

    printf("\n================ INVOICE ================\n");
    printf("%-20s %10s %12s %12s\n", "Product", "Quantity", "Unit Price", "Total");
    printf("--------------------------------------------------------\n");

    for (i = 0; i < count; i++) {
        printf("%-20s %10ld %12.2f %12.2f\n",
               items[i].name, items[i].quantity, items[i].unit_price, items[i].total);
        subtotal += items[i].total;
    }

    if (!isfinite(subtotal) || subtotal > 1.0e12) {
        printf("Invoice total is outside the supported limit.\n");
        return;
    }

    tax = subtotal * tax_rate / 100.0;
    grand_total = subtotal + tax;

    if (!isfinite(tax) || !isfinite(grand_total)) {
        printf("Unable to calculate invoice total safely.\n");
        return;
    }

    printf("--------------------------------------------------------\n");
    printf("%-34s %12.2f\n", "Subtotal:", subtotal);
    printf("%-34s %12.2f\n", "Tax:", tax);
    printf("%-34s %12.2f\n", "Grand Total:", grand_total);
    printf("==========================================\n");
}

int main(void) {
    Item items[MAX_ITEMS];
    int item_count = 0;
    long choice;
    double tax_rate = 5.0;

    printf("INVENTORY BILLING CLI - EDGE CASE TESTING\n");
    printf("Default tax rate: %.2f%%\n", tax_rate);

    while (1) {
        printf("\n1. Add item\n2. View invoice\n3. Change tax rate\n4. Exit\n");

        if (!read_long_value("Enter your choice: ", &choice)) {
            printf("Please enter a valid menu option.\n");
            continue;
        }

        switch (choice) {
            case 1:
                add_item(items, &item_count);
                break;
            case 2:
                display_invoice(items, item_count, tax_rate);
                break;
            case 3: {
                double new_rate;
                if (read_double_value("Enter tax rate (0 to 100): ", &new_rate)) {
                    if (new_rate < 0.0 || new_rate > 100.0)
                        printf("Tax rate must be between 0 and 100.\n");
                    else {
                        tax_rate = new_rate;
                        printf("Tax rate updated.\n");
                    }
                }
                break;
            }
            case 4:
                printf("Program closed.\n");
                return 0;
            default:
                printf("Invalid menu choice. Select 1, 2, 3, or 4.\n");
        }
    }
}
