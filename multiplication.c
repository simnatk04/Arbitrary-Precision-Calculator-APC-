#include <stdio.h>
#include "dll.h"

int compare_size(DLL *head1, DLL *head2);

int mul(DLL *head1, DLL *tail1, DLL *head2, DLL *tail2, DLL **head3, DLL **tail3)
{
    int swap = compare_size(head1, head2);

    DLL *temp1 = NULL,*temp2 = NULL;

    DLL *head4 = NULL, *tail4 = NULL;
    DLL *head5 = NULL, *tail5 = NULL;

    if(swap == 1)
    {
        temp1 = head1;
        head1 = head2;
        head2 = temp1;

        temp2 = tail1;
        tail1 = tail2;
        tail2 = temp2;
    }

    temp1 = tail1;

    int prod, carry, count = 0, t = 0;

    while(tail2 != NULL)
    {
        carry = 0;
        tail1 = temp1;      

        if(count == 0)
        {
            while(tail1 != NULL)
            {
                prod = tail1->data * tail2->data + carry;

                carry = prod / 10;
                prod = prod % 10;

                if(insert_at_first(head3, tail3, prod) == FAILURE)
                    return FAILURE;

                tail1 = tail1->prev;
            }

            if(carry != 0)
            {
                if(insert_at_first(head3, tail3, carry) == FAILURE)
                    return FAILURE;
            }
        }
        else
        {
            while(tail1 != NULL)
            {
                prod = tail1->data * tail2->data + carry;

                carry = prod / 10;
                prod = prod % 10;

                if(insert_at_first(&head4, &tail4, prod) == FAILURE)
                    return FAILURE;

                tail1 = tail1->prev;
            }

            if(carry != 0)
            {
                if(insert_at_first(&head4, &tail4, carry) == FAILURE)
                    return FAILURE;
            }

            while(t > 0)
            {
                if(insert_at_last(&head4, &tail4, 0) == FAILURE)
                    return FAILURE;

                t--;
            }

            if(add(*tail3, tail4, &head5, &tail5) == FAILURE)
                return FAILURE;

            if(delete_list(head3, tail3) == FAILURE)
                return FAILURE;

            temp2 = head5;

            while(temp2 != NULL)
            {
                if(insert_at_last(head3, tail3, temp2->data) == FAILURE)
                    return FAILURE;

                temp2 = temp2->next;
            }

            if(delete_list(&head4, &tail4) == FAILURE)
                return FAILURE;

            if(delete_list(&head5, &tail5) == FAILURE)
                return FAILURE;
        }

        count++;
        t = count;

        tail2 = tail2->prev;
    }

    if(*head3 == *tail3)
        return SUCCESS;

    while((*head3)->data == 0 && (*head3)->next != NULL)
    {
        if(delete_at_first(head3, tail3) == FAILURE)
            return FAILURE;
    }

    return SUCCESS;
}

int compare_size(DLL *head1, DLL *head2)
{
    int size1 = 0, size2 = 0;
    DLL *temp1 = head1;
    DLL *temp2 = head2;

    while(temp1 != NULL)
    {
        size1++;
        temp1 = temp1->next;
    }

    while(temp2 != NULL)
    {
        size2++;
        temp2 = temp2->next;
    }

    temp1 = head1;
    temp2 = head2;

    if(size1 < size2)
        return 1;

    return 0;
}