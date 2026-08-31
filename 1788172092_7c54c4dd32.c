#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Observer design pattern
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
    printf("Observer received value: %d\n", value);
}

// Main program
int main() {
    srand(time(NULL));

    Subject subject;
    subject.value = 0;
    subject.observers = NULL;

    Observer observer1 = {updateObserver, NULL};
    Observer observer2 = {updateObserver, NULL};

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    subject.value = getInstance()->value;
    notifyObservers(&subject);

    return 0;
}