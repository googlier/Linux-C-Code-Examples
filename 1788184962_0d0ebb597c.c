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
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer*);
    Subject* subject;
    Observer* next;
};

struct Subject {
    Observer* observers;
};

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    observer->subject = subject;
    subject->observers = observer;
}

void notifyObservers(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer) {
        observer->update(observer);
        observer = observer->next;
    }
}

void updateObserver(Observer* observer) {
    Singleton* instance = getInstance();
    printf("Observer: New value is %d\n", instance->value);
}

int main() {
    srand(time(NULL));

    Subject subject = {NULL};
    Observer observer1 = {updateObserver, &subject, NULL};
    Observer observer2 = {updateObserver, &subject, NULL};

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    notifyObservers(&subject);

    return 0;
}