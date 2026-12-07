#include<stdio.h>
#include<stdlib.h>


struct Node
{
    int data;
    struct Node *left,*right;
};

struct Node *createNode(int value)
{
    struct Node *newnode=(struct Node *)malloc(sizeof(struct Node));
    newnode->data=value;
    newnode->left=newnode->right=NULL;
    return newnode;
};
struct Node *insert(struct Node *root,int value)
{
    if(root==NULL)
    {
        return createNode(value);
    }
    if(value<root->data)
    {
        root->left=insert(root->left,value);

    }
    else if(value>root->data)
    {
        root->right=insert(root->right,value);

    }
    else
    {
        printf("Duplicated element %d not added",root->data);
    }
    return root;

};
void inorder(struct Node *root)
{
    if(root!=NULL)
    {
        inorder(root->left);
        printf(" %d ",root->data);
        inorder(root->right);
    }

}
void preorder(struct Node *root)
{
    if(root!=NULL)
    {
        printf(" %d ",root->data);
        preorder(root->left);
        preorder(root->right);
    }

}
void postorder(struct Node *root)
{
    if(root!=NULL)
    {
        postorder(root->left);
        postorder(root->right);
        printf(" %d ",root->data);
    }
}
void display(struct Node *root,int level)
{
    if(root==NULL)
    {
        return ;
    }
    display(root->right,level+1);
    for(int i=0;i<level;i++)
    {
        printf(" ");
    }
    printf(" %d ",root->data);
    display(root->left,level+1);
}
int main()
{
    struct Node *root=NULL;
    int choice,n,i,value;
    while(1)
    {
        printf("\n----Binary search Tree----\n");
        printf("1.Creation of node: \n");
        printf("2.Inorder traversal\n");
        printf("3.Preorder traversal\n");
        printf("4.Postorder traversal\n");
        printf("5.Display\n");
        printf("6.Exit\n");
        printf("Enter your choice: ");
        scanf("%d",&choice);
        switch(choice)
        {
        case 1:
            printf("Enter the number of elements : ");
            scanf("%d",&n);
            for(int i=0;i<n;i++)
            {
                printf("Enter element %d : ",i+1);
                scanf("%d",&value);
                root=insert(root,value);
            }
            printf("Binary Search Tree creation successful\n");
            break;
        case 2:
            if(root==NULL)
            {
                printf("Tree is empty\n");
            }
            else
            {
                inorder(root);
            }
            break;
        case 3:
            if(root==NULL)
            {
                printf("Tree is empty\n");

            }
            else
            {
                preorder(root);
            }
            break;
        case 4:
            if(root==NULL)
            {
                printf("Tree is empty\n");

            }
            else
            {
                postorder(root);
            }
            break;
        case 5:
            if(root==NULL)
            {
                printf("Tree is empty\n");
            }
            else
            {
                printf("The tree (flipped 90 degrees): \n");
                display(root,0);
            }
            break;
        case 6:
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    }
}
