#include<stdio.h>
#include<stdlib.h>
struct node
{
    int data;
    struct node *next;
};
int main()
{
    struct node *newnode ;
    newnode=(struct node *)malloc(sizeof(struct node));
    if(newnode==NULL)
    {

        printf("Memory not allocated.\n");
        return 1;
    }
    newnode->data=50;
    newnode->next=NULL;

    printf("data of the node is: %d \n",newnode->data);
    if(newnode->next==NULL)
    {
        printf("The next of the data is: %d",newnode->next);
    }
}
