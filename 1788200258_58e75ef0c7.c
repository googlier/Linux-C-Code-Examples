#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Pattern
static struct Singleton {
    int data;
    struct Singleton *instance;
} singleton_instance;

struct Singleton *get_singleton_instance(int data) {
    if (singleton_instance.instance == NULL) {
        singleton_instance.instance = &singleton_instance;
        singleton_instance.data = data;
    }
    return singleton_instance.instance;
}

// Observer Pattern
typedef void (*ObserverFunc)(int);

struct Observer {
    ObserverFunc func;
    struct Observer *next;
};

struct Subject {
    int data;
    struct Observer *observers;
};

void subject_attach_observer(struct Subject *subject, ObserverFunc func) {
    struct Observer *observer = (struct Observer *)malloc(sizeof(struct Observer));
    observer->func = func;
    observer->next = subject->observers;
    subject->observers = observer;
}

void subject_notify_observers(struct Subject *subject) {
    struct Observer *observer = subject->observers;
    while (observer) {
        observer->func(subject->data);
        observer = observer->next;
    }
}

void observer_func1(int data) {
    printf("Observer 1: Data = %d\n", data);
}

void observer_func2(int data) {
    printf("Observer 2: Data = %d\n", data);
}

int main() {
    srand(time(NULL));
    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    struct Subject subject;
    subject.data = 0;
    subject.observers = NULL;

    subject_attach_observer(&subject, observer_func1);
    subject_attach_observer(&subject, observer_func2);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        subject.data = array[i];
        subject_notify_observers(&subject);
    }

    return 0;
}