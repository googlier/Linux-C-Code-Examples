#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;

    static struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = (struct Singleton*) malloc(sizeof(struct Singleton));
            instance->data = rand() % MAX_NUM;
        }
        return instance;
    }

    int getData() {
        return data;
    }
};

struct Singleton* Singleton::instance = NULL;

// Strategy Design Pattern
typedef void (*Strategy)(int);

void strategyA(int num) {
    printf("Strategy A: %d\n", num * num);
}

void strategyB(int num) {
    printf("Strategy B: %d\n", num + num);
}

Strategy getStrategy(char choice) {
    switch (choice) {
        case 'A':
            return strategyA;
        case 'B':
            return strategyB;
        default:
            return NULL;
    }
}

int main() {
    srand(time(NULL));
    struct Singleton* singleton = Singleton::getInstance();
    int data = singleton->getData();
    printf("Singleton Data: %d\n", data);

    char choice;
    printf("Choose a strategy (A or B): ");
    scanf(" %c", &choice);
    Strategy strategy = getStrategy(choice);
    if (strategy != NULL) {
        strategy(data);
    } else {
        printf("Invalid choice\n");
    }

    return 0;
}