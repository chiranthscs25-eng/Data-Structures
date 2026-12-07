#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node *createNode(int value) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (!newNode) {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}

void insertAtEnd(Node **head, int value) {
    Node *newNode = createNode(value);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    Node *current = *head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = newNode;
}

// 1. Delete from the beginning: O(1) time
// Returns 1 on success, 0 if list is empty
int deleteAtStart(Node **head) {
    if (*head == NULL) {
        printf("List is empty; nothing to delete at start.\n");
        return 0;
    }

    Node *temp = *head;
    *head = (*head)->next;
    free(temp);
    return 1;
}

// 2. Delete at a 1-based position (1 = start): O(n) time
// Returns 1 on success, 0 if position is invalid or out of range
int deleteAtPosition(Node **head, int position) {
    if (*head == NULL) {
        printf("List is empty; cannot delete at position %d.\n", position);
        return 0;
    }

    if (position < 1) {
        printf("Invalid position %d (must be >= 1).\n", position);
        return 0;
    }

    if (position == 1) {
        return deleteAtStart(head);
    }

    Node *current = *head;
    for (int i = 1; i < position - 1 && current != NULL; i++) {
        current = current->next;
    }

    // If current is NULL or there is no node at `position` to delete
    if (current == NULL || current->next == NULL) {
        printf("Position %d is out of range.\n", position);
        return 0;
    }

    Node *temp = current->next;
    current->next = temp->next;
    free(temp);
    return 1;
}

// 3. Delete from the end: O(n) time
// Returns 1 on success, 0 if list is empty
int deleteAtEnd(Node **head) {
    if (*head == NULL) {
        printf("List is empty; nothing to delete at end.\n");
        return 0;
    }

    // Single-node list case
    if ((*head)->next == NULL) {
        free(*head);
        *head = NULL;
        return 1;
    }

    Node *current = *head;
    while (current->next->next != NULL) {
        current = current->next;
    }

    free(current->next);
    current->next = NULL;
    return 1;
}

void printList(const Node *head) {
    const Node *current = head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

void freeList(Node **head) {
    Node *current = *head;
    while (current != NULL) {
        Node *next = current->next;
        free(current);
        current = next;
    }
    *head = NULL;
}

int main(void) {
    Node *head = NULL;

    insertAtEnd(&head, 10);
    insertAtEnd(&head, 20);
    insertAtEnd(&head, 30);
    insertAtEnd(&head, 40);
    insertAtEnd(&head, 50);

    printf("Initial list: ");
    printList(head);          // 10 -> 20 -> 30 -> 40 -> 50 -> NULL

    deleteAtStart(&head);
    printf("After deleteAtStart: ");
    printList(head);          // 20 -> 30 -> 40 -> 50 -> NULL

    deleteAtPosition(&head, 2);
    printf("After deleteAtPosition(2): ");
    printList(head);          // 20 -> 40 -> 50 -> NULL

    deleteAtEnd(&head);
    printf("After deleteAtEnd: ");
    printList(head);          // 20 -> 40 -> NULL

    freeList(&head);
    return 0;
}
