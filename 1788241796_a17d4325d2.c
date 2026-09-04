#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} LinkedList;

void insert(LinkedList *list, int value) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = list->head;
    list->head = newNode;
}

void display(LinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->value);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));
    LinkedList list = {NULL};
    int n = rand() % 10 + 5;
    for (int i = 0; i < n; i++) {
        insert(&list, rand() % 100);
    }
    display(&list);
    return 0;
}