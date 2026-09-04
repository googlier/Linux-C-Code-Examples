#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton* instance = NULL;
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instanceCount++;
    }

    return instance;
}

// Observer Design Pattern
typedef struct Observer Observer;
typedef void (*UpdateCallback)(int value);

struct Observer {
    UpdateCallback callback;
    Observer* next;
};

typedef struct {
    Observer* head;
} Subject;

void SubjectRegister(Subject* subject, Observer* observer) {
    observer->next = subject->head;
    subject->head = observer;
}

void SubjectNotify(Subject* subject, int value) {
    Observer* observer = subject->head;
    while (observer != NULL) {
        observer->callback(value);
        observer = observer->next;
    }
}

void ObserverUpdate(int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject = { NULL };
    Observer observer = { ObserverUpdate, NULL };

    SubjectRegister(&subject, &observer);

    Singleton* singleton = SingletonGetInstance();
    SubjectNotify(&subject, singleton->value);

    return 0;
}