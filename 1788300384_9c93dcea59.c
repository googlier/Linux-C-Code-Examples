#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton* nextInstance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->nextInstance = NULL;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

void updateData(int data) {
    Observer* current = observerList;
    while (current != NULL) {
        current->update(data);
        current = current->next;
    }
}

void addObserver(Observer* observer) {
    observer->next = observerList;
    observerList = observer;
}

Observer* createObserver(void (*updateFunc)(int)) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->update = updateFunc;
    return observer;
}

Observer* observerList = NULL;

// Main Function
int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    singleton->data = rand() % 100;

    printf("Singleton Data: %d\n", singleton->data);

    Observer* observer1 = createObserver(updateData);
    Observer* observer2 = createObserver(updateData);

    addObserver(observer1);
    addObserver(observer2);

    singleton->data = rand() % 100;
    printf("Updated Singleton Data: %d\n", singleton->data);

    free(singleton);
    free(observer1);
    free(observer2);

    return 0;
}