#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(int);
} Observer;

void notifyObservers(Observer *observers, int value) {
    Observer *current = observers;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

void addObserver(Observer **observers, void (*update)(int)) {
    Observer *newObserver = (Observer *)malloc(sizeof(Observer));
    newObserver->update = update;
    newObserver->next = *observers;
    *observers = newObserver;
}

void removeObserver(Observer **observers, void (*update)(int)) {
    Observer *current = *observers;
    Observer *prev = NULL;
    while (current != NULL) {
        if (current->update == update) {
            if (prev == NULL) {
                *observers = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }
}

// Subject Pattern
typedef struct Subject {
    Observer *observers;
    int value;
} Subject;

void subjectSetValue(Subject *subject, int newValue) {
    subject->value = newValue;
    notifyObservers(subject->observers, newValue);
}

void subjectAddObserver(Subject *subject, void (*update)(int)) {
    addObserver(&subject->observers, update);
}

void subjectRemoveObserver(Subject *subject, void (*update)(int)) {
    removeObserver(&subject->observers, update);
}

// Update Function
void updateFunction(int value) {
    printf("Received value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject = {NULL, 0};

    void (*updatePtr)(int) = updateFunction;

    subjectAddObserver(&subject, updatePtr);

    for (int i = 0; i < 5; i++) {
        subjectSetValue(&subject, rand() % 100);
        sleep(1);
    }

    subjectRemoveObserver(&subject, updatePtr);

    return 0;
}