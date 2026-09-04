#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_BUFFER_SIZE 100

typedef struct {
    int buffer[MAX_BUFFER_SIZE];
    int count;
    int head;
    int tail;
    pthread_mutex_t mutex;
    pthread_cond_t cond_not_full;
    pthread_cond_t cond_not_empty;
} CircularBuffer;

CircularBuffer* createCircularBuffer() {
    CircularBuffer* cb = (CircularBuffer*)malloc(sizeof(CircularBuffer));
    cb->count = 0;
    cb->head = 0;
    cb->tail = 0;
    pthread_mutex_init(&cb->mutex, NULL);
    pthread_cond_init(&cb->cond_not_full, NULL);
    pthread_cond_init(&cb->cond_not_empty, NULL);
    return cb;
}

void destroyCircularBuffer(CircularBuffer* cb) {
    pthread_mutex_destroy(&cb->mutex);
    pthread_cond_destroy(&cb->cond_not_full);
    pthread_cond_destroy(&cb->cond_not_empty);
    free(cb);
}

void enqueue(CircularBuffer* cb, int item) {
    pthread_mutex_lock(&cb->mutex);
    while (cb->count == MAX_BUFFER_SIZE) {
        pthread_cond_wait(&cb->cond_not_full, &cb->mutex);
    }
    cb->buffer[cb->tail] = item;
    cb->tail = (cb->tail + 1) % MAX_BUFFER_SIZE;
    cb->count++;
    pthread_cond_signal(&cb->cond_not_empty);
    pthread_mutex_unlock(&cb->mutex);
}

int dequeue(CircularBuffer* cb) {
    pthread_mutex_lock(&cb->mutex);
    while (cb->count == 0) {
        pthread_cond_wait(&cb->cond_not_empty, &cb->mutex);
    }
    int item = cb->buffer[cb->head];
    cb->head = (cb->head + 1) % MAX_BUFFER_SIZE;
    cb->count--;
    pthread_cond_signal(&cb->cond_not_full);
    pthread_mutex_unlock(&cb->mutex);
    return item;
}

int main() {
    srand(time(NULL));
    CircularBuffer* cb = createCircularBuffer();

    pthread_t producer, consumer;

    pthread_create(&producer, NULL, (void*)enqueue, cb);
    pthread_create(&consumer, NULL, (void*)dequeue, cb);

    pthread_join(producer, NULL);
    pthread_join(consumer, NULL);

    destroyCircularBuffer(cb);

    return 0;
}