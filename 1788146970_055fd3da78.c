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
    int size;
} Queue;

Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->head = NULL;
    queue->tail = NULL;
    queue->size = 0;
    return queue;
}

void enqueue(Queue* queue, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = item;
    newNode->next = NULL;
    if (queue->tail != NULL) {
        queue->tail->next = newNode;
    }
    queue->tail = newNode;
    if (queue->head == NULL) {
        queue->head = newNode;
    }
    queue->size++;
}

Item dequeue(Queue* queue) {
    if (queue->head == NULL) {
        exit(1);
    }
    Node* temp = queue->head;
    Item item = temp->data;
    queue->head = queue->head->next;
    if (queue->head == NULL) {
        queue->tail = NULL;
    }
    free(temp);
    queue->size--;
    return item;
}

int isEmpty(Queue* queue) {
    return queue->size == 0;
}

void destroyQueue(Queue* queue) {
    while (!isEmpty(queue)) {
        dequeue(queue);
    }
    free(queue);
}

int main() {
    srand(time(NULL));
    Queue* queue = createQueue();
    for (int i = 0; i < 10; i++) {
        Item item = {rand() % 100};
        enqueue(queue, item);
    }
    while (!isEmpty(queue)) {
        Item item = dequeue(queue);
        printf("%d ", item.value);
    }
    printf("\n");
    destroyQueue(queue);
    return 0;
}