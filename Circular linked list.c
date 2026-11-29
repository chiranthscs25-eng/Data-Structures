
#include <stdio.h>
#include <stdlib.h>
struct Node {
    int data;
    struct Node* next;
};
struct Node* createList(int value);
void insertAtPosition(struct Node** head_ref, int position, int value);
void deleteByValue(struct Node** head_ref, int value);
void displayList(struct Node* head);
int main() {
    struct Node* head = NULL;
    int choice, val, pos;
    while (1) {
        printf("\n1.Create\n2.Insert Position\n3.Delete\n4.Display\n5.Exit\nEnter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                if (head != NULL) {
                    printf("List already exists\n");
                } else {
                    printf("Enter value: ");
                    scanf("%d", &val);
                    head = createList(val);
                }
                break;
            case 2:
                printf("Enter position: ");
                scanf("%d", &pos);
                printf("Enter value: ");
                scanf("%d", &val);
                insertAtPosition(&head, pos, val);
                break;
            case 3:
                printf("Enter value to delete: ");
                scanf("%d", &val);
                deleteByValue(&head, val);
                break;
            case 4:
                displayList(head);
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}
struct Node* createList(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Allocation failed\n");
        exit(1);
    }
    newNode->data = value;
    newNode->next = newNode;
    return newNode;
}
void insertAtPosition(struct Node** head_ref, int position, int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Allocation failed\n");
        return;
    }
    newNode->data = value;
    if (position == 1) {
        if (*head_ref == NULL) {
            newNode->next = newNode;
            *head_ref = newNode;
            return;
        }
        struct Node* tail = *head_ref;
        while (tail->next != *head_ref) {
            tail = tail->next;
        }
        newNode->next = *head_ref;
        tail->next = newNode;
        *head_ref = newNode;
        return;
    }
    struct Node* temp = *head_ref;
    for (int i = 1; temp != NULL && i < position - 1; i++) {
        temp = temp->next;
        if (temp == *head_ref) {
            printf("Invalid position\n");
            free(newNode);
            return;
        }
    }
    newNode->next = temp->next;
    temp->next = newNode;
}
void deleteByValue(struct Node** head_ref, int value) {
    if (*head_ref == NULL) {
        printf("List is empty\n");
        return;
    }
    struct Node *current = *head_ref, *prev = NULL;
    if (current->data == value) {
        if (current->next == *head_ref) {
            free(current);
            *head_ref = NULL;
            return;
        }
        struct Node* tail = *head_ref;
        while (tail->next != *head_ref) {
            tail = tail->next;
        }
        *head_ref = current->next;
        tail->next = *head_ref;
        free(current);
        return;
    }
    prev = current;
    current = current->next;
    while (current != *head_ref && current->data != value) {
        prev = current;
        current = current->next;
    }
    if (current == *head_ref) {
        printf("Not found\n");
        return;
    }
    prev->next = current->next;
    free(current);
}
void displayList(struct Node* head) {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    struct Node* temp = head;
    printf("Elements: ");
    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != head);
    printf("(head: %d)\n", head->data);
}

