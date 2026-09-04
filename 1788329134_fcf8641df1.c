#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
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
    while (current) {
        current->update(subject->value);
        current = current->next;
    }
}

void setValue(Subject *subject, int value) {
    subject->value = value;
    notifyObservers(subject);
}

void updateObserver(Observer *observer, int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject = {0, NULL};

    Observer observer1 = {updateObserver, NULL};
    Observer observer2 = {updateObserver, NULL};
    Observer observer3 = {updateObserver, NULL};

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);
    addObserver(&subject, &observer3);

    for (int i = 0; i < 5; i++) {
        setValue(&subject, rand() % 100);
    }

    return 0;
}