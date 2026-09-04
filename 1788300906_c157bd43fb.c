#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

void setValue(int val) {
    getInstance()->value = val;
}

int getValue() {
    return getInstance()->value;
}

// Observer Design Pattern
typedef struct Observer {
    int (*update)(int);
    struct Observer *next;
} Observer;

Observer* createObserver(int (*updateFunc)(int)) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->update = updateFunc;
    observer->next = NULL;
    return observer;
}

void addObserver(Observer* observer) {
    static Observer* head = NULL;
    if (head == NULL) {
        head = observer;
    } else {
        Observer* current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = observer;
    }
}

void notifyObservers(int newValue) {
    Observer* current = head;
    while (current != NULL) {
        current->update(newValue);
        current = current->next;
    }
}

int updateValue(int newValue) {
    printf("Value updated to: %d\n", newValue);
    return newValue;
}

int main() {
    srand(time(NULL));
    setValue(rand() % 100);

    Observer* observer1 = createObserver(updateValue);
    addObserver(observer1);

    setValue(rand() % 100);

    return 0;
}