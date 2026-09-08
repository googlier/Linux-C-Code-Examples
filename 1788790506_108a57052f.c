#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

typedef struct {
    char *str;
} StringWrapper;

StringWrapper* createStringWrapper(const char *str) {
    StringWrapper *wrapper = (StringWrapper*)malloc(sizeof(StringWrapper));
    wrapper->str = (char*)malloc((strlen(str) + 1) * sizeof(char));
    strcpy(wrapper->str, str);
    return wrapper;
}

void destroyStringWrapper(StringWrapper *wrapper) {
    free(wrapper->str);
    free(wrapper);
}

void reverseString(StringWrapper *wrapper) {
    int len = strlen(wrapper->str);
    for (int i = 0; i < len / 2; i++) {
        char temp = wrapper->str[i];
        wrapper->str[i] = wrapper->str[len - i - 1];
        wrapper->str[len - i - 1] = temp;
    }
}

int main() {
    srand(time(NULL));
    int len = rand() % MAX_LEN + 1;
    char *randomString = (char*)malloc(len * sizeof(char));
    for (int i = 0; i < len; i++) {
        randomString[i] = 'a' + rand() % 26;
    }
    randomString[len] = '\0';

    StringWrapper *wrapper = createStringWrapper(randomString);
    reverseString(wrapper);

    printf("Original String: %s\n", wrapper->str);
    printf("Reversed String: %s\n", wrapper->str);

    destroyStringWrapper(wrapper);
    free(randomString);

    return 0;
}