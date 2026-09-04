#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Data;

typedef struct {
    Data data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void init(LinkedList* list) {
    list->head = NULL;
}

void insert(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data.value = value;
    newNode->next = list->head;
    list->head = newNode;
}

void traverse(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->data.value);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    init(&list);

    for (int i = 0; i < 10; i++) {
        insert(&list, rand() % 100);
    }

    traverse(&list);

    return 0;
}