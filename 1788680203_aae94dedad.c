#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer* observers[10];
    int count;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    subject->observers[subject->count++] = observer;
}

void notifyObservers(Subject* subject, int value) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(value);
    }
}

void updateValue(Observer* observer, int value) {
    printf("Observed value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.count = 0;

    Observer observer1 = {updateValue};
    Observer observer2 = {updateValue};

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    int randomValue = rand() % 100;
    notifyObservers(&subject, randomValue);

    return 0;
}