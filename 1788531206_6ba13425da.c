#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        srand(time(NULL));
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int value;
    Observer* observers;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(subject->value);
        observer = observer->next;
    }
}

void updateObserver(int value) {
    printf("Observer updated with value: %d\n", value);
}

int main() {
    Subject subject;
    subject.observers = NULL;

    Observer observer1 = { updateObserver, NULL };
    Observer observer2 = { updateObserver, NULL };

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    subject.value = 42;
    notifyObservers(&subject);

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    return 0;
}