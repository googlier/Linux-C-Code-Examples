#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            exit(EXIT_FAILURE);
        }
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

// Factory Pattern
typedef struct Animal {
    void (*speak)(struct Animal*);
} Animal;

typedef struct Dog {
    Animal base;
} Dog;

typedef struct Cat {
    Animal base;
} Cat;

void Dog_speak(Animal *self) {
    printf("Woof!\n");
}

void Cat_speak(Animal *self) {
    printf("Meow!\n");
}

Animal* createAnimal(const char *type) {
    if (strcmp(type, "dog") == 0) {
        Dog *dog = (Dog*)malloc(sizeof(Dog));
        dog->base.speak = Dog_speak;
        return (Animal*)dog;
    } else if (strcmp(type, "cat") == 0) {
        Cat *cat = (Cat*)malloc(sizeof(Cat));
        cat->base.speak = Cat_speak;
        return (Animal*)cat;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);
    singleton->data = 42;
    Singleton *singleton2 = getInstance();
    printf("Singleton Data (2): %d\n", singleton2->data);

    // Factory Pattern Usage
    const char *animalTypes[] = {"dog", "cat"};
    int randomIndex = rand() % MAX_INSTANCE;
    Animal *animal = createAnimal(animalTypes[randomIndex]);
    if (animal != NULL) {
        animal->speak(animal);
        free(animal);
    }

    return 0;
}