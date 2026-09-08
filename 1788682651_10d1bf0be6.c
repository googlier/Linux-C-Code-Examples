#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} LinkedList;

void initList(LinkedList *list) {
    list->head = NULL;
}

void insertNode(LinkedList *list, int data) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

int getRandomNode(LinkedList *list) {
    Node *current = list->head;
    Node *selectedNode = NULL;
    int count = 0;

    while (current != NULL) {
        count++;
        if (rand() % count == 0) {
            selectedNode = current;
        }
        current = current->next;
    }

    return selectedNode->data;
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initList(&list);

    insertNode(&list, 10);
    insertNode(&list, 20);
    insertNode(&list, 30);
    insertNode(&list, 40);
    insertNode(&list, 50);

    printf("Random Node: %d\n", getRandomNode(&list));

    return 0;
}