#include "apc.h"

static void remove_zeroes(Dlist **h, Dlist **t)
{
    // Remove leading zeroes while more digits are present
    while (*h && (*h)->data == 0 && (*h)->next)
    {
        Dlist *x = *h;
        *h = (*h)->next;
        (*h)->prev = NULL;
        free(x);
    }

    // If list becomes empty, reset tail
    if (!*h)
        *t = NULL;
}

static void subtract_lists(Dlist **ah, Dlist **at, Dlist *bh, Dlist *bt)
{
    // Start subtraction from the last digits
    Dlist *a = *at, *b = bt, *rh = NULL, *rt = NULL;

    int borrow = 0, v;

    // Process all digits of the first number
    while (a)
    {
        // Subtract borrow from current digit
        v = a->data - borrow;

        // Subtract corresponding digit of second number
        if (b)
        {
            v -= b->data;
            b = b->prev;
        }

        // Handle borrow when result is negative
        if (v < 0)
        {
            v += 10;
            borrow = 1;
        }
        else
            borrow = 0;

        // Insert result digit at the beginning
        insert_at_first(&rh, &rt, v);

        // Move to previous digit
        a = a->prev;
    }

    // Delete old first number list
    delete_list(ah, at);

    // Store subtraction result
    *ah = rh;
    *at = rt;

    // Remove leading zeroes
    remove_zeroes(ah, at);
}

int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2,
             Dlist **headR, Dlist **tailR)
{
    // Initialize remainder and temporary pointer
    Dlist *remH = NULL, *remT = NULL, *t = *head1;

    int q;

    // Check whether divisor is zero
    if (is_zero(*head2))
    {
        printf("Division by zero is not possible\n");
        return FAILURE;
    }

    // If dividend is zero, quotient is zero
    if (is_zero(*head1))
    {
        insert_at_last(headR, tailR, 0);
        print_list(*headR);
        return SUCCESS;
    }

    // Process each digit of dividend
    while (t)
    {
        // Add current digit to remainder
        insert_at_last(&remH, &remT, t->data);

        // Remove leading zeroes from remainder
        remove_zeroes(&remH, &remT);

        // Initialize quotient digit
        q = 0;

        // Subtract divisor repeatedly until remainder is smaller
        while (compare_list(remH, *head2) >= 0)
        {
            subtract_lists(&remH, &remT, *head2, *tail2);
            q++;
        }

        // Store quotient digit
        insert_at_last(headR, tailR, q);

        // Move to next dividend digit
        t = t->next;
    }

    // Remove leading zeroes from quotient
    remove_zeroes(headR, tailR);

    // If quotient is empty, store zero
    if (!*headR)
        insert_at_last(headR, tailR, 0);

    // Print negative sign for different signs
    if (sign1 != sign2 && !is_zero(*headR))
        printf("-");

    // Print final quotient
    print_list(*headR);

    // Delete temporary remainder list
    delete_list(&remH, &remT);

    return SUCCESS;
}