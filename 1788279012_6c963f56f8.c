#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
#define MAX_OBSERVERS 10

typedef struct Observer {
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer observers[MAX_OBSERVERS];
    int count;
    int value;
} Subject;

void addObserver(Subject* subject, Observer observer) {
    if (subject->count < MAX_OBSERVERS) {
        subject->observers[subject->count++] = observer;
    }
}

void notifyObservers(Subject* subject) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i].update(subject->value);
    }
}

void setValue(Subject* subject, int value) {
    subject->value = value;
    notifyObservers(subject);
}

// Concrete Observer
void printValue(int value) {
    printf("Value is: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.count = 0;

    Observer observer1 = {printValue};
    Observer observer2 = {printValue};

    addObserver(&subject, observer1);
    addObserver(&subject, observer2);

    int randomValue = rand() % 100;
    setValue(&subject, randomValue);

    return 0;
}