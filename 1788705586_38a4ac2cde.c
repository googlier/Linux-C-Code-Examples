#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(int value);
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

void removeObserver(Subject *subject, Observer *observer) {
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

void notifyObservers(Subject *subject) {
    Observer *observer = subject->observers;
    while (observer != NULL) {
        observer->update(subject->value);
        observer = observer->next;
    }
}

void updateValue(Subject *subject, int newValue) {
    subject->value = newValue;
    notifyObservers(subject);
}

// Random Number Generator
int generateRandomNumber(int lower, int upper) {
    srand(time(0));
    return (rand() % (upper - lower + 1)) + lower;
}

// Observer Implementation
void printValue(int value) {
    printf("New Value: %d\n", value);
}

int main() {
    Subject subject = {0, NULL};
    Observer observer1 = {printValue, NULL};
    Observer observer2 = {printValue, NULL};

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    int randomValue = generateRandomNumber(1, 100);
    updateValue(&subject, randomValue);

    removeObserver(&subject, &observer1);

    randomValue = generateRandomNumber(1, 100);
    updateValue(&subject, randomValue);

    return 0;
}