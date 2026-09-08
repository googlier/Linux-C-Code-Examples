#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

void notifyObservers(Observer *observers, int value) {
    while (observers != NULL) {
        observers->update(value);
        observers = observers->next;
    }
}

// Subject Pattern
typedef struct Subject {
    int value;
    Observer *observers;
} Subject;

void attach(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(Subject *subject, Observer *observer) {
    Observer *current = subject->observers;
    Observer *prev = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->observers = current->next;
            } else {
                prev->next = current->next;
            }
            break;
        }
        prev = current;
        current = current->next;
    }
}

void setValue(Subject *subject, int value) {
    subject->value = value;
    notifyObservers(subject->observers, value);
}

// Concrete Observer
void updateValue(int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Subject subject;
    subject.value = 0;
    subject.observers = NULL;

    Observer observer1;
    observer1.update = updateValue;
    observer1.next = NULL;

    Observer observer2;
    observer2.update = updateValue;
    observer2.next = NULL;

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    setValue(&subject, 10);
    setValue(&subject, 20);

    detach(&subject, &observer1);

    setValue(&subject, 30);

    return 0;
}