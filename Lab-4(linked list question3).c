#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

// Allocate a new node with the given value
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

// 1. Insert at the beginning: O(1) time
void insertAtStart(Node **head, int value) {
    Node *newNode = createNode(value);
    newNode->next = *head;
    *head = newNode;
}

// 2. Insert at a 1-based position (1 = start): O(n) time
// Returns 1 on success, 0 if position is out of range
int insertAtPosition(Node **head, int value, int position) {
    if (position < 1) {
        printf("Invalid position %d (must be >= 1).\n", position);
        return 0;
    }

    if (position == 1) {
        insertAtStart(head, value);
        return 1;
    }

    Node *current = *head;
    for (int i = 1; i < position - 1 && current != NULL; i++) {
        current = current->next;
    }

    if (current == NULL) {
        printf("Position %d is out of range.\n", position);
        return 0;
    }

    Node *newNode = createNode(value);
    newNode->next = current->next;
    current->next = newNode;
    return 1;
}

// 3. Insert at the end: O(n) time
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

    insertAtEnd(&head, 10);        // 10 -> NULL
    insertAtEnd(&head, 30);        // 10 -> 30 -> NULL
    insertAtStart(&head, 5);       // 5 -> 10 -> 30 -> NULL
    insertAtPosition(&head, 20, 3);// 5 -> 10 -> 20 -> 30 -> NULL
    insertAtPosition(&head, 40, 5);// 5 -> 10 -> 20 -> 30 -> 40 -> NULL

    printf("Final list: ");
    printList(head);

    freeList(&head);
    return 0;
}
