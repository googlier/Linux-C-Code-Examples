#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Item;

typedef struct Node {
    Item item;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
    int size;
} Queue;

void initQueue(Queue* q) {
    q->head = q->tail = NULL;
    q->size = 0;
}

void enqueue(Queue* q, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->item = item;
    newNode->next = NULL;
    if (q->tail) {
        q->tail->next = newNode;
    } else {
        q->head = newNode;
    }
    q->tail = newNode;
    q->size++;
}

Item dequeue(Queue* q) {
    if (q->head == NULL) {
        Item error = {0};
        return error;
    }
    Node* temp = q->head;
    Item item = temp->item;
    q->head = q->head->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    q->size--;
    free(temp);
    return item;
}

int isEmpty(Queue* q) {
    return q->head == NULL;
}

int main() {
    srand(time(NULL));
    Queue q;
    initQueue(&q);

    for (int i = 0; i < 10; i++) {
        Item item = {rand() % 100};
        enqueue(&q, item);
    }

    printf("Queue size: %d\n", q.size);
    while (!isEmpty(&q)) {
        Item item = dequeue(&q);
        printf("Dequeued: %d\n", item.value);
    }

    return 0;
}