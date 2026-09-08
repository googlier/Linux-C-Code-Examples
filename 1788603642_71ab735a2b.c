#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* my_malloc(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

typedef struct Node {
    int data;
    struct Node* next;
} Node;

Node* create_node(int data) {
    Node* new_node = (Node*)my_malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = NULL;
    return new_node;
}

typedef struct Queue {
    Node* front;
    Node* rear;
} Queue;

Queue* create_queue() {
    Queue* queue = (Queue*)my_malloc(sizeof(Queue));
    queue->front = queue->rear = NULL;
    return queue;
}

int is_empty(Queue* queue) {
    return (queue->front == NULL);
}

void enqueue(Queue* queue, int data) {
    Node* new_node = create_node(data);
    if (is_empty(queue)) {
        queue->front = queue->rear = new_node;
    } else {
        queue->rear->next = new_node;
        queue->rear = new_node;
    }
}

int dequeue(Queue* queue) {
    if (is_empty(queue)) {
        fprintf(stderr, "Queue is empty\n");
        exit(1);
    }
    Node* temp = queue->front;
    int data = temp->data;
    queue->front = queue->front->next;
    if (queue->front == NULL) {
        queue->rear = NULL;
    }
    free(temp);
    return data;
}

void print_queue(Queue* queue) {
    if (is_empty(queue)) {
        printf("Queue is empty\n");
        return;
    }
    Node* temp = queue->front;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Queue* queue = create_queue();
    for (int i = 0; i < SIZE; i++) {
        enqueue(queue, rand() % 100);
    }
    print_queue(queue);
    while (!is_empty(queue)) {
        printf("Dequeued: %d\n", dequeue(queue));
    }
    free(queue);
    return 0;
}