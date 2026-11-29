#include<stdio.h>
#include<stdlib.h>
struct Node
{
    int data;
    struct Node *next;
    struct Node *prev;
};
struct Node * createdoublylinkedlist(int n)
{
    struct Node *newnode,*head,*temp,*tail;
    int i;

    head=NULL;
    tail=NULL;
    for(i=0;i<n;i++)
    {
        newnode=(struct Node* )malloc(sizeof(struct Node));
        printf("Enter the data of the new node: ");
        scanf("%d",&newnode->data);
        newnode->next=NULL;
        newnode->prev=NULL;
        if(head==NULL)
        {
            head=newnode;
            tail=newnode;

        }
        else
        {
            tail->next=newnode;
            newnode->prev=tail;
            tail=newnode;

        }
    }

        return head;
}
void displaybackward(struct Node* head)
{

    struct Node * temp;
    temp=head;
    printf("null<->");
    while(temp->next!=NULL)
    {
        temp=temp->next;

    }
    while(temp!=NULL)
    {
        printf("%d<->",temp->data);
        temp=temp->prev;
    }
    printf("NULL\n");
}
void displayforward(struct Node* head)
{
    struct Node * temp;
    temp=head;
    printf("null<->");
    while(temp!=NULL) // Make sure there is NO semicolon here!
    {
        printf("%d<->",temp->data);
        temp=temp->next;
    }
    printf("NULL\n");
}

int main()
{

    int n;
    printf("Enter the number of nodes: ");
    scanf("%d",&n);
    struct Node * head =createdoublylinkedlist(n);
    displayforward(head);
    displaybackward(head);
    return 0;
}
