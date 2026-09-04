#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int value;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} List;

void initList(List* list) {
    list->head = NULL;
}

void insertAtEnd(List* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = NULL;
    if (list->head == NULL) {
        list->head = newNode;
    } else {
        Node* temp = list->head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

int getMiddleValue(List* list) {
    Node* slowPtr = list->head;
    Node* fastPtr = list->head;
    while (fastPtr != NULL && fastPtr->next != NULL) {
        slowPtr = slowPtr->next;
        fastPtr = fastPtr->next->next;
    }
    return slowPtr->value;
}

int main() {
    srand(time(0));
    List list;
    initList(&list);
    for (int i = 0; i < MAX_SIZE; i++) {
        insertAtEnd(&list, rand() % 100);
    }
    int middleValue = getMiddleValue(&list);
    printf("Middle Value: %d\n", middleValue);
    return 0;
}