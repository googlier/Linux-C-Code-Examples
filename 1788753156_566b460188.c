#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    int number;
} NumberFactory;

NumberFactory* createNumber(int number) {
    NumberFactory* factory = (NumberFactory*)malloc(sizeof(NumberFactory));
    factory->number = number;
    return factory;
}

// Observer Design Pattern
typedef struct Observer Observer;
typedef void (*UpdateCallback)(Observer* observer, int newValue);

typedef struct {
    UpdateCallback callback;
    int value;
} Observer;

void addObserver(Observer* observer, UpdateCallback callback) {
    observer->callback = callback;
}

void updateObservers(Observer* observers, int count, int newValue) {
    for (int i = 0; i < count; i++) {
        observers[i].callback(&observers[i], newValue);
    }
}

void observerCallback(Observer* observer, int newValue) {
    observer->value = newValue;
    printf("Observer value updated to: %d\n", observer->value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    NumberFactory* factory = createNumber(rand() % 100);
    printf("Number from factory: %d\n", factory->number);

    Observer observers[3];
    addObserver(&observers[0], observerCallback);
    addObserver(&observers[1], observerCallback);
    addObserver(&observers[2], observerCallback);

    int newValue = rand() % 100;
    updateObservers(observers, 3, newValue);

    return 0;
}