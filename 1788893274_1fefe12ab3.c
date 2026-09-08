#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int value;
    int priority;
} Task;

typedef struct {
    Task tasks[MAX_SIZE];
    int count;
} PriorityQueue;

void enqueue(PriorityQueue *pq, int value, int priority) {
    pq->tasks[pq->count].value = value;
    pq->tasks[pq->count].priority = priority;
    int i = pq->count;
    while (i > 0 && pq->tasks[(i - 1) / 2].priority < pq->tasks[i].priority) {
        Task temp = pq->tasks[i];
        pq->tasks[i] = pq->tasks[(i - 1) / 2];
        pq->tasks[(i - 1) / 2] = temp;
        i = (i - 1) / 2;
    }
    pq->count++;
}

int dequeue(PriorityQueue *pq) {
    int result = pq->tasks[0].value;
    pq->tasks[0] = pq->tasks[pq->count - 1];
    pq->count--;
    int i = 0;
    while (i * 2 + 1 < pq->count) {
        int left = i * 2 + 1;
        int right = i * 2 + 2;
        int max = i;
        if (pq->tasks[left].priority > pq->tasks[max].priority) {
            max = left;
        }
        if (right < pq->count && pq->tasks[right].priority > pq->tasks[max].priority) {
            max = right;
        }
        if (max != i) {
            Task temp = pq->tasks[i];
            pq->tasks[i] = pq->tasks[max];
            pq->tasks[max] = temp;
            i = max;
        } else {
            break;
        }
    }
    return result;
}

int main() {
    srand(time(NULL));
    PriorityQueue pq;
    pq.count = 0;

    for (int i = 0; i < 10; i++) {
        enqueue(&pq, rand() % 100, rand() % 10);
    }

    while (pq.count > 0) {
        printf("%d ", dequeue(&pq));
    }

    return 0;
}