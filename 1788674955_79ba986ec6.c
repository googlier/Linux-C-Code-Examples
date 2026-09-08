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
            break;
        }
        prev = current;
        current = current->next;
    }
}

void notifyObservers(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(subject->value);
        observer = observer->next;
    }
}

// Subject's update function
void subjectUpdate(Subject* subject, int newValue) {
    subject->value = newValue;
    notifyObservers(subject);
}

// Observer's update function
void observerUpdate(int value) {
    printf("Received value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject = {0, NULL};
    Observer observer1 = {observerUpdate, NULL};
    Observer observer2 = {observerUpdate, NULL};

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    for (int i = 0; i < 10; i++) {
        int randomValue = rand() % 100;
        subjectUpdate(&subject, randomValue);
    }

    removeObserver(&subject, &observer1);
    subjectUpdate(&subject, 999);

    return 0;
}