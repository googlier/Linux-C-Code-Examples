#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

Node* createNode(int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    return newNode;
}

void deleteNode(Node* node) {
    free(node);
}

typedef struct {
    Node* nodes[100];
    int size;
} LinkedList;

void initLinkedList(LinkedList* list) {
    list->size = 0;
}

void append(LinkedList* list, Node* node) {
    if (list->size < 100) {
        list->nodes[list->size++] = node;
    }
}

void reverse(LinkedList* list) {
    for (int i = 0; i < list->size / 2; i++) {
        Node* temp = list->nodes[i];
        list->nodes[i] = list->nodes[list->size - 1 - i];
        list->nodes[list->size - 1 - i] = temp;
    }
}

int main() {
    srand(time(NULL));

    LinkedList list;
    initLinkedList(&list);

    for (int i = 0; i < 10; i++) {
        append(&list, createNode(rand() % 100));
    }

    reverse(&list);

    for (int i = 0; i < list.size; i++) {
        printf("%d ", list.nodes[i]->value);
    }
    printf("\n");

    for (int i = 0; i < list.size; i++) {
        deleteNode(list.nodes[i]);
    }

    return 0;
}