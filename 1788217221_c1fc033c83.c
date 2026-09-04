#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton instances[MAX_INSTANCES];
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instances[instanceCount].data = data;
        instanceCount++;
        return &instances[0];
    }
    return NULL;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

void notifyObservers(Observer* observers, int data) {
    Observer* current = observers;
    while (current != NULL) {
        current->update(data);
        current = current->next;
    }
}

void addObserver(Observer* observers, Observer* newObserver) {
    Observer* current = observers;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = newObserver;
}

void updateObserver(Observer* observer, int data) {
    printf("Observer received data: %d\n", data);
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;

    Singleton* singletonInstance = getInstance(randomData);
    if (singletonInstance != NULL) {
        printf("Singleton data: %d\n", singletonInstance->data);
    } else {
        printf("Singleton instance limit reached\n");
    }

    Observer observer1 = {updateObserver, NULL};
    Observer observer2 = {updateObserver, NULL};

    Observer* observers = &observer1;
    addObserver(observers, &observer2);

    notifyObservers(observers, randomData);

    return 0;
}