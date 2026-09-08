#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

typedef struct {
    char data[MAX_LEN];
} Queue;

void initQueue(Queue *q) {
    q->data[0] = '\0';
}

int isEmpty(Queue *q) {
    return strlen(q->data) == 0;
}

void enqueue(Queue *q, char *item) {
    if (isEmpty(q)) {
        strcpy(q->data, item);
    } else {
        strcat(q->data, " ");
        strcat(q->data, item);
    }
}

char *dequeue(Queue *q) {
    if (isEmpty(q)) {
        return NULL;
    }
    char *token = strtok(q->data, " ");
    if (token != NULL) {
        strcpy(q->data, token + strlen(token) + 1);
    }
    return token;
}

int main() {
    srand(time(NULL));
    Queue q;
    initQueue(&q);

    enqueue(&q, "First");
    enqueue(&q, "Second");
    enqueue(&q, "Third");

    while (!isEmpty(&q)) {
        printf("%s\n", dequeue(&q));
    }

    return 0;
}