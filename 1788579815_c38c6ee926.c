#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Pattern
static int* singletonInstance = NULL;

int* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (int*)malloc(ARRAY_SIZE * sizeof(int));
        srand(time(0));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            singletonInstance[i] = rand() % 100;
        }
    }
    return singletonInstance;
}

// Observer Pattern
typedef struct Observer {
    int (*update)(int);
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

void removeObserver(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* prev = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->observers = current->next;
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

void notifyObservers(Subject* subject) {
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(subject->value);
        current = current->next;
    }
}

int updateValue(Subject* subject, int value) {
    subject->value = value;
    notifyObservers(subject);
    return 0;
}

int printValue(int value) {
    printf("Value: %d\n", value);
    return 0;
}

int main() {
    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->observers = NULL;
    subject->value = 0;

    Observer* observer1 = (Observer*)malloc(sizeof(Observer));
    observer1->update = printValue;
    observer1->next = NULL;

    Observer* observer2 = (Observer*)malloc(sizeof(Observer));
    observer2->update = printValue;
    observer2->next = NULL;

    addObserver(subject, observer1);
    addObserver(subject, observer2);

    updateValue(subject, 42);

    removeObserver(subject, observer1);

    updateValue(subject, 84);

    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}