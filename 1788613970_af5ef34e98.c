#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct LinkedList {
    Node* head;
} LinkedList;

void push(LinkedList* list, int data) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = list->head;
    list->head = new_node;
}

int pop(LinkedList* list) {
    if (list->head == NULL) {
        return -1;
    }
    Node* temp = list->head;
    int data = temp->data;
    list->head = list->head->next;
    free(temp);
    return data;
}

int main() {
    srand(time(0));
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < MAX; i++) {
        push(&list, rand() % 100);
    }

    printf("Popped elements: ");
    for (int i = 0; i < MAX; i++) {
        printf("%d ", pop(&list));
    }

    return 0;
}