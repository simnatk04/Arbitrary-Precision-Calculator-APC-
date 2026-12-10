#include <stdio.h>
#include "dll.h"


int add(DLL *tail1, DLL *tail2, DLL **head3, DLL **tail3)
{
    int sum = 0, carry = 0;

    while(tail1 != NULL && tail2 != NULL)
    {
        sum = tail1->data + tail2->data + carry;
        carry = sum/10;
        sum = sum%10;

        if(insert_at_first(head3, tail3, sum) == FAILURE)
            return FAILURE;

        tail1 = tail1->prev;
        tail2 = tail2->prev;
    }

    if(tail1 != NULL)
    {
        while(tail1 != NULL)
        {
            sum = tail1->data + carry;
            carry = sum/10;
            sum = sum%10;

            if(insert_at_first(head3, tail3, sum) == FAILURE)
                return FAILURE;
            tail1 = tail1->prev;
        }
    }

    else if(tail2 != NULL)
    {
        while(tail2 != NULL)
        {
            sum = tail2->data + carry;
            carry = sum/10;
            sum = sum%10;

        if(insert_at_first(head3, tail3, sum) == FAILURE)
            return FAILURE;

        tail2 = tail2->prev;
       }
    }

    if(carry)
    {
        if(insert_at_first(head3, tail3, carry) == FAILURE)
            return FAILURE;
    }
    
    return SUCCESS;
}

