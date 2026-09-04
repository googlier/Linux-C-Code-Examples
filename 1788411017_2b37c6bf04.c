#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClass(class_name, ...) \
typedef struct class_name##InstanceTag { \
    struct class_name##ClassTag *class; \
    __VA_ARGS__ \
} class_name##Instance; \
typedef struct class_name##ClassTag { \
    void (*__init)(struct class_name##ClassTag *self, __VA_ARGS__); \
    __VA_ARGS__ \
} class_name##Class; \
static class_name##Instance *class_name##_instance = NULL; \
static void class_name##_new(class_name##Class *cls, __VA_ARGS__) { \
    if (class_name##_instance == NULL) { \
        class_name##_instance = (class_name##Instance *)malloc(sizeof(class_name##Instance)); \
        class_name##_instance->class = cls; \
        cls->__init(class_name##_instance, __VA_ARGS__); \
    } \
} \
static class_name##Instance *class_name##_get_instance(void) { \
    if (class_name##_instance == NULL) { \
        class_name##_new(class_name##_class, __VA_ARGS__()); \
    } \
    return class_name##_instance; \
} \
class_name##Instance *class_name##_class = (class_name##Class *)malloc(sizeof(class_name##Class)); \
class_name##Class class_name##_class_template = { \
    .__init = class_name##__init, \
}

SingletonClass(RandomNumberGenerator, int min, int max)
{
    srand(time(NULL));
}

int next(void)
{
    class_name##Instance *instance = class_name##_get_instance();
    return instance->class->min + rand() % (instance->class->max - instance->class->min + 1);
}

int main()
{
    class_name##_class->__init = class_name##_class_template.__init;
    int random_number = next();
    printf("Random Number: %d\n", random_number);
    return 0;
}