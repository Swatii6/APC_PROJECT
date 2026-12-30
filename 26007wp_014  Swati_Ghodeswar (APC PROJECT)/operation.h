#include<stdio.h>
#include<string.h>
#include<stdlib.h>

//structure
typedef struct Node 
{
    int data;
    struct Node *prev;
    struct Node *next;
}Dlist;

//function prototype
Dlist *insert_last(Dlist *head, Dlist *tail, int gdata);
Dlist *addition_operation(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2,  
                          Dlist *Rhead, Dlist *Rtail);
Dlist *insert_first(Dlist *Rhead, Dlist *Rtail, int gdata);
Dlist *substraction(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2,  
                            Dlist *Rhead, Dlist *Rtail);
Dlist *multiplication(Dlist *head1, Dlist *tail1,Dlist *head2, Dlist *tail2,
                            Dlist *Rhead, Dlist *Rtail);
                            
Dlist *division(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2,
                            Dlist *Rhead, Dlist *Rtail);          
                            
Dlist *find_tail(Dlist *head);
int compare_list(Dlist *head1, Dlist *head2);
Dlist *remove_zeros(Dlist *head);
void free_list(Dlist *head);