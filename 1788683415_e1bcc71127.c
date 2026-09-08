#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Pattern Implementation
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % MAX;
    }
    return instance;
}

// Observer Pattern Implementation
typedef struct Observer {
    int (*update)(struct Observer*);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int state;
    Observer* first;
} Subject;

void registerObserver(Subject* subject, Observer* observer) {
    observer->next = subject->first;
    subject->first = observer;
}

void notifyObservers(Subject* subject) {
    Observer* observer = subject->first;
    while (observer != NULL) {
        observer->update(observer);
        observer = observer->next;
    }
}

int updateData(Observer* observer) {
    Singleton* singleton = getInstance();
    printf("Observer updated with data: %d\n", singleton->data);
    return 0;
}

int main() {
    srand(time(NULL));

    Subject subject = {0, NULL};
    Observer observers[5];
    for (int i = 0; i < 5; i++) {
        observers[i].update = updateData;
        observers[i].next = NULL;
        registerObserver(&subject, &observers[i]);
    }

    subject.state = 1;
    notifyObservers(&subject);

    for (int i = 0; i < 5; i++) {
        free(&observers[i]);
    }
    free(&subject);

    return 0;
}