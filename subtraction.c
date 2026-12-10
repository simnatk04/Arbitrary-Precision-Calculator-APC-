#include <stdio.h>
#include "dll.h"

int compare(DLL *head1, DLL *head2);

int sub(DLL *head1, DLL *tail1, DLL *head2, DLL *tail2, DLL **head3, DLL **tail3, int *sign)
{
    int swap = compare(head1, head2);
    *sign = swap;

    if(swap == 0)
    {
        if(insert_at_first(head3, tail3, 0) == FAILURE)
            return FAILURE;

        return SUCCESS;
    }

    DLL *temp1 = head1;
    DLL *temp2 = head2;

    if(swap == -1)
    {
        temp1 = head1;
        head1 = head2;
        head2 = temp1;
        temp2 = tail1;
        tail1 = tail2;
        tail2 = temp2;
    }

    int sub;
    temp1 = tail1;

    while(tail2 != NULL)
    {
        if(tail1->data < tail2->data)
        {
            sub = (tail1->data + 10) - tail2->data;
            temp1 = tail1->prev;

            while(temp1 != NULL && temp1->data == 0)
            {
                temp1->data = 9;
                temp1 = temp1->prev;
            }

            if(temp1 != NULL)
            temp1->data--;

            temp1 = tail1;
        }

        else
        {
            sub = tail1->data - tail2->data;
        }

        if(insert_at_first(head3, tail3, sub) == FAILURE)
            return FAILURE;

        tail1 = tail1->prev;
        tail2 = tail2->prev;
    }

    while(tail1 != NULL)
    {
        sub = tail1->data;

        if(insert_at_first(head3, tail3, sub) == FAILURE)
            return FAILURE;

        tail1 = tail1->prev;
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

