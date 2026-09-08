#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int instance_count;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton instances[MAX_INSTANCES];
    static int next_instance = 0;
    
    if (next_instance < MAX_INSTANCES) {
        instances[next_instance].data = data;
        instances[next_instance].instance_count = 1;
        next_instance++;
        return &instances[next_instance - 1];
    } else {
        return NULL; // Limit reached
    }
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy strategies[] = {
    {add},
    {subtract}
};

// Factory Design Pattern
typedef struct Factory {
    Strategy (*createStrategy)(int);
} Factory;

Factory* createFactory(int type) {
    static Factory factory;
    static int strategy_index = 0;
    
    if (type == 0) {
        factory.createStrategy = strategies[strategy_index].execute;
        strategy_index = 1;
        return &factory;
    } else {
        return NULL; // Invalid type
    }
}

int main() {
    srand(time(NULL));
    
    int data = rand() % 100;
    Singleton* singleton = getInstance(data);
    if (singleton != NULL) {
        printf("Singleton data: %d\n", singleton->data);
    } else {
        printf("Singleton limit reached\n");
    }
    
    int type = rand() % 2;
    Factory* factory = createFactory(type);
    if (factory != NULL) {
        int result = factory->createStrategy(5, 3);
        printf("Strategy result: %d\n", result);
    } else {
        printf("Invalid strategy type\n");
    }
    
    return 0;
}