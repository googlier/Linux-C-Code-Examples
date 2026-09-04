#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Observer Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(struct Observer*, int);
} Observer;

void notifyObservers(Observer* head, int newValue) {
    Observer* current = head;
    while (current != NULL) {
        current->update(current, newValue);
        current = current->next;
    }
}

void updateValue(Observer* observer, int newValue) {
    printf("New value received: %d\n", newValue);
}

int main() {
    srand(time(0));

    int randomValue = rand() % 100;
    Singleton* singletonInstance = getInstance(randomValue);
    printf("Singleton instance value: %d\n", singletonInstance->value);

    Observer* observer1 = (Observer*)malloc(sizeof(Observer));
    observer1->update = updateValue;
    observer1->next = NULL;

    Observer* observer2 = (Observer*)malloc(sizeof(Observer));
    observer2->update = updateValue;
    observer2->next = observer1;

    notifyObservers(observer2, randomValue + 10);

    free(singletonInstance);
    free(observer1);
    free(observer2);

    return 0;
}