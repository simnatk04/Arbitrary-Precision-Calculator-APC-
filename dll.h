#ifndef DLL_H
#define DLL_H

#include <stdio.h>
#include <stdlib.h>

#define SUCCESS 0
#define FAILURE -1

typedef struct Node
{
    int data;
    struct Node *prev;
    struct Node *next;
}DLL;

void print_list(DLL *head);
int insert_at_first(DLL **head3, DLL **tail3, int data);
int insert_at_last(DLL **head, DLL **tail, int data);
int delete_at_first(DLL **head, DLL **tail);
int delete_list(DLL **head, DLL **tail);
int compare(DLL *head1, DLL *head2);
int add(DLL *tail1, DLL *tail2, DLL **head3, DLL **tail3);
int sub(DLL *head1, DLL *tail1, DLL *head2, DLL *tail2, DLL **head3, DLL **tail3, int *sign);
int mul(DLL *head1, DLL *tail1, DLL *head2, DLL *tail2, DLL **head3, DLL **tail3);
int division(DLL *head1, DLL *tail1, DLL *head2, DLL *tail2, DLL **head3, DLL **tail3);

#endif