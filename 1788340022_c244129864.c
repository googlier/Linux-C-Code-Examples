#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

typedef void (*UpdateCallback)(Subject*, Observer*);

struct Observer {
    UpdateCallback update;
    struct Observer* next;
};

struct Subject {
    Observer* observers;
    int value;
};

void notify(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(subject, observer);
        observer = observer->next;
    }
}

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void removeObserver(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* previous = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (previous == NULL) {
                subject->observers = current->next;
            } else {
                previous->next = current->next;
            }
            break;
        }
        previous = current;
        current = current->next;
    }
}

void updateObserver(Subject* subject, Observer* observer) {
    observer->update(subject, observer);
}

void displayValue(Subject* subject, Observer* observer) {
    printf("Current Value: %d\n", subject->value);
}

int main() {
    srand(time(NULL));

    Subject subject = {NULL, 0};
    Observer observer1 = {displayValue, NULL};
    Observer observer2 = {displayValue, NULL};

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    for (int i = 0; i < 5; i++) {
        subject.value = rand() % 100;
        notify(&subject);
        sleep(1);
    }

    removeObserver(&subject, &observer1);
    removeObserver(&subject, &observer2);

    return 0;
}