#include<stdio.h>
#include<stdlib.h>
struct node{
    int data;
    struct node *next;
};
int main()
{
    struct  node *newnode, *head=NULL, *tail=NULL, *temp;
    int n,i,value;
    printf("Enter the number of elements in the list: ");
    scanf("%d",&n);
    for(i=1;i<=n;i++)
    {
        printf("Enter the value: ");
        scanf("%d",&value);
        newnode=(struct node *)malloc(sizeof(struct node));
        newnode->data=value;
        newnode->next=NULL;

        if(head==NULL)
        {
            head=newnode;
            tail=newnode;

        }
        else{
            tail->next=newnode;
            tail=newnode;
        }
    }
    printf("The linked list is: ");
    temp=head;
    for(i=0;i<n;i+=1)
    {
        printf("% d ",temp->data);
        temp=temp->next;
    }
}
