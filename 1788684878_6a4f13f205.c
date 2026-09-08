#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Observer pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Subject*, int);
    Observer* next;
};

struct Subject {
    int value;
    Observer* observers;
};

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(subject, subject->value);
        observer = observer->next;
    }
}

void updateObserver(Subject* subject, int newValue) {
    subject->value = newValue;
    notifyObservers(subject);
}

void observerCallback(Subject* subject, int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject = {0, NULL};
    Observer observer = {observerCallback, NULL};

    addObserver(&subject, &observer);

    for (int i = 0; i < SIZE; i++) {
        int newValue = rand() % 100;
        updateObserver(&subject, newValue);
        sleep(1);
    }

    return 0;
}