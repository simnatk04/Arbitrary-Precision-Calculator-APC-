#include <stdio.h>
#include "dll.h"

void print_list(DLL *head)
{
	if (head == NULL)
	{
		printf("List is empty.\n");
	}
	else
	{
	    while (head)		
	    {
		    printf("%d ", head -> data);

		    head = head -> next;
	    }
    }

    printf("\n");
}

int insert_at_first(DLL **head3, DLL **tail3, int data)
{
    DLL *new = malloc(sizeof(DLL));

    if(new == NULL)
        return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = NULL;

    if(*head3 == NULL)
    {
        *head3 = new;
        *tail3 = new;

        return SUCCESS;
    }

    new->next = *head3;
    (*head3)->prev = new;
    *head3 = new;

    return SUCCESS;
}

int insert_at_last(DLL **head, DLL **tail, int data)
{
    DLL  *new = malloc(sizeof(DLL)); 
    
    if(new == NULL) //Checking memory allocation is success
        return FAILURE;
        
    new->data = data;
    new->prev = NULL;
    new->next = NULL;
    
    if(*head == NULL) 
    {
        *head = new;
        *tail = new;
        return SUCCESS;
    }
    
    (*tail)->next = new;
    new->prev = *tail;
    *tail = new;
   
    return SUCCESS;
}


int delete_at_first(DLL **head, DLL **tail)
{
    if(*head == NULL) 
        return FAILURE;
        
    DLL *temp = *head;
    
    if(*tail == *head)
    {
        *head = NULL;
        *tail = NULL;
        free(temp);
        return SUCCESS;
    }
    
    *head = (*head)->next;
    (*head)->prev = NULL;
    free(temp);
    
    return SUCCESS;
}

int delete_list(DLL **head, DLL **tail)
{
    if(*head == NULL)
        return FAILURE;
      
    DLL *temp = *head;
    
    while(temp!=NULL)
    {
        *head = (*head)->next;
        free(temp);
        temp = *head;
    }
    
    *tail = NULL;
    
    return SUCCESS;
}

int compare(DLL *head1, DLL *head2)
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

    if(size1 > size2)
        return 1;

    if(size1 < size2)
        return -1;

    temp1 = head1;
    temp2 = head2;

    while(temp1 != NULL && temp2 != NULL)
    {
        if(temp1->data > temp2->data)
            return 1;

        if(temp1->data < temp2->data)
            return -1;

        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    return 0;
}




