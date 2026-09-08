#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int value;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
    int count;
} Queue;

Queue* createQueue() {
    Queue *q = (Queue*)malloc(sizeof(Queue));
    q->head = q->tail = NULL;
    q->count = 0;
    return q;
}

void enqueue(Queue *q, int value) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = NULL;
    if (q->tail == NULL) {
        q->head = q->tail = newNode;
    } else {
        q->tail->next = newNode;
        q->tail = newNode;
    }
    q->count++;
}

int dequeue(Queue *q) {
    if (q->head == NULL) {
        return -1; // Queue is empty
    }
    Node *temp = q->head;
    int value = temp->value;
    q->head = q->head->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    free(temp);
    q->count--;
    return value;
}

int isPrime(int n) {
    if (n <= 1) return 0;
    if (n <= 3) return 1;
    if (n % 2 == 0 || n % 3 == 0) return 0;
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return 0;
    }
    return 1;
}

void printPrimes(Queue *q) {
    while (q->count > 0) {
        int value = dequeue(q);
        if (isPrime(value)) {
            printf("%d ", value);
        }
    }
}

int main() {
    srand(time(NULL));
    Queue *q = createQueue();
    for (int i = 0; i < MAX; i++) {
        enqueue(q, rand() % 1000);
    }
    printPrimes(q);
    return 0;
}