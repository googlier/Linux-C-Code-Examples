#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        srand(time(NULL));
        instance.data = rand() % 100;
    }
    return instance.instance;
}

// Observer Design Pattern
typedef struct Observer {
    int (*update)(struct Observer*);
    struct Observer* next;
} Observer;

void notifyObservers(Observer* observers, int value) {
    while (observers != NULL) {
        observers->update(observers);
        observers = observers->next;
    }
}

// Observer Implementation
int updateObserver(Observer* observer) {
    Singleton* singleton = getInstance();
    printf("Observer updated with data: %d\n", singleton->data);
    return 0;
}

// Main Function
int main() {
    Observer observers[5];
    for (int i = 0; i < 5; i++) {
        observers[i].update = updateObserver;
        observers[i].next = i < 4 ? &observers[i + 1] : NULL;
    }

    notifyObservers(observers, 42);

    return 0;
}