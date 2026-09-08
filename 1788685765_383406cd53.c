#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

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

void appendNode(Node** head, int data) {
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

Node* mergeList(Node* first, Node* second) {
    if (first == NULL) return second;
    if (second == NULL) return first;
    if (first->data < second->data) {
        first->next = mergeList(first->next, second);
        return first;
    } else {
        second->next = mergeList(first, second->next);
        return second;
    }
}

void printList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void freeList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        Node* next = temp->next;
        free(temp);
        temp = next;
    }
}

int main() {
    srand(time(0));
    Node* list1 = NULL;
    Node* list2 = NULL;

    for (int i = 0; i < SIZE; i++) {
        appendNode(&list1, rand() % 100);
        appendNode(&list2, rand() % 100);
    }

    list1 = mergeList(list1, list2);

    printList(list1);

    freeList(list1);

    return 0;
}