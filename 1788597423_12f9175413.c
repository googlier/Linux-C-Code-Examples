#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int value;
} Node;

typedef struct {
    Node *nodes[MAX_NUM];
    int count;
} LinkedList;

LinkedList *createLinkedList() {
    LinkedList *list = (LinkedList *)malloc(sizeof(LinkedList));
    list->count = 0;
    return list;
}

void append(LinkedList *list, int value) {
    if (list->count < MAX_NUM) {
        Node *node = (Node *)malloc(sizeof(Node));
        node->value = value;
        list->nodes[list->count++] = node;
    }
}

int getMiddleValue(LinkedList *list) {
    int sum = 0;
    for (int i = 0; i < list->count; i++) {
        sum += list->nodes[i]->value;
    }
    return sum / list->count;
}

void freeLinkedList(LinkedList *list) {
    for (int i = 0; i < list->count; i++) {
        free(list->nodes[i]);
    }
    free(list);
}

int main() {
    srand(time(NULL));
    LinkedList *list = createLinkedList();
    for (int i = 0; i < 10; i++) {
        append(list, rand() % 100);
    }
    printf("Middle value: %d\n", getMiddleValue(list));
    freeLinkedList(list);
    return 0;
}