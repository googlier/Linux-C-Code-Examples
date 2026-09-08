#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getSingleton() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(struct Observer*, int);
    struct Observer* next;
} Observer;

Observer* createObserver(void (*update)(Observer*, int)) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->update = update;
    observer->next = NULL;
    return observer;
}

void addObserver(Observer** head, Observer* observer) {
    if (*head == NULL) {
        *head = observer;
    } else {
        Observer* current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = observer;
    }
}

void notifyObservers(Observer* head, int newValue) {
    Observer* current = head;
    while (current != NULL) {
        current->update(current, newValue);
        current = current->next;
    }
}

void updateValue(Observer* observer, int newValue) {
    printf("Observer received value: %d\n", newValue);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getSingleton();
    printf("Singleton value: %d\n", singleton->value);

    Observer* observer1 = createObserver(updateValue);
    Observer* observer2 = createObserver(updateValue);

    addObserver(&observer1, observer2);

    notifyObservers(observer1, singleton->value + 10);

    free(observer1);
    free(observer2);

    return 0;
}