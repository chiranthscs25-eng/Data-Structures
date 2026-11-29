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
            if(rear==MAX-1)
            {
                printf("Queue Overflow .\n");
                break;
            }
            printf("Element : ");
            scanf("%d",&x);
            q[++rear]=x;
            break;

        case 2:
            if (front>rear)
            {
                printf("Queue empty\n");
                break;
            }
            printf("Deleted:%d\n",q[front++]);
            break;
        case 3:
            if(front>rear)
            {
                printf("Queue empty\n");
                break;

            }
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
