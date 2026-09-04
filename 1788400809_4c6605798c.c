#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int data;
    Observer* observers;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(subject->data);
        observer = observer->next;
    }
}

void updateObserver(int newData) {
    printf("Observer received data: %d\n", newData);
}

int main() {
    srand(time(NULL));
    struct Subject subject = {0, NULL};
    Observer observer = {updateObserver, NULL};

    addObserver(&subject, &observer);

    for (int i = 0; i < 5; i++) {
        subject.data = rand() % 100;
        notifyObservers(&subject);
    }

    return 0;
}