#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Element;

typedef struct Node {
    Element data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
} LinkedList;

void initList(LinkedList* list) {
    list->head = list->tail = NULL;
}

void append(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data.value = value;
    newNode->next = NULL;
    if (list->tail) {
        list->tail->next = newNode;
    } else {
        list->head = newNode;
    }
    list->tail = newNode;
}

int getMiddleValue(LinkedList* list) {
    if (!list->head) return -1;
    Node* slow = list->head;
    Node* fast = list->head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow->data.value;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current) {
        printf("%d -> ", current->data.value);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        append(&list, rand() % 100);
    }

    printf("Original List: ");
    printList(&list);

    int middleValue = getMiddleValue(&list);
    printf("Middle Value: %d\n", middleValue);

    return 0;
}