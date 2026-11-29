#include<stdio.h>
#define MAX 3
int q[MAX],front,rear=-1;
int main()
{
    int ch ,x,i;
    while(1)
    {

        printf("1.insert");
        printf("2.delete");
        printf("3.display");
        printf("4.exit\n");
        scanf("%d",&ch);
        switch(ch)
        {

        case 1:
            if((rear+1)%MAX==front)
            {
                printf("Queue Overflow .\n");
                break;
            }
            printf("Element : ");
            scanf("%d",&x);
            if(front==-1)
                front=0;
            rear=(rear+1)%MAX;
            q[rear]=x;
            break;

        case 2:
            if (front==-1)
            {
                printf("Queue empty .\n");
                break;
            }
            if(front==rear)
            {
                printf("Deleted: %d",q[front]);
                front=-1;
                rear=-1;
            }
            else
                front=(front+1)%MAX;
                break;
        case 3:
            if(front==-1)
            {
                printf("Queue empty\n");
                break;
            }
            i=front;
            while(i!=rear)
            {
                printf("%d",q[i]);
            }
            printf("waiting: ");
            for ( i=front;i<=rear;i++)
            {
                printf("%d",q[i]);
            }
            printf("\n");
            break;
        case 4:
            return 0;
        default:
            printf("Invalid input\n");

        }

    }
}
