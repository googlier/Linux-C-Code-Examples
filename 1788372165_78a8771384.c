#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        instance->data = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Observer Pattern
typedef struct Observer Observer;
struct Observer {
    void (*update)(int);
    Observer* next;
};

typedef struct Subject Subject;
struct Subject {
    int state;
    Observer* observers;
};

void addObserver(Subject* subject, Observer* observer) {
    if (subject->observers == NULL) {
        subject->observers = observer;
    } else {
        Observer* current = subject->observers;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = observer;
    }
}

void removeObserver(Subject* subject, Observer* observer) {
    if (subject->observers == observer) {
        subject->observers = observer->next;
    } else {
        Observer* current = subject->observers;
        while (current->next != NULL && current->next != observer) {
            current = current->next;
        }
        if (current->next != NULL) {
            current->next = observer->next;
        }
    }
}

void notifyObservers(Subject* subject) {
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(subject->state);
        current = current->next;
    }
}

void update(Subject* subject) {
    printf("Observer received update: %d\n", subject->state);
}

int main() {
    srand(time(NULL));

    Subject* subject = (Subject*) malloc(sizeof(Subject));
    subject->state = 0;
    subject->observers = NULL;

    Observer* observer1 = (Observer*) malloc(sizeof(Observer));
    observer1->update = update;
    observer1->next = NULL;

    Observer* observer2 = (Observer*) malloc(sizeof(Observer));
    observer2->update = update;
    observer2->next = NULL;

    addObserver(subject, observer1);
    addObserver(subject, observer2);

    for (int i = 0; i < 5; i++) {
        subject->state = rand() % 100;
        notifyObservers(subject);
    }

    removeObserver(subject, observer1);
    removeObserver(subject, observer2);

    freeInstance();
    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}