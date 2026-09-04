#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

void insert(List* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = list->head;
    list->head = newNode;
}

void traverse(List* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->value);
        current = current->next;
    }
    printf("\n");
}

void reverseList(List* list) {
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

int main() {
    srand(time(0));
    List list;
    initList(&list);
    for (int i = 0; i < 10; i++) {
        insert(&list, rand() % 100);
    }
    printf("Original list: ");
    traverse(&list);
    reverseList(&list);
    printf("Reversed list: ");
    traverse(&list);
    return 0;
}