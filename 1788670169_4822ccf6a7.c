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

// Observer Design Pattern
typedef struct Observer Observer;
struct Observer {
    void (*update)(int);
    Observer* next;
};

void addObserver(Observer** head, Observer* newObserver) {
    if (*head == NULL) {
        *head = newObserver;
    } else {
        Observer* current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newObserver;
    }
}

void notifyObservers(Observer* head, int newValue) {
    Observer* current = head;
    while (current != NULL) {
        current->update(newValue);
        current = current->next;
    }
}

void observerUpdate(int newValue) {
    printf("Observer received new value: %d\n", newValue);
}

int main() {
    srand(time(NULL));
    
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    
    Observer* observers = NULL;
    Observer* observer1 = (Observer*)malloc(sizeof(Observer));
    observer1->update = observerUpdate;
    observer1->next = NULL;
    addObserver(&observers, observer1);
    
    Observer* observer2 = (Observer*)malloc(sizeof(Observer));
    observer2->update = observerUpdate;
    observer2->next = NULL;
    addObserver(&observers, observer2);
    
    int newValue = rand() % 100;
    notifyObservers(observers, newValue);
    
    free(observer1);
    free(observer2);
    
    return 0;
}