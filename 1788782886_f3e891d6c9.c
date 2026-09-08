#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

LinkedList* createList() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->head = NULL;
    return list;
}

void insertNode(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

void freeList(LinkedList* list) {
    Node* current = list->head;
    Node* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    free(list);
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

void* patternMatcher(void* data) {
    LinkedList* list = (LinkedList*)data;
    Node* current = list->head;
    int sum = 0;
    while (current != NULL) {
        sum += current->data;
        current = current->next;
    }
    return (void*)sum;
}

int main() {
    srand(time(0));
    LinkedList* list = createList();
    for (int i = 0; i < 10; i++) {
        insertNode(list, rand() % 100);
    }
    printList(list);
    int* result = (int*)patternMatcher(list);
    printf("Sum of elements: %d\n", *result);
    freeList(list);
    free(result);
    return 0;
}