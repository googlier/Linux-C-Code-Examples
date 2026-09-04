#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

typedef struct {
    char data[MAX_LENGTH];
} Item;

typedef struct Node {
    Item item;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
} Queue;

void initQueue(Queue* q) {
    q->head = q->tail = NULL;
}

int isEmpty(Queue* q) {
    return q->head == NULL;
}

void enqueue(Queue* q, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->item = item;
    newNode->next = NULL;
    if (isEmpty(q)) {
        q->head = q->tail = newNode;
    } else {
        q->tail->next = newNode;
        q->tail = newNode;
    }
}

Item dequeue(Queue* q) {
    if (isEmpty(q)) {
        Item emptyItem = {"", 0};
        return emptyItem;
    }
    Node* temp = q->head;
    Item item = temp->item;
    q->head = q->head->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    free(temp);
    return item;
}

int main() {
    Queue q;
    initQueue(&q);

    Item item1 = {"Item 1", 0};
    Item item2 = {"Item 2", 0};
    enqueue(&q, item1);
    enqueue(&q, item2);

    Item dequeuedItem = dequeue(&q);
    printf("Dequeued: %s\n", dequeuedItem.data);

    return 0;
}