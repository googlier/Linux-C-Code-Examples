```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void push(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = list->head;
    list->head = newNode;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

LinkedList* mergeSortedList(LinkedList* list1, LinkedList* list2) {
    LinkedList* result = (LinkedList*)malloc(sizeof(LinkedList));
    result->head = NULL;

    Node* current1 = list1->head;
    Node* current2 = list2->head;

    while (current1 != NULL && current2 != NULL) {
        if (current1->data <= current2->data) {
            push(result, current1->data);
            current1 = current1->next;
        } else {
            push(result, current2->data);
            current2 = current2->next;
        }
    }

    while (current1 != NULL) {
        push(result, current1->data);
        current1 = current1->next;
    }

    while (current2 != NULL) {
        push(result, current2->data);
        current2 = current2->next;
    }

    return result;
}

int main() {
    srand(time(0));

    LinkedList* list1 = (LinkedList*)malloc(sizeof(LinkedList));
    list1->head = NULL;

    LinkedList* list2 = (LinkedList*)malloc(sizeof(LinkedList));
    list2->head = NULL;

    for (int i = 0; i < SIZE; i++) {
        push(list1, rand() % 100);
        push(list2, rand() % 100);
    }

    printf("List 1: ");
    printList(list1);
    printf("List 2: ");
    printList(list2);

    LinkedList* sortedList = mergeSortedList(list1, list2);

    printf("Sorted List: ");
    printList(sortedList);

    return 0;
}
```