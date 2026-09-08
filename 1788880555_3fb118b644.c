#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    int id;
    struct Observer* next;
} Observer;

typedef struct Subject {
    Observer* observers;
    int value;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        printf("Observer %d notified with value %d\n", observer->id, subject->value);
        observer = observer->next;
    }
}

void setValue(Subject* subject, int value) {
    subject->value = value;
    notifyObservers(subject);
}

int main() {
    srand(time(NULL));

    Subject subject = { .observers = NULL, .value = 0 };
    Observer observers[3];

    for (int i = 0; i < 3; i++) {
        observers[i].id = i + 1;
        addObserver(&subject, &observers[i]);
    }

    for (int i = 0; i < 5; i++) {
        setValue(&subject, rand() % 100);
        sleep(1);
    }

    return 0;
}