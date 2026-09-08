#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node *node;
    struct Queue *next;
} Queue;

Queue* createQueue() {
    return NULL;
}

int isEmpty(Queue *queue) {
    return queue == NULL;
}

void enqueue(Queue **queue, Node *node) {
    Queue *newQueue = (Queue*) malloc(sizeof(Queue));
    newQueue->node = node;
    newQueue->next = *queue;
    *queue = newQueue;
}

Node* dequeue(Queue **queue) {
    if(isEmpty(*queue)) {
        return NULL;
    }
    Queue *temp = *queue;
    Node *node = temp->node;
    *queue = temp->next;
    free(temp);
    return node;
}

void printQueue(Queue *queue) {
    Queue *temp = queue;
    while(temp) {
        printf("%d ", temp->node->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Queue *queue = createQueue();
    for(int i = 0; i < 5; i++) {
        Node *node = (Node*) malloc(sizeof(Node));
        node->data = rand() % 100;
        enqueue(&queue, node);
    }
    printQueue(queue);
    while(!isEmpty(queue)) {
        Node *node = dequeue(&queue);
        printf("Dequeued: %d\n", node->data);
        free(node);
    }
    return 0;
}