#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Observer Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer* observers;
    int value;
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
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(subject->value);
        current = current->next;
    }
}

void updateObserver(int newValue) {
    printf("Value updated: %d\n", newValue);
}

int main() {
    srand(time(NULL));
    Subject subject = {NULL, 0};
    Observer observer = {NULL, updateObserver};

    addObserver(&subject, &observer);

    for (int i = 0; i < 10; i++) {
        subject.value = rand() % MAX_NUM;
        notifyObservers(&subject);
        sleep(1);
    }

    removeObserver(&subject, &observer);

    return 0;
}