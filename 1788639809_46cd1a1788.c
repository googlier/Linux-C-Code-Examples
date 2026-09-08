#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Pattern
typedef struct {
    void (*create)(); // Pure virtual function
} Animal;

typedef struct {
    Animal base;
    void (*speak)();
} Dog;

typedef struct {
    Animal base;
    void (*speak)();
} Cat;

void DogSpeak() {
    printf("Woof!\n");
}

void CatSpeak() {
    printf("Meow!\n");
}

void DogCreate() {
    Dog* dog = (Dog*)malloc(sizeof(Dog));
    dog->base.create = DogCreate;
    dog->speak = DogSpeak;
}

void CatCreate() {
    Cat* cat = (Cat*)malloc(sizeof(Cat));
    cat->base.create = CatCreate;
    cat->speak = CatSpeak;
}

Animal* CreateAnimal(int type) {
    switch (type) {
        case 0:
            DogCreate();
            return (Animal*)&dog;
        case 1:
            CatCreate();
            return (Animal*)&cat;
        default:
            return NULL;
    }
}

int main() {
    srand(time(NULL));
    int animalType = rand() % 2; // Randomly choose between Dog and Cat
    Animal* animal = CreateAnimal(animalType);
    animal->speak();
    return 0;
}