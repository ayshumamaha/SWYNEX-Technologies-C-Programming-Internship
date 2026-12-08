# Inventory Billing CLI – Menu and Validation

## Description
This project implements a menu-driven Inventory Billing CLI using C programming. It allows users to add products, view inventory, search for products, and update product quantities through a simple menu. Input validation is included to handle invalid entries and prevent incorrect data from being accepted.

## Features
- Menu-driven interface.
- Add new products.
- View available inventory.
- Search for products by name.
- Update product quantities.
- Validate menu choices.
- Validate product names, quantities, and prices.
- Handle empty and invalid inputs.
- Prevent duplicate product entries.

## Technologies Used
- Programming Language: C
- Compiler: GCC
- Standard Libraries: stdio.h, stdlib.h, string.h, errno.h, ctype.h, math.h

## How to Run

1. Open the C source file in a C compiler or editor.
2. Compile the program:

   `gcc task3_menu_validation.c -o task3 -lm`

3. Run the program:

   `./task3`

4. Select an option from the displayed menu.

## Input Validation
The program checks user input before processing it. Invalid menu choices, empty product names, negative quantities, invalid prices, and non-numeric values are rejected with appropriate error messages.

## Limitations
- Inventory records are maintained only while the program is running.
- Data is not permanently stored in a file.
- The program supports a maximum of 100 products.
- It is a basic command-line simulation.

## Conclusion
This project demonstrates how menu-driven programming and input validation can be implemented in C. It improves the reliability and usability of a basic inventory management application.

## Author
M. Ayshwarya
