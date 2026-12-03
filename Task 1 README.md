## Task 1 – Calculate Invoice Totals

### Project Overview

The Inventory Billing CLI is a simulated billing application developed using the C programming language. The application calculates invoice totals based on product information entered by the user.
Users can enter multiple products along with their quantities and unit prices. The program calculates individual product totals, the invoice subtotal, applicable tax, and the final invoice amount. It also validates user inputs and displays the completed invoice in a structured format.
This project was developed as part of the C Programming Internship at **SWYNEX Technologies**.

## Objectives

- Develop a command-line inventory billing application using C.
- Accept multiple product entries.
- Calculate individual product totals.
- Calculate the invoice subtotal.
- Calculate tax based on a user-defined percentage.
- Generate the final invoice amount.
- Implement input validation.
- Display a formatted invoice.
- Record project assumptions and limitations.

## Technologies Used

- C Programming Language
- GCC Compiler
- Visual Studio Code
- Standard C Libraries
- Command Prompt / Terminal
- Git and GitHub

## Features Implemented

1. Accepts multiple product entries.
2. Records product name, quantity, and unit price.
3. Calculates individual product totals.
4. Calculates the invoice subtotal.
5. Accepts a tax percentage from the user.
6. Calculates the tax amount.
7. Calculates the final invoice total.
8. Displays a formatted invoice.
9. Validates product names and numerical inputs.
10. Rejects invalid quantities and negative prices.
11. Validates tax percentages between 0 and 100.
12. Handles invalid inputs without unexpected program termination.

## Calculation Method

**1. Individual Product Total**

Item Total = Quantity × Unit Price

**2. Invoice Subtotal**

Subtotal = Sum of All Individual Product Totals

**3. Tax Amount**

Tax Amount = Subtotal × Tax Percentage / 100

**4. Grand Total**

Grand Total = Subtotal + Tax Amount

## Project Structure

```text
inventory-billing-cli/
│
├── main.c
├── README.md
└── .gitignore
```

## Compilation

Make sure GCC is installed and configured.

Open the terminal in the project directory and execute:

```bash
gcc main.c -o billing -std=c11 -Wall -Wextra -pedantic
```

## Execution

**Windows:**

```bash
billing.exe
```

**Linux:**

```bash
./billing
```

## Sample Input

| Product | Quantity | Unit Price |
|---|---:|---:|
| Pen | 3 | 10.00 |
| Notebook | 2 | 45.00 |

Tax Percentage: 5%

## Expected Calculation

- Pen Total = 3 × 10 = 30.00
- Notebook Total = 2 × 45 = 90.00
- Subtotal = 120.00
- Tax Amount = 6.00
- Grand Total = 126.00

## Input Validation

The application validates the following inputs:

| Input | Validation |
|---|---|
| Product count | Must be between 1 and 100 |
| Product name | Cannot be empty |
| Quantity | Must be a positive integer |
| Unit price | Must be non-negative |
| Tax percentage | Must be between 0 and 100 |
| Numerical entries | Must contain valid numerical values |

Invalid entries are rejected with appropriate error messages.

## Assumptions and Decisions

- Product details are entered manually by the user.
- No external product database is used.
- Product prices are supplied by the user.
- Quantity must be a positive whole number.
- Unit price cannot be negative.
- Tax percentage is entered manually.
- Tax is calculated on the invoice subtotal.
- No discounts or additional charges are included.
- Monetary values are displayed to two decimal places.
- Product information is maintained only during program execution.

## Testing

The application can be tested using:

- Valid product information.
- Multiple product entries.
- Zero and negative quantities.
- Negative unit prices.
- Non-numeric inputs.
- Empty product names.
- Invalid tax percentages.
- Different combinations of quantities and prices.

The expected grand total for the sample input is **126.00**.

## Limitations

- Product information is not stored permanently.
- No actual inventory stock management is performed.
- No database integration is included.
- Discounts and shipping charges are not supported.
- No PDF or CSV invoice export is available.
- The application operates through a command-line interface.

## Future Enhancements

- Product database integration.
- Permanent invoice storage.
- Inventory stock management.
- Customer information management.
- Discount calculations.
- Multiple tax categories.
- Invoice number generation.
- PDF invoice generation.
- Sales reports.
- Graphical user interface.

## Conclusion

The Inventory Billing CLI demonstrates the implementation of a basic simulated billing system using C programming. It provides functionality for entering product details, calculating individual product totals, generating invoice subtotals, applying tax, and calculating the final invoice amount.
The project provides practical experience in C structures, arrays, functions, arithmetic operations, input validation, and formatted output.

## Author
M. Ayshwarya
