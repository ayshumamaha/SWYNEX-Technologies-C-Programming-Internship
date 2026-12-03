#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <math.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define NAME_LENGTH 100
#define INPUT_LENGTH 256

typedef struct {
    char name[NAME_LENGTH];
    int quantity;
    double unit_price;
    double total;
} Item;

/* Read user input safely */
int read_line(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);

    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }

    if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
        printf("Input is too long. Try again.\n");
        return -1;
    }

    buffer[strcspn(buffer, "\n")] = '\0';
    return 1;
}

/* Check empty or whitespace-only input */
int is_blank(const char *str) {
    while (*str) {
        if (!isspace((unsigned char)*str))
            return 0;
        str++;
    }
    return 1;
}

/* Read and validate integer values */
int read_integer(const char *prompt, int min, int max) {
    char input[INPUT_LENGTH];
    char *end;
    long value;

    while (1) {
        int status = read_line(prompt, input, sizeof(input));

        if (status == 0)
            exit(EXIT_SUCCESS);

        if (status == -1)
            continue;

        errno = 0;
        value = strtol(input, &end, 10);

        while (isspace((unsigned char)*end))
            end++;

        if (end == input || *end != '\0' ||
            errno == ERANGE || value < min || value > max) {
            printf("Invalid input. Enter a whole number between %d and %d.\n",
                   min, max);
            continue;
        }

        return (int)value;
    }
}

/* Read and validate decimal values */
double read_decimal(const char *prompt, double min, double max) {
    char input[INPUT_LENGTH];
    char *end;
    double value;

    while (1) {
        int status = read_line(prompt, input, sizeof(input));

        if (status == 0)
            exit(EXIT_SUCCESS);

        if (status == -1)
            continue;

        errno = 0;
        value = strtod(input, &end);

        while (isspace((unsigned char)*end))
            end++;

        if (end == input || *end != '\0' ||
            errno == ERANGE || !isfinite(value) ||
            value < min || value > max) {
            printf("Invalid input. Enter a value between %.2f and %.2f.\n",
                   min, max);
            continue;
        }

        return value;
    }
}

/* Read and validate product name */
void read_product_name(char *name, size_t size) {
    while (1) {
        int status = read_line("Enter product name: ", name, size);

        if (status == 0)
            exit(EXIT_SUCCESS);

        if (status == -1)
            continue;

        if (is_blank(name)) {
            printf("Product name cannot be empty.\n");
            continue;
        }

        return;
    }
}

/* Display invoice details */
void display_invoice(Item items[], int count,
                     double subtotal, double tax_rate,
                     double tax_amount, double grand_total) {

    printf("\n");
    printf("============================================================\n");
    printf("                    INVENTORY INVOICE\n");
    printf("============================================================\n");

    printf("%-4s %-20s %10s %12s %12s\n",
           "No.", "Product", "Quantity", "Unit Price", "Total");

    printf("------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-4d %-20.20s %10d %12.2f %12.2f\n",
               i + 1,
               items[i].name,
               items[i].quantity,
               items[i].unit_price,
               items[i].total);
    }

    printf("------------------------------------------------------------\n");
    printf("%-35s %24.2f\n", "Subtotal:", subtotal);
    printf("%-35s %23.2f%%\n", "Tax Rate:", tax_rate);
    printf("%-35s %24.2f\n", "Tax Amount:", tax_amount);

    printf("============================================================\n");
    printf("%-35s %24.2f\n", "GRAND TOTAL:", grand_total);
    printf("============================================================\n");

    printf("\nInvoice calculation completed successfully!\n");
}

/* Main function */
int main(void) {
    Item items[MAX_ITEMS];

    int count;
    double subtotal = 0.0;
    double tax_rate;
    double tax_amount;
    double grand_total;

    printf("================================================\n");
    printf("       INVENTORY BILLING CLI SYSTEM\n");
    printf("================================================\n");

    printf("\nEnter the number of products (1-%d).\n", MAX_ITEMS);

    count = read_integer("Number of products: ", 1, MAX_ITEMS);

    /* Enter product information */
    for (int i = 0; i < count; i++) {
        printf("\n--- Product %d ---\n", i + 1);

        read_product_name(items[i].name, NAME_LENGTH);

        items[i].quantity =
            read_integer("Enter quantity: ", 1, 1000000);

        items[i].unit_price =
            read_decimal("Enter unit price: ", 0.0, 1000000000.0);

        /* Calculate individual product total */
        items[i].total =
            items[i].quantity * items[i].unit_price;

        /* Update invoice subtotal */
        subtotal += items[i].total;
    }

    /* Enter tax percentage */
    printf("\n--- Tax Information ---\n");

    tax_rate =
        read_decimal("Enter tax percentage (0-100): ", 0.0, 100.0);

    /* Calculate tax and grand total */
    tax_amount = subtotal * tax_rate / 100.0;

    grand_total = subtotal + tax_amount;

    /* Display completed invoice */
    display_invoice(items, count, subtotal,
                    tax_rate, tax_amount, grand_total);

    return 0;
}
