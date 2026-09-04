#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Observer Pattern Implementation
typedef struct Observer {
    int id;
    struct Observer* next;
    void (*update)(int);
} Observer;

Observer* observers = NULL;

void addObserver(Observer* observer) {
    observer->next = observers;
    observers = observer;
}

void notifyObservers(int data) {
    Observer* current = observers;
    while (current != NULL) {
        current->update(data);
        current = current->next;
    }
}

void updateObserver(int data) {
    printf("Observer %d received data: %d\n", this->id, data);
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;

    Singleton* singleton = getInstance(randomData);
    printf("Singleton Data: %d\n", singleton->data);

    Observer observer1 = {1, NULL, updateObserver};
    Observer observer2 = {2, NULL, updateObserver};

    addObserver(&observer1);
    addObserver(&observer2);

    notifyObservers(randomData);

    return 0;
}