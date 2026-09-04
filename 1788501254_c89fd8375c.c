#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int data;
    Observer *observers;
} Subject;

void attach(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject *subject) {
    Observer *observer = subject->observers;
    while (observer) {
        observer->update(subject->data);
        observer = observer->next;
    }
}

void updateObserver(Observer *observer, int data) {
    printf("Data received: %d\n", data);
}

// Subject methods
Subject *createSubject() {
    Subject *subject = (Subject *)malloc(sizeof(Subject));
    subject->data = 0;
    subject->observers = NULL;
    return subject;
}

void setSubjectData(Subject *subject, int data) {
    subject->data = data;
    notifyObservers(subject);
}

// Producer-Consumer Pattern
void *producer(void *arg) {
    Subject *subject = (Subject *)arg;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        setSubjectData(subject, rand() % 1000);
        usleep(100);
    }
    return NULL;
}

void *consumer(void *arg) {
    Subject *subject = (Subject *)arg;
    Observer observer = {updateObserver, NULL};
    attach(subject, &observer);
    while (1) {
        // Busy-wait
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    Subject *subject = createSubject();
    pthread_t producer_thread, consumer_thread;
    pthread_create(&producer_thread, NULL, producer, subject);
    pthread_create(&consumer_thread, NULL, consumer, subject);
    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);
    free(subject);
    return 0;
}