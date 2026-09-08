#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getSingletonInstance(int newData) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = newData;
    }
    return instance;
}

// Observer design pattern implementation
typedef void (*Callback)(int);

struct Observer {
    Callback callback;
    struct Observer *next;
};

void addObserver(Callback cb) {
    static struct Observer *head = NULL;
    struct Observer *newObserver = (struct Observer*)malloc(sizeof(struct Observer));
    newObserver->callback = cb;
    newObserver->next = head;
    head = newObserver;
}

void notifyObservers(int newData) {
    struct Observer *current = head;
    while (current != NULL) {
        current->callback(newData);
        current = current->next;
    }
}

// Random programming problem: Implement a producer-consumer problem using threads
#define BUFFER_SIZE 5
int buffer[BUFFER_SIZE];
int in = 0, out = 0;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t not_full = PTHREAD_COND_INITIALIZER;
pthread_cond_t not_empty = PTHREAD_COND_INITIALIZER;

void* producer(void* arg) {
    for (int i = 0; i < 20; i++) {
        pthread_mutex_lock(&mutex);
        while ((in + 1) % BUFFER_SIZE == out) {
            pthread_cond_wait(&not_full, &mutex);
        }
        buffer[in] = i;
        in = (in + 1) % BUFFER_SIZE;
        printf("Produced: %d\n", i);
        pthread_cond_signal(&not_empty);
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void* consumer(void* arg) {
    for (int i = 0; i < 20; i++) {
        pthread_mutex_lock(&mutex);
        while (in == out) {
            pthread_cond_wait(&not_empty, &mutex);
        }
        int data = buffer[out];
        out = (out + 1) % BUFFER_SIZE;
        printf("Consumed: %d\n", data);
        pthread_cond_signal(&not_full);
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main() {
    pthread_t producerThread, consumerThread;
    pthread_create(&producerThread, NULL, producer, NULL);
    pthread_create(&consumerThread, NULL, consumer, NULL);
    pthread_join(producerThread, NULL);
    pthread_join(consumerThread, NULL);
    return 0;
}