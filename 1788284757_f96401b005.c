#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct Animal {
    void (*speak)(void);
} Animal;

typedef struct Dog {
    Animal base;
} Dog;

typedef struct Cat {
    Animal base;
} Cat;

void Dog_speak(void) {
    printf("Woof!\n");
}

void Cat_speak(void) {
    printf("Meow!\n");
}

Animal* Dog_create(void) {
    Dog* dog = (Dog*)malloc(sizeof(Dog));
    dog->base.speak = Dog_speak;
    return (Animal*)dog;
}

Animal* Cat_create(void) {
    Cat* cat = (Cat*)malloc(sizeof(Cat));
    cat->base.speak = Cat_speak;
    return (Animal*)cat;
}

void Animal_speak(Animal* animal) {
    animal->speak();
}

// Factory function to create animals randomly
Animal* create_animal(void) {
    srand(time(NULL));
    int choice = rand() % 2;
    if (choice == 0) {
        return Dog_create();
    } else {
        return Cat_create();
    }
}

int main(void) {
    Animal* animal = create_animal();
    Animal_speak(animal);
    free(animal);
    return 0;
}