#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
    Singleton(int val) : data(val) {}
};

struct Singleton* Singleton::instance = nullptr;

struct Singleton* getInstance(int val) {
    if (instance == nullptr) {
        instance = new Singleton(val);
    }
    return instance;
}

// Factory Method Design Pattern
enum AnimalType { DOG, CAT };

struct Animal {
    virtual void makeSound() = 0;
};

struct Dog : Animal {
    void makeSound() override {
        printf("Woof!\n");
    }
};

struct Cat : Animal {
    void makeSound() override {
        printf("Meow!\n");
    }
};

struct AnimalFactory {
    virtual Animal* createAnimal(AnimalType type) = 0;
};

struct AnimalFactoryImpl : AnimalFactory {
    Animal* createAnimal(AnimalType type) override {
        switch (type) {
            case DOG:
                return new Dog();
            case CAT:
                return new Cat();
            default:
                return nullptr;
        }
    }
};

int main() {
    srand(time(0));

    // Using Singleton
    int val = rand() % 100;
    struct Singleton* singleton = getInstance(val);
    printf("Singleton data: %d\n", singleton->data);

    // Using Factory Method
    AnimalType type = (AnimalType)(rand() % 2);
    AnimalFactory* factory = new AnimalFactoryImpl();
    Animal* animal = factory->createAnimal(type);
    animal->makeSound();

    delete animal;
    delete factory;

    return 0;
}