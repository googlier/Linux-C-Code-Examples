#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
} Item;

typedef struct Node {
    Item data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->head = q->tail = NULL;
    return q;
}

void enqueue(Queue* q, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = item;
    newNode->next = NULL;
    if (q->tail) {
        q->tail->next = newNode;
    }
    q->tail = newNode;
    if (!q->head) {
        q->head = q->tail;
    }
}

Item dequeue(Queue* q) {
    if (!q->head) {
        Item error = {0};
        return error;
    }
    Node* temp = q->head;
    Item item = temp->data;
    q->head = q->head->next;
    if (!q->head) {
        q->tail = NULL;
    }
    free(temp);
    return item;
}

void destroyQueue(Queue* q) {
    while (q->head) {
        Node* temp = q->head;
        q->head = q->head->next;
        free(temp);
    }
    free(q);
}

int main() {
    Queue* q = createQueue();
    Item items[] = {{1}, {2}, {3}, {4}, {5}};
    for (int i = 0; i < 5; i++) {
        enqueue(q, items[i]);
    }
    for (int i = 0; i < 5; i++) {
        Item item = dequeue(q);
        printf("Dequeued: %d\n", item.value);
    }
    destroyQueue(q);
    return 0;
}