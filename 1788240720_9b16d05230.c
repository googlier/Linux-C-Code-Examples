#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

typedef struct {
    char data[MAX_LENGTH];
} Node;

typedef struct {
    Node *head;
    Node *tail;
} Queue;

void enqueue(Queue *queue, const char *item) {
    Node *new_node = (Node *)malloc(sizeof(Node));
    strcpy(new_node->data, item);
    if (queue->tail == NULL) {
        queue->head = queue->tail = new_node;
    } else {
        queue->tail->next = new_node;
        queue->tail = new_node;
    }
}

void dequeue(Queue *queue) {
    if (queue->head == NULL) return;
    Node *temp = queue->head;
    queue->head = queue->head->next;
    if (queue->head == NULL) queue->tail = NULL;
    free(temp);
}

int main() {
    Queue queue;
    queue.head = queue.tail = NULL;

    enqueue(&queue, "Hello");
    enqueue(&queue, "World");

    dequeue(&queue);

    if (queue.head != NULL) {
        printf("Remaining: %s\n", queue.head->data);
    } else {
        printf("Queue is empty\n");
    }

    return 0;
}