#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    Observer *observers;
    int data;
} Subject;

void addObserver(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject *subject) {
    Observer *observer = subject->observers;
    while (observer != NULL) {
        observer->update(subject->data);
        observer = observer->next;
    }
}

// Concrete Observer
void displayData(int data) {
    printf("Data: %d\n", data);
}

// Concrete Subject
void setData(Subject *subject, int data) {
    subject->data = data;
    notifyObservers(subject);
}

int main() {
    srand(time(NULL));
    Subject subject = {NULL, 0};
    Observer observer1 = {displayData, NULL};
    Observer observer2 = {displayData, NULL};

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    for (int i = 0; i < 5; i++) {
        setData(&subject, rand() % 100);
        sleep(1);
    }

    return 0;
}