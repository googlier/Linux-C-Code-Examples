#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
} Element;

typedef struct Node {
    Element data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
} LinkedList;

void init(LinkedList* list) {
    list->head = list->tail = NULL;
}

void enqueue(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data.value = value;
    newNode->next = NULL;
    if (list->tail) {
        list->tail->next = newNode;
    } else {
        list->head = newNode;
    }
    list->tail = newNode;
}

int dequeue(LinkedList* list) {
    if (!list->head) {
        fprintf(stderr, "Queue is empty\n");
        return -1;
    }
    Node* temp = list->head;
    int value = temp->data.value;
    list->head = list->head->next;
    if (!list->head) {
        list->tail = NULL;
    }
    free(temp);
    return value;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current) {
        printf("%d ", current->data.value);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    LinkedList queue;
    init(&queue);

    for (int i = 0; i < SIZE; i++) {
        enqueue(&queue, rand() % 100);
    }

    printf("Original Queue: ");
    printList(&queue);

    for (int i = 0; i < SIZE / 2; i++) {
        int value = dequeue(&queue);
        printf("Dequeued: %d\n", value);
    }

    printf("Remaining Queue: ");
    printList(&queue);

    return 0;
}