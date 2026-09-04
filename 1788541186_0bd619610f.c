#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory pattern implementation
typedef struct {
    void (*create_object)();
} Factory;

void create_object() {
    printf("Object created\n");
}

void create_object_proxy() {
    printf("Proxy creating object\n");
}

Factory factory = {create_object};

Factory factory_proxy = {create_object_proxy};

void* create_factory(int type) {
    if (type == 1) {
        return &factory;
    } else {
        return &factory_proxy;
    }
}

int main() {
    srand(time(0));
    int type = rand() % 2;

    Factory* factory_instance = (Factory*)create_factory(type);
    factory_instance->create_object();

    return 0;
}