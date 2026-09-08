#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int value;
    Observer* observers;
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notify(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(subject->value);
        observer = observer->next;
    }
}

void updateObserver(Observer* observer, int value) {
    printf("Value updated to: %d\n", value);
}

// Strategy Pattern
typedef void (*Strategy)(int*);

void strategyA(int* value) {
    *value += 10;
}

void strategyB(int* value) {
    *value -= 5;
}

void performStrategy(Strategy strategy, int* value) {
    strategy(value);
}

int main() {
    srand(time(NULL));

    Subject subject = {0, NULL};
    Observer observer1 = {updateObserver, NULL};
    Observer observer2 = {updateObserver, NULL};

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    int value = rand() % 100;
    subject.value = value;
    notify(&subject);

    Strategy strategy = rand() % 2 == 0 ? strategyA : strategyB;
    performStrategy(strategy, &subject.value);
    notify(&subject);

    return 0;
}