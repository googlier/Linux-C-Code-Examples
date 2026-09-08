#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    int count;
} LinkedList;

void init(LinkedList* list) {
    list->head = NULL;
    list->count = 0;
}

void insert(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = list->head;
    list->head = newNode;
    list->count++;
}

void reverse(LinkedList* list) {
    Node* prev = NULL;
    Node* current = list->head;
    Node* next = NULL;
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    list->head = prev;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->value);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    init(&list);

    for (int i = 0; i < SIZE; i++) {
        insert(&list, rand() % 100);
    }

    printf("Original List: ");
    printList(&list);

    reverse(&list);

    printf("Reversed List: ");
    printList(&list);

    return 0;
}