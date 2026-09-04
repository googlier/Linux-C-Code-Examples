#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_NUMBERS 10

typedef struct _Singleton {
    int numbers[MAX_NUMBERS];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.count == 0) {
        for (int i = 0; i < MAX_NUMBERS; i++) {
            instance.numbers[i] = rand() % 100;
        }
        instance.count = 1;
    }
    return &instance;
}

// Observer Pattern
typedef struct _Observer {
    int number;
    struct _Observer* next;
} Observer;

Observer* createObserver(int number) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->number = number;
    observer->next = NULL;
    return observer;
}

void addObserver(Observer** head, int number) {
    Observer* newObserver = createObserver(number);
    if (*head == NULL) {
        *head = newObserver;
    } else {
        Observer* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newObserver;
    }
}

void printObservers(Observer* head) {
    Observer* temp = head;
    while (temp != NULL) {
        printf("%d ", temp->number);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    Observer* observers = NULL;

    for (int i = 0; i < 5; i++) {
        int randomIndex = rand() % MAX_NUMBERS;
        int randomNumber = singleton->numbers[randomIndex];
        addObserver(&observers, randomNumber);
    }

    printObservers(observers);

    Observer* temp;
    while (observers != NULL) {
        temp = observers;
        observers = observers->next;
        free(temp);
    }

    return 0;
}