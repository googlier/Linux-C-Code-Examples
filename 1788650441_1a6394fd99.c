#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int value;
    int *next;
} Node;

typedef struct {
    Node *head;
} LinkedList;

void initList(LinkedList *list) {
    list->head = NULL;
}

void insertNode(LinkedList *list, int value) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = list->head;
    list->head = newNode;
}

int popNode(LinkedList *list) {
    if (list->head == NULL) {
        return -1;
    }
    Node *temp = list->head;
    int value = temp->value;
    list->head = temp->next;
    free(temp);
    return value;
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < MAX_SIZE; i++) {
        insertNode(&list, rand() % 100);
    }

    printf("Popped value: %d\n", popNode(&list));

    return 0;
}