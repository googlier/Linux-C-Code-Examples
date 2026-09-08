#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
#define MAX_THREAD_POOL_SIZE 10

typedef struct {
    int id;
    void (*task)();
} ThreadPoolTask;

typedef struct {
    ThreadPoolTask tasks[MAX_THREAD_POOL_SIZE];
    int front, rear, size;
} ThreadPool;

ThreadPool* threadPoolInstance = NULL;

ThreadPool* getThreadPoolInstance() {
    if (threadPoolInstance == NULL) {
        threadPoolInstance = (ThreadPool*)malloc(sizeof(ThreadPool));
        threadPoolInstance->front = threadPoolInstance->rear = threadPoolInstance->size = 0;
    }
    return threadPoolInstance;
}

void enqueue(ThreadPool* tp, ThreadPoolTask task) {
    if (tp->size >= MAX_THREAD_POOL_SIZE) {
        printf("Thread pool is full\n");
        return;
    }
    tp->tasks[tp->rear] = task;
    tp->rear = (tp->rear + 1) % MAX_THREAD_POOL_SIZE;
    tp->size++;
}

ThreadPoolTask dequeue(ThreadPool* tp) {
    if (tp->size == 0) {
        printf("Thread pool is empty\n");
        ThreadPoolTask empty = {0, NULL};
        return empty;
    }
    ThreadPoolTask task = tp->tasks[tp->front];
    tp->front = (tp->front + 1) % MAX_THREAD_POOL_SIZE;
    tp->size--;
    return task;
}

void* threadFunc(void* arg) {
    ThreadPool* tp = (ThreadPool*)arg;
    while (1) {
        ThreadPoolTask task = dequeue(tp);
        if (task.task != NULL) {
            task.task();
        }
    }
    return NULL;
}

void initThreadPool() {
    pthread_t threads[MAX_THREAD_POOL_SIZE];
    ThreadPool* tp = getThreadPoolInstance();
    for (int i = 0; i < MAX_THREAD_POOL_SIZE; i++) {
        pthread_create(&threads[i], NULL, threadFunc, tp);
    }
}

void* workerFunc(void* arg) {
    int id = *(int*)arg;
    printf("Task %d is running\n", id);
    free(arg);
    return NULL;
}

void addTask(int taskId) {
    ThreadPool* tp = getThreadPoolInstance();
    enqueue(tp, (ThreadPoolTask){taskId, workerFunc});
}

int main() {
    srand(time(NULL));
    initThreadPool();
    for (int i = 0; i < 10; i++) {
        int* taskId = (int*)malloc(sizeof(int));
        *taskId = i;
        addTask(*taskId);
    }
    pthread_exit(NULL);
}