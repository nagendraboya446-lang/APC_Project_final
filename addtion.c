#include "apc.h"

int sign1 = 1;
int sign2 = 1;

// Insert a new node at the beginning
void insert_at_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));

    // Check memory allocation
    if (new == NULL) return;

    new->data = data;
    new->prev = NULL;
    new->next = *head;

    // If list is empty, new node becomes head and tail
    if (*head == NULL)
        *head = *tail = new;
    else
    {
        (*head)->prev = new;
        *head = new;
    }
}

// Insert a new node at the end
void insert_at_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));

    // Check memory allocation
    if (new == NULL) return;

    new->data = data;
    new->next = NULL;
    new->prev = *tail;

    // If list is empty, new node becomes head and tail
    if (*tail == NULL)
        *head = *tail = new;
    else
    {
        (*tail)->next = new;
        *tail = new;
    }
}

// Delete all nodes from the list
void delete_list(Dlist **head, Dlist **tail)
{
    Dlist *temp;

    // Traverse and free every node
    while (*head != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }

    // Reset tail after deleting the list
    *tail = NULL;
}

// Check whether the list contains only zero
int is_zero(Dlist *head)
{
    // Empty list is considered zero
    if (head == NULL) return 1;

    // Check every digit
    while (head)
    {
        if (head->data != 0)
            return 0;

        head = head->next;
    }

    return 1;
}

// Remove leading zeroes from the list
static void remove_leading_zeros(Dlist **head, Dlist **tail)
{
    Dlist *temp;

    // Remove zero nodes while more digits are available
    while (*head && (*head)->data == 0 && (*head)->next)
    {
        temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }

    // Reset tail if list becomes empty
    if (*head == NULL)
        *tail = NULL;
}

// Convert input numbers into doubly linked lists
void digit_to_list(Dlist **head1, Dlist **tail1,
                   Dlist **head2, Dlist **tail2, char *argv[])
{
    int i;
    char *num1 = argv[1];
    char *num2 = argv[3];

    // Initialize both signs as positive
    sign1 = sign2 = 1;

    // Check and remove sign from first number
    if (num1[0] == '+' || num1[0] == '-')
    {
        if (num1[0] == '-')
            sign1 = -1;

        num1++;
    }

    // Check and remove sign from second number
    if (num2[0] == '+' || num2[0] == '-')
    {
        if (num2[0] == '-')
            sign2 = -1;

        num2++;
    }

    // Check for empty numbers
    if (*num1 == '\0' || *num2 == '\0')
        return;

    // Validate first number
    for (i = 0; num1[i]; i++)
        if (!isdigit((unsigned char)num1[i]))
            return;

    // Validate second number
    for (i = 0; num2[i]; i++)
        if (!isdigit((unsigned char)num2[i]))
            return;

    // Store first number digit by digit
    for (i = 0; num1[i]; i++)
        insert_at_last(head1, tail1, num1[i] - '0');

    // Store second number digit by digit
    for (i = 0; num2[i]; i++)
        insert_at_last(head2, tail2, num2[i] - '0');

    // Remove unnecessary leading zeroes
    remove_leading_zeros(head1, tail1);
    remove_leading_zeros(head2, tail2);

    // Zero should always have positive sign
    if (is_zero(*head1))
        sign1 = 1;

    if (is_zero(*head2))
        sign2 = 1;
}

// Compare two numbers stored in linked lists
int compare_list(Dlist *head1, Dlist *head2)
{
    int c1 = 0, c2 = 0;
    Dlist *t = head1;

    // Count digits in first number
    while (t)
    {
        c1++;
        t = t->next;
    }

    t = head2;

    // Count digits in second number
    while (t)
    {
        c2++;
        t = t->next;
    }

    // Compare number of digits
    if (c1 > c2) return 1;
    if (c1 < c2) return -1;

    // Compare digits when both numbers have same length
    while (head1 && head2)
    {
        if (head1->data > head2->data)
            return 1;

        if (head1->data < head2->data)
            return -1;

        head1 = head1->next;
        head2 = head2->next;
    }

    // Both numbers are equal
    return 0;
}

// Add the magnitudes of two numbers
static void add_magnitude(Dlist *a, Dlist *b, Dlist **r, Dlist **rt)
{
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

        // Store result digit at beginning
        insert_at_first(r, rt, sum % 10);

        // Calculate carry
        carry = sum / 10;
    }
}

// Subtract the smaller magnitude from the larger magnitude
static void subtract_magnitude(Dlist *big, Dlist *small,
                               Dlist **r, Dlist **rt)
{
    int borrow = 0, value;

    // Subtract digits from right to left
    while (big)
    {
        value = big->data - borrow;

        // Subtract corresponding digit from smaller number
        if (small)
        {
            value -= small->data;
            small = small->prev;
        }

        // Handle borrow
        if (value < 0)
        {
            value += 10;
            borrow = 1;
        }
        else
            borrow = 0;

        // Store result digit at beginning
        insert_at_first(r, rt, value);

        big = big->prev;
    }

    // Remove leading zeroes from result
    remove_leading_zeros(r, rt);
}

// Perform addition considering signs
int addition(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headR, Dlist **tailR)
{
    int cmp;

    // If both numbers have the same sign, add their magnitudes
    if (sign1 == sign2)
    {
        add_magnitude(*tail1, *tail2, headR, tailR);

        // Print negative sign for negative result
        if (sign1 < 0 && !is_zero(*headR))
            printf("-");
    }
    else
    {
        // Compare magnitudes when signs are different
        cmp = compare_list(*head1, *head2);

        // Equal magnitudes give zero
        if (cmp == 0)
            insert_at_last(headR, tailR, 0);

        // First number has greater magnitude
        else if (cmp > 0)
        {
            subtract_magnitude(*tail1, *tail2, headR, tailR);

            // Result sign is same as first number
            if (sign1 < 0 && !is_zero(*headR))
                printf("-");
        }

        // Second number has greater magnitude
        else
        {
            subtract_magnitude(*tail2, *tail1, headR, tailR);

            // Result sign is same as second number
            if (sign2 < 0 && !is_zero(*headR))
                printf("-");
        }
    }

    // Print final result
    print_list(*headR);

    return SUCCESS;
}

// Print the number stored in the linked list
void print_list(Dlist *head)
{
    // Print zero for an empty list
    if (!head)
    {
        printf("0\n");
        return;
    }

    // Print each digit
    while (head)
    {
        printf("%d", head->data);
        head = head->next;
    }

    printf("\n");
}