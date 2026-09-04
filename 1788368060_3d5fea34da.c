#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
} Item;

typedef struct Node {
    Item data;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
    int count;
} Queue;

Queue* createQueue() {
    Queue *queue = (Queue*)malloc(sizeof(Queue));
    queue->head = queue->tail = NULL;
    queue->count = 0;
    return queue;
}

void enqueue(Queue *queue, Item item) {
    Node *node = (Node*)malloc(sizeof(Node));
    node->data = item;
    node->next = NULL;
    if (queue->tail) {
        queue->tail->next = node;
    } else {
        queue->head = node;
    }
    queue->tail = node;
    queue->count++;
}

Item dequeue(Queue *queue) {
    Item item;
    if (queue->head) {
        Node *temp = queue->head;
        item = temp->data;
        queue->head = queue->head->next;
        if (!queue->head) {
            queue->tail = NULL;
        }
        queue->count--;
        free(temp);
    } else {
        item.value = -1; // Error code
    }
    return item;
}

void printQueue(Queue *queue) {
    Node *temp = queue->head;
    while (temp) {
        printf("%d ", temp->data.value);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Queue *queue = createQueue();

    for (int i = 0; i < SIZE; i++) {
        Item item;
        item.value = rand() % 100;
        enqueue(queue, item);
    }

    printf("Queue: ");
    printQueue(queue);

    for (int i = 0; i < SIZE / 2; i++) {
        Item item = dequeue(queue);
        if (item.value != -1) {
            printf("Dequeued: %d\n", item.value);
        } else {
            printf("Queue is empty\n");
        }
    }

    printf("Remaining queue: ");
    printQueue(queue);

    free(queue);
    return 0;
}