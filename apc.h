#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SUCCESS 0
#define FAILURE -1

// Structure for doubly linked list
typedef struct node
{
    struct node *prev;
    int data;
    struct node *next;
} Dlist;

// Store signs of the two input numbers
extern int sign1;
extern int sign2;

// Convert input numbers into doubly linked lists
void digit_to_list(Dlist **head1, Dlist **tail1,
                   Dlist **head2, Dlist **tail2, char *argv[]);

// Perform addition of two numbers
int addition(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headR, Dlist **tailR);

// Perform subtraction of two numbers
int subtraction(Dlist **head1, Dlist **tail1,
                Dlist **head2, Dlist **tail2,
                Dlist **headR, Dlist **tailR);

// Perform multiplication of two numbers
int multiplication(Dlist **head1, Dlist **tail1,
                   Dlist **head2, Dlist **tail2,
                   Dlist **headR, Dlist **tailR);

// Perform division of two numbers
int division(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headR, Dlist **tailR);

// Print the linked list
void print_list(Dlist *head);

// Compare two linked lists
int compare_list(Dlist *head1, Dlist *head2);

// Check whether the number is zero
int is_zero(Dlist *head);

// Insert a node at the beginning
void insert_at_first(Dlist **head, Dlist **tail, int data);

// Insert a node at the end
void insert_at_last(Dlist **head, Dlist **tail, int data);

// Delete the complete linked list
void delete_list(Dlist **head, Dlist **tail);

#endif