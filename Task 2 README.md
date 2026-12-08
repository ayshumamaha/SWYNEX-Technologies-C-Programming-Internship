# Inventory Record Management System

## Description
This project is a simple Inventory Record Management System developed using C programming. It allows users to add products, view inventory records, search for products, and update product quantities. The inventory records are stored in a text file so that the data can be accessed even after the program is closed.

## Features
- Add new products to the inventory.
- View all saved inventory records.
- Search for a product by name.
- Update the quantity of an existing product.
- Save inventory records in a text file.
- Load previously saved records when the program starts.
- Prevent duplicate product entries.
- Validate quantity and price inputs.

## Technologies Used
- Programming Language: C
- Compiler: GCC
- File Handling: Standard C File I/O
- Storage: Text file (`inventory.txt`)

## How to Run

1. Open the C source file in a C compiler or editor.
2. Compile the program:

   `gcc task2_inventory_persistence.c -o task2`

3. Run the program:

   `./task2`

4. Use the menu to manage inventory records.

## Storage
The program automatically creates or updates `inventory.txt` when products are added or quantities are modified. Existing records are loaded when the program starts.

## Limitations
- Data is stored locally in a text file.
- Product names are limited to a fixed length.
- The program supports a maximum of 100 products.
- It is a simulated inventory system and does not use a database.

## Conclusion
This project demonstrates basic inventory management and file handling in C. It provides a simple way to maintain product records even after restarting the program.

## Author
M. Ayshwarya
