#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Observer Design Pattern
typedef struct {
    void (*update)(int);
} Observer;

void addObserver(Observer* observer, void (*callback)(int)) {
    observer->update = callback;
}

void notifyObservers(int value) {
    for (int i = 0; i < 10; i++) {
        Observer* observer = malloc(sizeof(Observer));
        addObserver(observer, [value](int value) {
            printf("Observer %d received value: %d\n", i, value);
        });
        observer->update(value);
    }
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    notifyObservers(singleton->value);
    return 0;
}