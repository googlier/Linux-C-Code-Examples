```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.value = rand() % MAX_VALUE;
        instance.instance = &instance;
    }
    return instance.instance;
}

// Observer Design Pattern
typedef void (*Callback)(int);

typedef struct Observer {
    Callback callback;
    struct Observer* next;
} Observer;

Observer* createObserver(Callback cb) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->callback = cb;
    observer->next = NULL;
    return observer;
}

void addObserver(Observer** head, Callback cb) {
    Observer* observer = createObserver(cb);
    observer->next = *head;
    *head = observer;
}

void notifyObservers(Observer* head, int value) {
    while (head != NULL) {
        head->callback(value);
        head = head->next;
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Observer* observers = NULL;
    addObserver(&observers, (Callback)printf);

    notifyObservers(observers, singleton->value);

    return 0;
}
```