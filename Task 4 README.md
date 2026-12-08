# Inventory Billing CLI – Edge Case Testing

## Description
This project focuses on testing edge cases in a simulated Inventory Billing CLI developed using C programming. The program checks how the system handles invalid, unusual, and boundary inputs to improve reliability and prevent unexpected behaviour.

## Features
- Validate product names.
- Reject empty inputs.
- Check quantity values.
- Reject negative quantities.
- Validate unit prices.
- Reject negative or invalid prices.
- Handle duplicate product entries.
- Check maximum inventory capacity.
- Validate menu choices.
- Handle invalid and non-numeric inputs.

## Technologies Used
- Programming Language: C
- Compiler: GCC
- Standard Libraries: stdio.h, stdlib.h, string.h, errno.h, ctype.h, math.h

## How to Run

1. Open the C source file in a C compiler or editor.
2. Compile the program:

   `gcc task4_edge_case_testing.c -o task4 -lm`

3. Run the program:

   `./task4`

4. Enter different valid and invalid inputs to observe the program's responses.

## Testing and Validation
The program is designed to handle different test scenarios, including:
- Empty product names.
- Zero or negative quantities.
- Negative or invalid prices.
- Duplicate products.
- Invalid menu selections.
- Maximum inventory capacity.
- Unusually large numeric values.

## Assumptions and Limitations
- Product quantities must be non-negative whole numbers.
- Unit prices must be non-negative.
- Product names must fit within the defined character limit.
- Inventory capacity is limited by the program.
- Testing uses manually entered sample data.
- The program is a simulated CLI application and does not connect to a real inventory database.

## Conclusion
This project demonstrates the importance of edge case testing and input validation in C programming. Testing unusual and invalid inputs helps identify potential errors and makes the inventory application more reliable.

## Author
M. Ayshwarya
