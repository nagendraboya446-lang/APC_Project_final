#include "apc.h"

// Remove leading zeroes from the result
static void remove_zeroes(Dlist **h, Dlist **t)
{
    // Continue removing zero nodes while more digits are present
    while (*h && (*h)->data == 0 && (*h)->next)
    {
        Dlist *x = *h;
        *h = (*h)->next;
        (*h)->prev = NULL;
        free(x);
    }

    // Reset tail if list becomes empty
    if (!*h)
        *t = NULL;
}

// Perform multiplication of two large numbers
int multiplication(Dlist **head1, Dlist **tail1,
                   Dlist **head2, Dlist **tail2,
                   Dlist **headR, Dlist **tailR)
{
    int n = 0, m = 0, i, j;

    // Count digits in the first number
    Dlist *t = *head1;
    while (t)
    {
        n++;
        t = t->next;
    }

    // Count digits in the second number
    t = *head2;
    while (t)
    {
        m++;
        t = t->next;
    }

    // If either number is zero, result is zero
    if (is_zero(*head1) || is_zero(*head2))
    {
        insert_at_last(headR, tailR, 0);
        print_list(*headR);
        return SUCCESS;
    }

    // Allocate arrays for the two numbers and result
    int *a = calloc(n, sizeof(int));
    int *b = calloc(m, sizeof(int));
    int *r = calloc(n + m, sizeof(int));

    // Check whether memory allocation was successful
    if (!a || !b || !r)
    {
        free(a);
        free(b);
        free(r);
        return FAILURE;
    }

    // Copy first number digits into array a
    t = *head1;
    for (i = 0; i < n; i++)
    {
        a[i] = t->data;
        t = t->next;
    }

    // Copy second number digits into array b
    t = *head2;
    for (i = 0; i < m; i++)
    {
        b[i] = t->data;
        t = t->next;
    }

    // Multiply each digit of the two numbers
    for (i = n - 1; i >= 0; i--)
        for (j = m - 1; j >= 0; j--)
            r[i + j + 1] += a[i] * b[j];

    // Handle carry values from right to left
    for (i = n + m - 1; i > 0; i--)
    {
        r[i - 1] += r[i] / 10;
        r[i] %= 10;
    }

    // Store the result digits in the linked list
    for (i = 0; i < n + m; i++)
        insert_at_last(headR, tailR, r[i]);

    // Remove leading zeroes from the result
    remove_zeroes(headR, tailR);

    // Print negative sign when the input signs are different
    if (sign1 != sign2 && !is_zero(*headR))
        printf("-");

    // Print the multiplication result
    print_list(*headR);

    // Free dynamically allocated arrays
    free(a);
    free(b);
    free(r);

    return SUCCESS;
}