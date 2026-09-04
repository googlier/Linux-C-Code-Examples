#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    int (*setData)(int);
    int (*getData)(void);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, 0, 0};
    static int initialized = 0;
    if (!initialized) {
        instance.setData = &setData;
        instance.getData = &getData;
        initialized = 1;
    }
    return &instance;
}

int setData(int value) {
    getInstance()->data = value;
    return getInstance()->data;
}

int getData(void) {
    return getInstance()->data;
}

// Observer Pattern
typedef struct Observer {
    int value;
    struct Observer* next;
} Observer;

typedef struct {
    Observer* head;
    void (*addObserver)(Observer*);
    void (*removeObserver)(Observer*);
    void (*notifyObservers)(int);
} Subject;

void addObserver(Observer* observer) {
    Observer* current = getInstance()->head;
    if (current == NULL) {
        getInstance()->head = observer;
        observer->next = NULL;
    } else {
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = observer;
        observer->next = NULL;
    }
}

void removeObserver(Observer* observer) {
    Observer* current = getInstance()->head;
    if (current == NULL) {
        return;
    }
    if (current == observer) {
        getInstance()->head = current->next;
        return;
    }
    while (current->next != NULL) {
        if (current->next == observer) {
            current->next = observer->next;
            return;
        }
        current = current->next;
    }
}

void notifyObservers(int value) {
    Observer* current = getInstance()->head;
    while (current != NULL) {
        current->value = value;
        current = current->next;
    }
}

int main() {
    srand(time(0));

    Subject* subject = getInstance();
    Observer* observer1 = (Observer*)malloc(sizeof(Observer));
    Observer* observer2 = (Observer*)malloc(sizeof(Observer));

    addObserver(observer1);
    addObserver(observer2);

    int randomValue = rand() % 100;
    subject->notifyObservers(randomValue);

    printf("Observer 1 Value: %d\n", observer1->value);
    printf("Observer 2 Value: %d\n", observer2->value);

    removeObserver(observer1);
    removeObserver(observer2);

    free(observer1);
    free(observer2);

    return 0;
}