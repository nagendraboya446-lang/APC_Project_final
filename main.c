/*
--------------------------------------------------------------------------------
Author      : Boya Nagendra
Date        : 08-09-2026
Project     : Arbitrary Precision Calculator (APC)
Language    : C
Compiler    : GCC / VS Code

Description :
The Arbitrary Precision Calculator (APC) is a console-based C application
used to perform arithmetic operations on very large integers. It uses a
Doubly Linked List to store digits and overcome the limitations of standard
C data types.

The project provides the following features:
1. Accept large numbers through command-line arguments.
2. Support positive and negative numbers.
3. Perform Addition, Subtraction, Multiplication, and Division.
4. Handle carry and borrow operations.
5. Compare large numbers.
6. Handle division by zero.
7. Display the final result.
8. Free dynamically allocated memory.

Files Used :
1. main.c            - Main function and operation selection.
2. apc.h             - Structures, macros, and function prototypes.
3. digit_to_list.c   - Converts numbers into Doubly Linked Lists.
4. addition.c        - Performs addition.
5. subtraction.c     - Performs subtraction.
6. multiplication.c  - Performs multiplication.
7. division.c        - Performs division.
8. print_list.c      - Displays the result.

Data Structure Used :
Doubly Linked List (Dlist)

Each node contains:
- prev - Pointer to previous node.
- data - Stores one digit.
- next - Pointer to next node.

Objective :
To develop a calculator for very large integers using C and Doubly Linked
Lists while understanding pointers, structures, dynamic memory allocation,
command-line arguments, and modular programming.

--------------------------------------------------------------------------------
*/

#include "apc.h"

// Main function
int main(int argc, char *argv[])
{
    // Declare linked lists for two operands and result
    Dlist *head1 = NULL, *tail1 = NULL;
    Dlist *head2 = NULL, *tail2 = NULL;
    Dlist *headR = NULL, *tailR = NULL;

    // Store the arithmetic operator
    char operator;

    // Check whether correct number of arguments are provided
    if (argc != 4)
    {
        printf("Usage: ./APC.out <operand1> <operator> <operand2>\n");
        return FAILURE;
    }

    // Get the operator from command-line arguments
    operator = argv[2][0];

    // Check whether the operator is valid
    if (operator != '+' && operator != '-' && operator != 'x' &&
        operator != '*' && operator != '/')
    {
        printf("Invalid operator\n");
        return FAILURE;
    }

    // Convert operands into doubly linked lists
    digit_to_list(&head1, &tail1, &head2, &tail2, argv);

    // Check whether both operands are valid
    if (head1 == NULL || head2 == NULL)
    {
        printf("Invalid input\n");
        return FAILURE;
    }

    // Perform the selected arithmetic operation
    switch (operator)
    {
        // Perform addition
        case '+':
            addition(&head1, &tail1, &head2, &tail2, &headR, &tailR);
            break;

        // Perform subtraction
        case '-':
            subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR);
            break;

        // Perform multiplication using x or *
        case 'x':
        case '*':
            multiplication(&head1, &tail1, &head2, &tail2, &headR, &tailR);
            break;

        // Perform division
        case '/':
            division(&head1, &tail1, &head2, &tail2, &headR, &tailR);
            break;
    }

    // Delete the first operand list
    delete_list(&head1, &tail1);

    // Delete the second operand list
    delete_list(&head2, &tail2);

    // Delete the result list
    delete_list(&headR, &tailR);

    // Return successful execution
    return SUCCESS;
}