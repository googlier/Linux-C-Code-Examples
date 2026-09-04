#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_ITEMS 100

typedef struct {
    int data[MAX_ITEMS];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.count == 0) {
        srand(time(NULL));
        for (int i = 0; i < MAX_ITEMS; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.count = 1;
    }
    return &instance;
}

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(void*, int);
    Observer* next;
};

struct Subject {
    Observer* observers;
};

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notify(Subject* subject, int value) {
    Observer* observer = subject->observers;
    while (observer) {
        observer->update(observer, value);
        observer = observer->next;
    }
}

void observerUpdate(void* observer, int value) {
    printf("Observer received value: %d\n", value);
}

// Problem: Implement a program that generates a random number between 1 and 100 every second and notifies observers with the new value

int main() {
    Subject subject;
    subject.observers = NULL;

    Observer observer;
    observer.update = observerUpdate;

    addObserver(&subject, &observer);

    while (1) {
        int value = rand() % 100 + 1;
        notify(&subject, value);
        sleep(1);
    }

    return 0;
}