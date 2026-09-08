#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
typedef struct {
    int *data;
    int size;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = (int*)malloc(SIZE * sizeof(int));
        instance->size = SIZE;
        instance->count = 0;
    }
    return instance;
}

void setData(Singleton *instance, int value) {
    if (instance->count < instance->size) {
        instance->data[instance->count] = value;
        instance->count++;
    }
}

int getData(Singleton *instance, int index) {
    if (index >= 0 && index < instance->count) {
        return instance->data[index];
    }
    return -1;
}

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    Subject *subject;
    void (*update)(Observer *, int);
    Observer *next;
};

struct Subject {
    int value;
    Observer *firstObserver;
};

void attach(Subject *subject, Observer *observer) {
    observer->next = subject->firstObserver;
    subject->firstObserver = observer;
}

void notify(Subject *subject) {
    Observer *observer = subject->firstObserver;
    while (observer != NULL) {
        observer->update(observer, subject->value);
        observer = observer->next;
    }
}

void updateObserver(Observer *observer, int newValue) {
    printf("Observer value changed to: %d\n", newValue);
}

int main() {
    srand(time(0));

    Singleton *singleton = getInstance();
    Subject *subject = (Subject*)malloc(sizeof(Subject));
    subject->value = 0;
    subject->firstObserver = NULL;

    Observer *observer1 = (Observer*)malloc(sizeof(Observer));
    observer1->subject = subject;
    observer1->update = updateObserver;
    observer1->next = NULL;

    Observer *observer2 = (Observer*)malloc(sizeof(Observer));
    observer2->subject = subject;
    observer2->update = updateObserver;
    observer2->next = NULL;

    attach(subject, observer1);
    attach(subject, observer2);

    for (int i = 0; i < 5; i++) {
        int randomValue = rand() % 100;
        setData(singleton, randomValue);
        subject->value = getData(singleton, i);
        notify(subject);
    }

    free(singleton->data);
    free(singleton);
    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}