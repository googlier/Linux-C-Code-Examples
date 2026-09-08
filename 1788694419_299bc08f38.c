#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

void enqueue(Queue* q, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = item;
    newNode->next = NULL;
    if (q->tail == NULL) {
        q->head = q->tail = newNode;
    } else {
        q->tail->next = newNode;
        q->tail = newNode;
    }
}

Item dequeue(Queue* q) {
    if (q->head == NULL) {
        Item error = {0};
        return error;
    }
    Node* temp = q->head;
    Item item = temp->data;
    q->head = q->head->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    free(temp);
    return item;
}

int main() {
    srand(time(NULL));
    Queue q;
    q.head = q.tail = NULL;

    for (int i = 0; i < 10; i++) {
        Item item = {rand() % 100};
        enqueue(&q, item);
    }

    for (int i = 0; i < 10; i++) {
        Item item = dequeue(&q);
        printf("Dequeued: %d\n", item.value);
    }

    return 0;
}