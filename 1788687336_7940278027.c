#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
} Observer;

typedef struct Subject {
    int data;
    Observer* observers[10];
    int count;
} Subject;

void attach(Subject* subject, Observer* observer) {
    subject->observers[subject->count++] = observer;
}

void notify(Subject* subject) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(subject->data);
    }
}

void updateObserver(int data) {
    printf("Observer received data: %d\n", data);
}

int main() {
    srand(time(0));

    Subject subject = {0, {NULL}, 0};
    Observer observer = {updateObserver};

    attach(&subject, &observer);

    // Simulate changing data
    subject.data = 42;
    notify(&subject);

    // Simulate changing data again
    subject.data = 75;
    notify(&subject);

    return 0;
}