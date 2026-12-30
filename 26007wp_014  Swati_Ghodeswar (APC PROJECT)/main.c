
/*
--------------------------DOCUMENTATION-----------------------------

NAME            : SWATI MANOJ GHODESWAR
ENROLLMENT_ID   : 26007wp_014
DATE            : 20-10-2026
PROJECT TITLE   : ARBITRARY PRECISION CALCULATOR
---------------------------------------------------------------------
*/


#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include "operation.h"

///Program execution 

int main(int argc, char **argv)
{
    Dlist *head1 = NULL;
    Dlist *tail1 = NULL;
    int i=0, num;
    char digit[2];
//Getting num1
    while(argv[1][i] != '\0')
    {
        digit[0] = argv[1][i];
        digit[1] = '\0';
        num = atoi(digit);
        //function call for insert_last
        head1 = insert_last(head1, tail1, num);
        i++;
    }

//Getting num2
 Dlist *head2 = NULL;
 Dlist *tail2 = NULL;
 Dlist *Rhead = NULL;
 Dlist *Rtail = NULL;
    i=0;
    while(argv[3][i] != '\0')
    {
        digit[0] = argv[3][i];
        digit[1] = '\0';
        num = atoi(digit);
        //function call for insert_last
        head2 = insert_last(head2, tail2, num);
        i++;
    }

      // Find the tails
    tail1 = head1;
    while(tail1 != NULL && tail1->next != NULL)
        tail1 = tail1->next;

    tail2 = head2;
    while(tail2 != NULL && tail2->next != NULL)
        tail2 = tail2->next;
    //function call
    if(strcmp(argv[2] , "+") == 0)
    {
        Rhead = addition_operation(head1, tail1, head2, tail2, Rhead, Rtail);
    }
    else if(strcmp(argv[2] , "-") == 0)
    {
        Rhead = substraction(head1, tail1, head2, tail2, Rhead, Rtail);    
    }
    else if(strcmp(argv[2], "X") == 0 ||  strcmp(argv[2] , "x") == 0)
    {
        Rhead = multiplication(head1, tail1, head2, tail2, Rhead, Rtail);
    }
    else if(strcmp(argv[2] , "/") == 0)
    {
        Rhead = division(head1, tail1,head2, tail2,Rhead,Rtail);
    }
    else
    {
        puts("INVALID");
        return 0;
    }

// Print result
    Dlist *temp = Rhead;
    while(temp != NULL)
    {
        printf("%d", temp->data);
        temp = temp->next;
    }
    printf("\n");   
    return 0;
}

