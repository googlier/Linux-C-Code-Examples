#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton {
    int data;
    struct Singleton *instance;
} singleton_instance;

struct Singleton* getSingletonInstance() {
    if (singleton_instance.instance == NULL) {
        singleton_instance.instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        singleton_instance.data = rand() % 100;
    }
    return &singleton_instance;
}

// Observer Design Pattern
struct Observer {
    void (*update)(int);
    struct Observer *next;
};

struct Subject {
    int state;
    struct Observer *observers;
};

void addObserver(struct Subject *subject, struct Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(struct Subject *subject) {
    struct Observer *current = subject->observers;
    while (current != NULL) {
        current->update(subject->state);
        current = current->next;
    }
}

void updateObserver(int data) {
    printf("Observer received data: %d\n", data);
}

int main() {
    srand(time(NULL));

    struct Subject subject = {0, NULL};
    struct Observer observer = {updateObserver, NULL};

    addObserver(&subject, &observer);

    for (int i = 0; i < 5; i++) {
        subject.state = rand() % 100;
        notifyObservers(&subject);
    }

    return 0;
}