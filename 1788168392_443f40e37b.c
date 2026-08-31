#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    char data[MAX_LEN];
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    if (q == NULL) {
        return NULL;
    }
    q->data[0] = '\0';
    return q;
}

void enqueue(Queue* q, char* item) {
    int len = strlen(q->data);
    snprintf(q->data + len, MAX_LEN - len, " %s", item);
}

void dequeue(Queue* q) {
    int len = strlen(q->data);
    if (len > 0) {
        memmove(q->data, q->data + 2, len - 1);
        q->data[len - 1] = '\0';
    }
}

void printQueue(Queue* q) {
    printf("Queue: %s\n", q->data);
}

int main() {
    Queue* q = createQueue();
    enqueue(q, "Item1");
    enqueue(q, "Item2");
    enqueue(q, "Item3");
    printQueue(q);
    dequeue(q);
    printQueue(q);
    free(q);
    return 0;
}