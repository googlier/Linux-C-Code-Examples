#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct {
    int data;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    static int created = 0;
    if (!created) {
        instance[0].data = rand() % 100;
        instance[0].count = 1;
        created = 1;
    } else {
        instance[0].count++;
    }
    return &instance[0];
}

// Observer Design Pattern
typedef struct Observer {
    int id;
    struct Observer* next;
    void (*update)(int);
} Observer;

typedef struct Subject {
    int data;
    Observer* observers;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject* subject, int newData) {
    subject->data = newData;
    for (Observer* observer = subject->observers; observer != NULL; observer = observer->next) {
        observer->update(newData);
    }
}

void observerUpdate(int newData) {
    printf("Observer received data: %d\n", newData);
}

int main() {
    srand(time(NULL));

    Subject subject = {0, NULL};
    Observer observer1 = {1, NULL, observerUpdate};
    Observer observer2 = {2, NULL, observerUpdate};

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    for (int i = 0; i < 5; i++) {
        int newData = rand() % 100;
        notifyObservers(&subject, newData);
        printf("Singleton data: %d, Count: %d\n", getInstance()->data, getInstance()->count);
    }

    return 0;
}