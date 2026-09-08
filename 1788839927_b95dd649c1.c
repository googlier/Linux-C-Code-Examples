#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int id;
    int value;
} Data;

typedef struct Node {
    Data data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
} Queue;

void enqueue(Queue* q, Data data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    if (q->tail == NULL) {
        q->head = q->tail = newNode;
    } else {
        q->tail->next = newNode;
        q->tail = newNode;
    }
}

Data dequeue(Queue* q) {
    if (q->head == NULL) {
        Data temp = {0, 0};
        return temp;
    }
    Data data = q->head->data;
    Node* temp = q->head;
    q->head = q->head->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    free(temp);
    return data;
}

int main() {
    srand(time(NULL));
    Queue q;
    q.head = q.tail = NULL;

    for (int i = 0; i < 10; i++) {
        Data data = {i, rand() % 100};
        enqueue(&q, data);
    }

    while (q.head != NULL) {
        Data data = dequeue(&q);
        printf("Dequeued: ID=%d, Value=%d\n", data.id, data.value);
    }

    return 0;
}