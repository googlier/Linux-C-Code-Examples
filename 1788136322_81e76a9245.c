```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Method Design Pattern
typedef struct Animal {
    void (*speak)(void*);
} Animal;

void Dog_speak(void* self) {
    printf("Woof!\n");
}

void Cat_speak(void* self) {
    printf("Meow!\n");
}

Animal* Dog_create() {
    Animal* dog = (Animal*)malloc(sizeof(Animal));
    dog->speak = Dog_speak;
    return dog;
}

Animal* Cat_create() {
    Animal* cat = (Animal*)malloc(sizeof(Animal));
    cat->speak = Cat_speak;
    return cat;
}

typedef Animal* (*FactoryMethod)(void);

typedef struct AnimalFactory {
    FactoryMethod create;
} AnimalFactory;

AnimalFactory* DogFactory_create() {
    AnimalFactory* factory = (AnimalFactory*)malloc(sizeof(AnimalFactory));
    factory->create = Dog_create;
    return factory;
}

AnimalFactory* CatFactory_create() {
    AnimalFactory* factory = (AnimalFactory*)malloc(sizeof(AnimalFactory));
    factory->create = Cat_create;
    return factory;
}

int main() {
    srand(time(NULL));
    AnimalFactory* factories[] = { DogFactory_create(), CatFactory_create() };
    int random_index = rand() % 2;
    Animal* animal = factories[random_index]->create();
    animal->speak(animal);
    free(animal);
    free(factories[random_index]);
    return 0;
}
```