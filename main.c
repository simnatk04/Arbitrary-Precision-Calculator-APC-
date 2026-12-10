#include <stdio.h>
#include "dll.h"

int my_atoi(char ch);
int check_number(char *argv);
int check_zero(DLL *head3);
int insert_at_last(DLL **head, DLL **tail, int data);
void print_list(DLL *head);

int main(int argc, char *argv[])
{
    if(argc != 4)
    {
        printf("Number of arguments must be 4.\n");
        return FAILURE;
    }

    DLL *head1 = NULL;
    DLL *tail1 = NULL;
    DLL *head2 = NULL;
    DLL *tail2 = NULL;
    DLL *head3 = NULL;
    DLL *tail3 = NULL;

    int i = 0, sign = 0;

    int sign1 = check_number(argv[1]);
    int sign2 = check_number(argv[3]);
    int sign3 = 1;  

    if(sign1 == -2 || sign2 == -2)
    {
        printf("Invalid operand.\n");
        return FAILURE;
    }

    if(argv[1][0] == '-' || argv[1][0] == '+')
        i = 1;
    else
        i = 0;

    while(argv[1][i] != '\0')
    {
        int n1 = my_atoi(argv[1][i]);
        
        if(insert_at_last(&head1, &tail1, n1) == FAILURE)
        {
            printf("Insertion failed.\n");
            return FAILURE;
        }
        i++;
    }

    while(head1->data == 0 && head1->next != NULL)
    {
        if(delete_at_first(&head1, &tail1) == FAILURE)
            return FAILURE;
    }


    if(argv[3][0] == '-' || argv[3][0] == '+')
        i = 1;
    else
        i = 0;

    while(argv[3][i] != '\0')
    {
        int n2 = my_atoi(argv[3][i]);
        
        if(insert_at_last(&head2, &tail2, n2) == FAILURE)
        {
            printf("Insertion failed.\n");
            return FAILURE;
        }
        i++;
    }

    while(head2->data == 0 && head2->next != NULL)
    {
        if(delete_at_first(&head2, &tail2) == FAILURE)
            return FAILURE;
    }

    char op = argv[2][0];

    switch(op)
    {
        case '+':
        case '-':
        {
            int sign3 = sign2;
            int result_sign = 1;
            int sub_sign = 1;

        if(op == '-')
            sign3 = -sign2;

        if(sign1 == sign3)
        {
            if(add(tail1, tail2, &head3, &tail3) == FAILURE)
            {
                printf("Addition failed.\n");
                return FAILURE;
            }

            result_sign = sign1;
        }
        else
        {
            if(sub(head1, tail1, head2, tail2, &head3, &tail3, &sub_sign) == FAILURE)
            {
                printf("Subtraction failed.\n");
                return FAILURE;
            }

            result_sign = sign1 * sub_sign;
        }

        if(result_sign == -1 && check_zero(head3))
            printf("-");

        print_list(head3);
        break;
    }
        case '*':
        case 'x':
        {
            int result_sign = sign1 * sign2;

            if(mul(head1, tail1, head2, tail2, &head3, &tail3)==FAILURE)
                return FAILURE;

            if(result_sign == -1 && check_zero(head3))
                printf("-");
            
            print_list(head3);

            break;
        }

        case '/':
        {
            int result_sign = sign1 * sign2;

            if(division(head1, tail1, head2, tail2, &head3, &tail3)==FAILURE)
                return FAILURE;

            if(result_sign == -1 && check_zero(head3))
                printf("-");
            
            print_list(head3);

            break;
        }

        default:
        printf("Invalid operator.\n");
        break;
    }
    
    return SUCCESS;
}

int my_atoi(char ch)
{
    return (ch - 48);
}

int check_number(char *argv)
{
    int i = 0;

    if(argv[i] == '\0')
        return -2;

    if(argv[0] == '-' || argv[0] == '+')
        i = 1;

    if(argv[i] == '\0')
        return -2;

    while(argv[i] != '\0')
    {
        if(argv[i] < '0' || argv[i] > '9')
            return -2;

        i++;
    }


    if(argv[0] == '-')
     return -1;

    return 1;
}

int check_zero(DLL *head3)
{
    if(head3 != NULL && ((head3->data == 0) && (head3->next == NULL)))
        return 0;

    return 1;
}

