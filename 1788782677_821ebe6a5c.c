#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer Observer;
typedef void (*UpdateFunc)(void*, int);

struct Observer {
    UpdateFunc update;
    Observer* next;
};

void addObserver(Observer* head, Observer* observer) {
    if (head->next == NULL) {
        head->next = observer;
    } else {
        Observer* current = head->next;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = observer;
    }
}

void notifyObservers(Observer* head, int value) {
    Observer* current = head->next;
    while (current != NULL) {
        current->update(current, value);
        current = current->next;
    }
}

// Subject Interface
typedef struct Subject Subject;
typedef void (*AttachFunc)(Subject*, Observer*);
typedef void (*DetachFunc)(Subject*, Observer*);

struct Subject {
    AttachFunc attach;
    DetachFunc detach;
    Observer* observers;
};

void attach(Subject* subject, Observer* observer) {
    addObserver(subject->observers, observer);
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->observers->next;
    Observer* previous = subject->observers;
    while (current != NULL) {
        if (current == observer) {
            previous->next = current->next;
            break;
        }
        previous = current;
        current = current->next;
    }
}

Subject* createSubject() {
    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->observers = (Observer*)malloc(sizeof(Observer));
    subject->observers->update = NULL;
    subject->observers->next = NULL;
    subject->attach = attach;
    subject->detach = detach;
    return subject;
}

// Concrete Observer
void displayUpdate(void* context, int value) {
    printf("Value updated to %d\n", value);
}

Observer* createObserver() {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->update = displayUpdate;
    observer->next = NULL;
    return observer;
}

int main() {
    srand(time(NULL));
    Subject* subject = createSubject();
    Observer* observer1 = createObserver();
    Observer* observer2 = createObserver();

    subject->attach(subject, observer1);
    subject->attach(subject, observer2);

    int randomValue = rand() % 100;
    notifyObservers(subject->observers, randomValue);

    subject->detach(subject, observer1);

    randomValue = rand() % 100;
    notifyObservers(subject->observers, randomValue);

    free(subject->observers);
    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}