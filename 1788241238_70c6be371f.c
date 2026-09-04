#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = (Singleton*)malloc(sizeof(Singleton));
        instance.data = rand() % 100;
    }
    return instance.instance;
}

// Observer Pattern
typedef struct Observer {
    int id;
    void (*update)(int);
} Observer;

void notifyObservers(Observer* observers, int count, int newData) {
    for (int i = 0; i < count; i++) {
        observers[i].update(newData);
    }
}

// Subject Pattern
typedef struct Subject {
    Observer* observers;
    int count;
} Subject;

void attach(Subject* subject, Observer* observer) {
    subject->observers[subject->count++] = *observer;
}

void detach(Subject* subject, Observer* observer) {
    for (int i = 0; i < subject->count; i++) {
        if (subject->observers[i].id == observer->id) {
            subject->observers[i] = subject->observers[--subject->count];
            break;
        }
    }
}

void setData(Subject* subject, int newData) {
    int oldData = getInstance()->data;
    getInstance()->data = newData;
    notifyObservers(subject->observers, subject->count, newData);
    if (oldData != newData) {
        printf("Data changed from %d to %d\n", oldData, newData);
    }
}

// Main Function
int main() {
    srand(time(NULL));
    Subject subject = {NULL, 0};
    Observer observers[5];

    for (int i = 0; i < 5; i++) {
        observers[i].id = i;
        observers[i].update = printf;
        attach(&subject, &observers[i]);
    }

    for (int i = 0; i < 5; i++) {
        setData(&subject, rand() % 100);
        sleep(1);
    }

    for (int i = 0; i < 5; i++) {
        detach(&subject, &observers[i]);
    }

    free(subject.observers);

    return 0;
}