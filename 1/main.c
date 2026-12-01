#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    int fd = 0;
    int bytes_read = 0;
    off_t size;
    if ((fd = open("input.txt", O_RDONLY)) && fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    size = lseek(fd, 0, SEEK_END);
    if (size == -1) {
        perror("lseek");
        exit(EXIT_FAILURE);
    }


    if (lseek(fd, 0, SEEK_SET) == -1) {
        perror("set back fda");
        exit(EXIT_FAILURE);
    }

    char* input = (char*) malloc(size);
    if (input == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    bytes_read = read(fd, input, size);
    printf("bytes read: %d\n", bytes_read);

    int map[1000] = {0};
    const char *p = input;
    for (;;) {
        char *end;
        long number = strtol(p, &end, 10);

        if (end == p) {
            break;
        }

        map[number]++;
        p = end;
    }


    size_t one = 0, two = 0, three = 0;
    size_t lone = 1000, ltwo = 1000, lthree = 1000;
    printf("map:\n");
    for (size_t i = 0; i < sizeof(map) / sizeof(int); i++) {
        printf("%d:%d\n", (int)i, map[i]);
    }

    printf("\n");

    // printf("end of printing\n");
    for (size_t i = 0; i < sizeof(map) / sizeof(int); i++) {
        if (map[i] > map[one]) {
            one = i;
        }
        if (map[i] < map[lone] && map[i] != 0) {
            // printf("ok\n");
            lone = i;
        }
    }
    for (size_t i = 0; i < sizeof(map) / sizeof(int); i++) {
        if (map[i] > map[two] && i != one) {
            two = i;
        }
        if (map[i] < map[ltwo] && map[i] != 0 && i != lone) {
            ltwo = i;
        }
    }
    for (size_t i = 0; i < sizeof(map) / sizeof(int); i++) {
        if (map[i] > map[three] && i != two && i != one) {
            three = i;
        }
        if (map[i] < map[lthree] && map[i] != 0 && i != ltwo && i != lone) {
            lthree = i;
        }
    }


    printf("three most common: %lu, %lu, %lu \n", one, two, three);
    printf("common product: %lu\n", one*two*three);
    printf("least common product: %lu\n", lone*ltwo*lthree);

    return 0;
}
