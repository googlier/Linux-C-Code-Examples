#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

void notifyObservers(int value) {
    Observer *observer = getInstance()->next;
    while (observer) {
        observer->update(value);
        observer = observer->next;
    }
}

void addObserver(Observer *observer) {
    observer->next = getInstance()->next;
    getInstance()->next = observer;
}

void removeObserver(Observer *observer) {
    Observer *prev = getInstance()->next;
    Observer *current = getInstance()->next->next;
    while (current) {
        if (current == observer) {
            prev->next = current->next;
            free(current);
            break;
        }
        prev = current;
        current = current->next;
    }
}

void updateObserver(int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Observer observer;
    observer.update = updateObserver;

    addObserver(&observer);

    int newValue = rand() % 100;
    notifyObservers(newValue);

    removeObserver(&observer);

    return 0;
}