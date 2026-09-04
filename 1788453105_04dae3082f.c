#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Pattern
typedef struct {
    void (*create)(int*);
} Shape;

void createCircle(int *value) {
    *value = 1;
}

void createSquare(int *value) {
    *value = 2;
}

Shape shapes[2] = {
    {createCircle},
    {createSquare}
};

// Observer Pattern
typedef struct {
    void (*update)(int);
} Observer;

void notifyObservers(int value, Observer observers[], int count) {
    for (int i = 0; i < count; i++) {
        observers[i].update(value);
    }
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    int value;
    shapes[choice].create(&value);

    Singleton *singleton = getInstance();
    singleton->value = value;

    Observer observers[2];
    observers[0].update = printf;
    observers[1].update = puts;

    notifyObservers(value, observers, 2);

    return 0;
}