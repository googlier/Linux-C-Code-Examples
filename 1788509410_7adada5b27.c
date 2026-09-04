#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
} Queue;

void enqueue(Queue* q, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    if (q->tail != NULL) {
        q->tail->next = newNode;
    }
    q->tail = newNode;
    if (q->head == NULL) {
        q->head = q->tail;
    }
}

int dequeue(Queue* q) {
    if (q->head == NULL) {
        return -1;
    }
    Node* temp = q->head;
    int data = temp->data;
    q->head = q->head->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    free(temp);
    return data;
}

void fillArray(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 1000;
    }
}

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    fillArray(arr, ARRAY_SIZE);
    Queue q;
    q.head = q.tail = NULL;

    for (int i = 0; i < ARRAY_SIZE; i++) {
        enqueue(&q, arr[i]);
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", dequeue(&q));
    }

    return 0;
}