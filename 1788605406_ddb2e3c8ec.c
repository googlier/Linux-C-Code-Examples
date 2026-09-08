#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int number;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void insert(LinkedList* list, int num) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->number = num;
    newNode->next = list->head;
    list->head = newNode;
}

void display(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->number);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < 10; i++) {
        insert(&list, rand() % 100);
    }

    display(&list);

    return 0;
}