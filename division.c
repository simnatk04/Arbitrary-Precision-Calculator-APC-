#include <stdio.h>
#include "dll.h"

#include <stdio.h>
#include "dll.h"

int compare(DLL *head1, DLL *head2);

int division(DLL *head1, DLL *tail1, DLL *head2, DLL *tail2, DLL **head3, DLL **tail3)
{
    DLL *head4 = NULL, *tail4 = NULL;
    DLL *head5 = NULL, *tail5 = NULL;
    DLL *temp1 = head1;
    DLL *temp = NULL;

    int count = 0, sign = 0;

    if(head2 == NULL || (head2->data == 0 && head2->next == NULL))
    {
        printf("Division by zero is not possible.\n");
        return FAILURE;
    }

    if(compare(head1, head2) == -1)
    {
        if(insert_at_last(head3, tail3, 0) == FAILURE)
            return FAILURE;

        return SUCCESS;
    }

    if(compare(head1, head2) == 0)
    {
        if(insert_at_last(head3, tail3, 1) == FAILURE)
            return FAILURE;

        return SUCCESS;
    }

    while(temp1 != NULL)
    {
        if(insert_at_last(&head4, &tail4, temp1->data) == FAILURE)
            return FAILURE;

        while(head4 != NULL && head4->data == 0 && head4->next != NULL)
        {
            if(delete_at_first(&head4, &tail4) == FAILURE)
                return FAILURE;
        }

        count = 0;

        while(compare(head4, head2) >= 0)
        {
            sign = 0;

            if(sub(head4, tail4, head2, tail2, &head5, &tail5, &sign) == FAILURE)
                return FAILURE;

            if(delete_list(&head4, &tail4) == FAILURE)
                return FAILURE;

            temp = head5;

            while(temp != NULL)
            {
                if(insert_at_last(&head4, &tail4, temp->data) == FAILURE)
                    return FAILURE;

                temp = temp->next;
            }

            if(delete_list(&head5, &tail5) == FAILURE)
                return FAILURE;

            count++;
        }

        if(insert_at_last(head3, tail3, count) == FAILURE)
            return FAILURE;

        temp1 = temp1->next;
    }

    while(*head3 != NULL && (*head3)->data == 0 && (*head3)->next != NULL)
    {
        if(delete_at_first(head3, tail3) == FAILURE)
            return FAILURE;
    }

    if(delete_list(&head4, &tail4) == FAILURE)
        return FAILURE;

    return SUCCESS;
}


