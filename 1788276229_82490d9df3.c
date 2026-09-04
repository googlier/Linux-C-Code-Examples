#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int *instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = 0;
    }
    return instance;
}

// Observer Pattern
typedef struct Observer {
    int value;
    struct Observer *next;
} Observer;

Observer* createObserver(int value) {
    Observer *observer = (Observer*)malloc(sizeof(Observer));
    observer->value = value;
    observer->next = NULL;
    return observer;
}

void addObserver(Observer *observer) {
    if (observer == NULL) return;
    if (*getInstance() == 0) {
        *getInstance() = observer->value;
    }
    else {
        Observer *current = getInstance();
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = observer;
    }
}

void printObservers() {
    Observer *observer = getInstance();
    printf("Observers: ");
    while (observer != NULL) {
        printf("%d ", observer->value);
        observer = observer->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int numObservers = rand() % 10 + 1;
    for (int i = 0; i < numObservers; i++) {
        int value = rand() % 100;
        Observer *observer = createObserver(value);
        addObserver(observer);
    }
    printObservers();
    return 0;
}