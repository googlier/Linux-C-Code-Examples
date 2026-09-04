#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct Node {
    int data;
    struct Node* next;
} Node;

Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void insertNode(Node** head, int data) {
    Node* newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
    } else {
        Node* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

Node* mergeSortedList(Node* first, Node* second) {
    if (first == NULL) return second;
    if (second == NULL) return first;

    if (first->data < second->data) {
        first->next = mergeSortedList(first->next, second);
        return first;
    } else {
        second->next = mergeSortedList(first, second->next);
        return second;
    }
}

Node* splitList(Node* head) {
    if (head == NULL || head->next == NULL) {
        return head;
    }

    Node* slow = head;
    Node* fast = head->next;

    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }

    Node* secondHalf = slow->next;
    slow->next = NULL;

    return secondHalf;
}

Node* mergeSort(Node* head) {
    if (head == NULL || head->next == NULL) {
        return head;
    }

    Node* secondHalf = splitList(head);
    head = mergeSort(head);
    secondHalf = mergeSort(secondHalf);

    return mergeSortedList(head, secondHalf);
}

void printList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Node* head = NULL;

    for (int i = 0; i < MAX; i++) {
        insertNode(&head, rand() % 100);
    }

    printf("Original List: ");
    printList(head);

    head = mergeSort(head);

    printf("Sorted List: ");
    printList(head);

    return 0;
}