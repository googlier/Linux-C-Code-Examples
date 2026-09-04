#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
    int *next;
} Node;

Node* createNode(int value) {
    Node *node = (Node*)malloc(sizeof(Node));
    node->value = value;
    node->next = NULL;
    return node;
}

void addNode(Node **head, int value) {
    Node *newNode = createNode(value);
    if (*head == NULL) {
        *head = newNode;
    } else {
        Node *temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

Node* mergeSort(Node *head) {
    if (head == NULL || head->next == NULL) {
        return head;
    }

    Node *slow = head;
    Node *fast = head->next;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }

    Node *secondHalf = slow->next;
    slow->next = NULL;

    Node *firstHalf = mergeSort(head);
    Node *secondHalfSorted = mergeSort(secondHalf);

    return merge(firstHalf, secondHalfSorted);
}

Node* merge(Node *firstHalf, Node *secondHalf) {
    Node *merged = NULL;

    if (firstHalf == NULL) {
        return secondHalf;
    }
    if (secondHalf == NULL) {
        return firstHalf;
    }

    if (firstHalf->value <= secondHalf->value) {
        merged = firstHalf;
        merged->next = merge(firstHalf->next, secondHalf);
    } else {
        merged = secondHalf;
        merged->next = merge(firstHalf, secondHalf->next);
    }

    return merged;
}

void printList(Node *head) {
    Node *temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->value);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(NULL));

    Node *head = NULL;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        addNode(&head, rand() % 100);
    }

    printf("Original list:\n");
    printList(head);

    head = mergeSort(head);

    printf("Sorted list:\n");
    printList(head);

    return 0;
}