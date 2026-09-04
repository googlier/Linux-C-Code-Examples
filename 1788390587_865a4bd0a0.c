#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int number;
} Data;

typedef struct Node {
    Data data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initLinkedList(LinkedList* list) {
    list->head = NULL;
}

void insertNode(LinkedList* list, int number) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data.number = number;
    newNode->next = list->head;
    list->head = newNode;
}

void traverseLinkedList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data.number);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    initLinkedList(&list);

    for (int i = 0; i < MAX_NUM; i++) {
        insertNode(&list, rand() % MAX_NUM);
    }

    traverseLinkedList(&list);

    return 0;
}