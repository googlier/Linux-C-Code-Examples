#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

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

void insertAtBeginning(Node** head, int data) {
    Node* newNode = createNode(data);
    newNode->next = *head;
    *head = newNode;
}

void insertAtEnd(Node** head, int data) {
    Node* newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    Node* last = *head;
    while (last->next != NULL) {
        last = last->next;
    }
    last->next = newNode;
}

void printList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

Node* mergeSortedLists(Node* list1, Node* list2) {
    Node* result = NULL;
    if (list1 == NULL) {
        return list2;
    } else if (list2 == NULL) {
        return list1;
    }
    if (list1->data <= list2->data) {
        result = list1;
        result->next = mergeSortedLists(list1->next, list2);
    } else {
        result = list2;
        result->next = mergeSortedLists(list1, list2->next);
    }
    return result;
}

int main() {
    srand(time(0));
    int size1 = rand() % MAX_SIZE + 1;
    int size2 = rand() % MAX_SIZE + 1;
    Node* list1 = NULL;
    Node* list2 = NULL;
    for (int i = 0; i < size1; i++) {
        insertAtEnd(&list1, rand() % 100);
    }
    for (int i = 0; i < size2; i++) {
        insertAtEnd(&list2, rand() % 100);
    }
    list1 = mergeSortedLists(list1, list2);
    printList(list1);
    return 0;
}