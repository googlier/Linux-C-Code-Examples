```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int value;
} Object;

Object* object_pool[MAX_OBJECTS] = {NULL};
int pool_size = 0;

Object* create_object(int value) {
    if (pool_size >= MAX_OBJECTS) {
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->value = value;
    object_pool[pool_size++] = obj;
    return obj;
}

Object* get_object(int value) {
    for (int i = 0; i < pool_size; i++) {
        if (object_pool[i]->value == value) {
            return object_pool[i];
        }
    }
    return create_object(value);
}

void destroy_object(Object* obj) {
    for (int i = 0; i < pool_size; i++) {
        if (object_pool[i] == obj) {
            free(obj);
            object_pool[i] = object_pool[--pool_size];
            break;
        }
    }
}

// Problem: Implement a function that finds the nth prime number using the Singleton design pattern

int nth_prime(int n) {
    static int prime_count = 0;
    static Object* prime_obj = NULL;
    if (n == prime_count) {
        prime_count++;
        prime_obj = get_object(prime_count);
        return prime_obj->value;
    } else if (n > prime_count) {
        int num = prime_obj ? prime_obj->value : 2;
        int is_prime = 0;
        while (!is_prime) {
            is_prime = 1;
            for (int i = 2; i * i <= num; i++) {
                if (num % i == 0) {
                    is_prime = 0;
                    break;
                }
            }
            if (is_prime) {
                prime_count++;
                prime_obj = get_object(prime_count);
                prime_obj->value = num;
                return num;
            }
            num++;
        }
    }
    return -1;
}

int main() {
    srand(time(NULL));
    int n = rand() % 100 + 1;
    printf("The %dth prime number is: %d\n", n, nth_prime(n));
    for (int i = 0; i < pool_size; i++) {
        destroy_object(object_pool[i]);
    }
    return 0;
}
```