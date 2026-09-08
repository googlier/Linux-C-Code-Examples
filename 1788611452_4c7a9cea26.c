#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

// Observer Design Pattern
typedef struct Observer {
    int id;
    struct Observer* next;
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer* observers;
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* prev = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->observers = current->next;
            } else {
                prev->next = current->next;
            }
            return;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject* subject, int value) {
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

void updateObserver(int value) {
    printf("Observer %d received value: %d\n", this->id, value);
}

int main() {
    srand(time(NULL));

    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->observers = NULL;

    for (int i = 0; i < 5; i++) {
        Observer* observer = (Observer*)malloc(sizeof(Observer));
        observer->id = i;
        observer->update = updateObserver;
        attach(subject, observer);
    }

    int randomValue = rand() % 100;
    notify(subject, randomValue);

    Observer* current = subject->observers;
    while (current != NULL) {
        Observer* next = current->next;
        free(current);
        current = next;
    }
    free(subject);

    return 0;
}