#include "apc.h"

// Subtract the smaller magnitude from the larger magnitude
static void sub_mag(Dlist *big, Dlist *small, Dlist **r, Dlist **rt)
{
    int borrow = 0, v;

    // Subtract digits from right to left
    while (big)
    {
        v = big->data - borrow;

        // Subtract corresponding digit of smaller number
        if (small)
        {
            v -= small->data;
            small = small->prev;
        }

        // Handle borrow
        if (v < 0)
        {
            v += 10;
            borrow = 1;
        }
        else
            borrow = 0;

        // Store result digit at the beginning
        insert_at_first(r, rt, v);

        // Move to previous digit
        big = big->prev;
    }

    // Remove leading zeroes from the result
    while (*r && (*r)->data == 0 && (*r)->next)
    {
        Dlist *t = *r;
        *r = (*r)->next;
        (*r)->prev = NULL;
        free(t);
    }
}

// Perform subtraction of two large numbers
int subtraction(Dlist **head1, Dlist **tail1,
                Dlist **head2, Dlist **tail2,
                Dlist **headR, Dlist **tailR)
{
    // Compare magnitudes of both numbers
    int cmp = compare_list(*head1, *head2);

    // If signs are different, perform magnitude addition
    if (sign1 != sign2)
    {
        Dlist *a = *tail1;
        Dlist *b = *tail2;

        int carry = 0, sum;

        // Add digits from right to left
        while (a || b || carry)
        {
            sum = carry;

            // Add digit from first number
            if (a)
            {
                sum += a->data;
                a = a->prev;
            }

            // Add digit from second number
            if (b)
            {
                sum += b->data;
                b = b->prev;
            }

            // Store result digit at the beginning
            insert_at_first(headR, tailR, sum % 10);

            // Calculate carry
            carry = sum / 10;
        }

        // Result is negative when first number is negative
        if (sign1 < 0 && !is_zero(*headR))
            printf("-");

        // Print result
        print_list(*headR);

        return SUCCESS;
    }

    // If both magnitudes are equal, result is zero
    if (cmp == 0)
        insert_at_last(headR, tailR, 0);

    // First number has greater magnitude
    else if (cmp > 0)
    {
        sub_mag(*tail1, *tail2, headR, tailR);

        // Result has the sign of the first number
        if (sign1 < 0 && !is_zero(*headR))
            printf("-");
    }

    // Second number has greater magnitude
    else
    {
        sub_mag(*tail2, *tail1, headR, tailR);

        // Result is negative when first number is positive
        if (sign1 > 0 && !is_zero(*headR))
            printf("-");

        // -A - -B = B-A, positive when B>A
    }

    // Print final result
    print_list(*headR);

    return SUCCESS;
}