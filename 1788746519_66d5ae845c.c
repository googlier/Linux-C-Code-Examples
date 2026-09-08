#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VALUE 100

typedef struct {
    int value;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void addNode(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = list->head;
    list->head = newNode;
}

int findMiddleValue(LinkedList* list) {
    Node* slow = list->head;
    Node* fast = list->head;

    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow->value;
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < MAX_VALUE; i++) {
        addNode(&list, rand() % MAX_VALUE);
    }

    int middleValue = findMiddleValue(&list);
    printf("Middle value: %d\n", middleValue);

    return 0;
}