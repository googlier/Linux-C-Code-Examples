#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* create_instance(int type) {
    if (type == 1) {
        return malloc(sizeof(int));
    } else if (type == 2) {
        return malloc(sizeof(float));
    } else if (type == 3) {
        return malloc(sizeof(char*));
    } else {
        return NULL;
    }
}

void destroy_instance(void* instance, int type) {
    if (type == 3) {
        free(*(char**)instance);
    }
    free(instance);
}

int main() {
    srand(time(NULL));

    int instance_type = rand() % 3 + 1;
    void* instance = create_instance(instance_type);

    if (instance_type == 1) {
        int* int_instance = (int*)instance;
        *int_instance = rand() % 100;
        printf("Integer value: %d\n", *int_instance);
    } else if (instance_type == 2) {
        float* float_instance = (float*)instance;
        *float_instance = (float)rand() / RAND_MAX * 100.0f;
        printf("Float value: %.2f\n", *float_instance);
    } else if (instance_type == 3) {
        char** char_instance = (char**)instance;
        *char_instance = (char*)malloc(20 * sizeof(char));
        sprintf(*char_instance, "Random String: %d", rand() % 100);
        printf("String value: %s\n", *char_instance);
    }

    destroy_instance(instance, instance_type);

    return 0;
}