#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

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

Node* insertNode(Node* head, int data) {
    Node* newNode = createNode(data);
    if (head == NULL) {
        return newNode;
    }
    Node* temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
    return head;
}

Node* mergeSortedList(Node* list1, Node* list2) {
    if (list1 == NULL) {
        return list2;
    }
    if (list2 == NULL) {
        return list1;
    }
    if (list1->data <= list2->data) {
        list1->next = mergeSortedList(list1->next, list2);
        return list1;
    } else {
        list2->next = mergeSortedList(list1, list2->next);
        return list2;
    }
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
    Node* list1 = NULL;
    Node* list2 = NULL;
    for (int i = 0; i < SIZE; i++) {
        list1 = insertNode(list1, rand() % 100);
        list2 = insertNode(list2, rand() % 100);
    }
    printf("List 1: ");
    printList(list1);
    printf("List 2: ");
    printList(list2);
    Node* mergedList = mergeSortedList(list1, list2);
    printf("Merged List: ");
    printList(mergedList);
    return 0;
}