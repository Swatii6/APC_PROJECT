#include "operation.h"


//function declaration 
Dlist *insert_last(Dlist *head, Dlist *tail, int gdata)
{
    Dlist *newNode = malloc(sizeof(Dlist));
    if(newNode == NULL)
    {
        puts("Memory Not Allocated In the Heap");
        return head;
    }
    newNode->data = gdata;
    newNode->prev = NULL;
    newNode->next = NULL;
    if(head == NULL)
    {
        head = newNode;
        tail = newNode;
        return head;
    }
    // Find the actual last node
    tail = head;
    while(tail->next != NULL)
        tail = tail->next;

    newNode->prev = tail;
    tail->next = newNode;
    return head;
}

Dlist *addition_operation(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2,  
                            Dlist *Rhead, Dlist *Rtail)
{
    Dlist *temp1 = tail1;
    Dlist *temp2 = tail2;
    int sum=0, carry = 0, res = 0;
    while(temp1 != NULL || temp2 != NULL)
    {
        if(temp1 == NULL)
        {
            sum = temp2->data + carry;
        }
        else if(temp2 == NULL)
        {
            sum = temp1->data + carry;
        }
        else
        {
            sum = temp1->data + temp2->data + carry;
        }
        if(sum > 9)
        {
            carry = sum / 10;
            res = sum % 10;
        }
        else
        {
            carry = 0;
            res = sum;
        }
            Rhead = insert_first(Rhead,Rtail,res);
        if(temp1 != NULL)
            temp1 = temp1->prev;

        if(temp2 != NULL)
            temp2 = temp2->prev;
        }
        if(carry == 1)
        {
            Rhead = insert_first(Rhead,Rtail,carry);
        }
    return Rhead;
}

Dlist *insert_first(Dlist *Rhead, Dlist *Rtail, int gdata)
{
    Dlist *newNode = malloc(sizeof(Dlist));
    if(newNode == NULL)
    {
        return Rhead;
    }
    newNode->data = gdata;
    newNode->prev = NULL;
    newNode->next = NULL;
    if(Rhead == NULL)
    {
        Rhead = newNode;
        Rtail = newNode;
        return Rhead;
    }
    newNode->next = Rhead;
    Rhead->prev = newNode;
    Rhead = newNode;
    return Rhead;
}

Dlist *substraction(Dlist *head1, Dlist *tail1,
                    Dlist *head2, Dlist *tail2,
                    Dlist *Rhead, Dlist *Rtail)
{
    int subs;
    int borrow = 0;

    Dlist *temp1 = tail1;
    Dlist *temp2 = tail2;

    while(temp1 != NULL || temp2 != NULL)
    {
        int num1 = (temp1 != NULL) ? temp1->data : 0;
        int num2 = (temp2 != NULL) ? temp2->data : 0;

        subs = num1 - num2 - borrow;

        if(subs < 0)
        {
            subs = subs + 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        Rhead = insert_first(Rhead, Rtail, subs);

        if(temp1 != NULL)
            temp1 = temp1->prev;

        if(temp2 != NULL)
            temp2 = temp2->prev;
    }

    return Rhead;
}

Dlist *multiplication(Dlist *head1, Dlist *tail1,
                      Dlist *head2, Dlist *tail2,
                      Dlist *Rhead, Dlist *Rtail)
{
    Dlist *temp1;
    Dlist *temp2 = tail2;

    Dlist *R1head = NULL, *R1tail = NULL;
    Dlist *R2head = NULL, *R2tail = NULL;

    int count = 0;
    int res, carry;

    while (temp2 != NULL)
    {
        temp1 = tail1;
        R2head = NULL;
        R2tail = NULL;
        carry = 0;

        // Insert zeros for the shifted position
        for (int i = 0; i < count; i++)
        {
            R2head = insert_first(R2head, R2tail, 0);
        }

        // Multiply one digit by all digits of the first number
        while (temp1 != NULL)
        {
            res = temp2->data * temp1->data + carry;

            carry = res / 10;
            res = res % 10;

            R2head = insert_first(R2head, R2tail, res);

            temp1 = temp1->prev;
        }

        // Insert the remaining carry
        if (carry != 0)
        {
            R2head = insert_first(R2head, R2tail, carry);
        }

        // Find the tail of the partial product
        R2tail = R2head;
        while (R2tail != NULL && R2tail->next != NULL)
        {
            R2tail = R2tail->next;
        }

        // Find the tail of the accumulated result
        R1tail = R1head;
        while (R1tail != NULL && R1tail->next != NULL)
        {
            R1tail = R1tail->next;
        }

        // Add the partial product to the accumulated result
        Rhead = addition_operation(R1head, R1tail,
                                   R2head, R2tail,
                                   NULL, NULL);

        // Store the accumulated result for the next iteration
        R1head = Rhead;

        temp2 = temp2->prev;
        count++;
    }

    return Rhead;
}

Dlist *find_tail(Dlist *head)
{
    while (head != NULL && head->next != NULL)
    {
        head = head->next;
    }
        return head;
}

int compare_list(Dlist *head1, Dlist *head2)
{
    while (head1 != NULL && head1->data == 0 && head1->next != NULL)
        head1 = head1->next;

    while (head2 != NULL && head2->data == 0 && head2->next != NULL)
        head2 = head2->next;

    int len1 = 0, len2 = 0;
    Dlist *temp;

    for (temp = head1; temp != NULL; temp = temp->next)
        len1++;

    for (temp = head2; temp != NULL; temp = temp->next)
        len2++;

    if (len1 > len2)
        return 1;

    if (len1 < len2)
        return -1;

    while (head1 != NULL && head2 != NULL)
    {
        if (head1->data > head2->data)
            return 1;

        if (head1->data < head2->data)
            return -1;

        head1 = head1->next;
        head2 = head2->next;
    }

    return 0;
}

Dlist *remove_zeros(Dlist *head)
{
    while (head != NULL && head->data == 0 && head->next != NULL)
    {
        Dlist *temp = head;
        head = head->next;
        head->prev = NULL;
        free(temp);
    }
    return head;
}

void free_list(Dlist *head)
{
    while (head != NULL)
    {
        Dlist *temp = head;
        head = head->next;
        free(temp);
    }
}

Dlist *division(Dlist *head1, Dlist *tail1,
                Dlist *head2, Dlist *tail2,
                Dlist *Rhead, Dlist *Rtail)
{
    Dlist *temp1 = head1;
    Dlist *rem = NULL;
    int count;

    // Division by zero check
    if (head2 == NULL ||
        (compare_list(head2, head2) == 0 &&
         head2->data == 0))
    {
        printf("Division by zero is not allowed\n");
        return NULL;
    }

    while (temp1 != NULL)
    {
        // Bring down the next digit of the dividend
        rem = insert_last(rem, find_tail(rem), temp1->data);
        rem = remove_zeros(rem);

        count = 0;

        // Repeatedly subtract the divisor
        while (compare_list(rem, head2) >= 0)
        {
            Dlist *remTail = find_tail(rem);

            Dlist *newRem = substraction(
                rem, remTail,
                head2, tail2,
                NULL, NULL
            );

            free_list(rem);
            rem = remove_zeros(newRem);

            count++;
        }

        // Append the quotient digit
        Rhead = insert_last(Rhead, find_tail(Rhead), count);

        temp1 = temp1->next;
    }

    return remove_zeros(Rhead);
}
