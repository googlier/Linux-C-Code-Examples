#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Observer Pattern
typedef struct Observer {
    int value;
    struct Observer *next;
} Observer;

typedef struct Subject {
    int value;
    Observer *observers;
} Subject;

void addObserver(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject *subject) {
    Observer *current = subject->observers;
    while (current != NULL) {
        current->value = subject->value;
        current = current->next;
    }
}

void updateValue(Subject *subject, int value) {
    subject->value = value;
    notifyObservers(subject);
}

int main() {
    srand(time(NULL));
    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Subject subject;
    subject.value = 0;
    subject.observers = NULL;

    Observer observer1;
    Observer observer2;

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    updateValue(&subject, 42);
    printf("Observer 1 Value: %d\n", observer1.value);
    printf("Observer 2 Value: %d\n", observer2.value);

    updateValue(&subject, 99);
    printf("Observer 1 Value: %d\n", observer1.value);
    printf("Observer 2 Value: %d\n", observer2.value);

    return 0;
}