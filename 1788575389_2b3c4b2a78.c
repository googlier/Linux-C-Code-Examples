#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

typedef struct {
    char *data;
    int length;
} String;

String createString(const char *str) {
    String s;
    s.length = strlen(str);
    s.data = (char *)malloc(s.length + 1);
    strcpy(s.data, str);
    return s;
}

void destroyString(String *s) {
    free(s->data);
    s->data = NULL;
    s->length = 0;
}

String reverseString(String s) {
    String result = createString(s.data);
    for (int i = 0; i < result.length; i++) {
        result.data[i] = s.data[result.length - i - 1];
    }
    return result;
}

int main() {
    String str = createString("Hello, World!");
    String reversed = reverseString(str);
    printf("Original: %s\n", str.data);
    printf("Reversed: %s\n", reversed.data);
    destroyString(&str);
    destroyString(&reversed);
    return 0;
}