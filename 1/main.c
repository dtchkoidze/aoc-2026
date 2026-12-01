#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct ret {
    int error;
    int max_product;
    int min_product;
} ret;

ret min_max_product() {
    ret ret = {0};
    int fd = 0;
    int bytes_read = 0;
    off_t size;
    if ((fd = open("input.txt", O_RDONLY)) && fd == -1) {
        perror("open");
        ret.error = 1;
        return ret;
    }

    size = lseek(fd, 0, SEEK_END);
    if (size == -1) {
        perror("lseek");
        ret.error = 1;
        return ret;
    }


    if (lseek(fd, 0, SEEK_SET) == -1) {
        perror("set back fda");
        ret.error = 1;
        return ret;
    }

    char* input = (char*) malloc(size);
    if (input == NULL) {
        perror("malloc");
        ret.error = 1;
        return ret;
    }

    bytes_read = read(fd, input, size);
    if (bytes_read == -1) {
        perror("read");
        ret.error = 1;
        return ret;
    }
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


    const size_t n = sizeof map / sizeof map[0];

    size_t one = n, two = n, three = n;
    size_t lone = n, ltwo = n, lthree = n;

    for (size_t i = 0; i < n; i++) {
        int count = map[i];
        if (count == 0) {
            continue;
        }

        if (one == n || count > map[one]) {
            three = two;
            two = one;
            one = i;
        } else if (two == n || count > map[two]) {
            three = two;
            two = i;
        } else if (three == n || count > map[three]) {
            three = i;
        }

        if (lone == n || count < map[lone]) {
            lthree = ltwo;
            ltwo = lone;
            lone = i;
        } else if (ltwo == n || count < map[ltwo]) {
            lthree = ltwo;
            ltwo = i;
        } else if (lthree == n || count < map[lthree]) {
            lthree = i;
        }
    }


    ret.max_product = one*two*three;
    ret.min_product = lone*ltwo*lthree;
    return ret;
}

int main(void) {
    ret ret = min_max_product();

    printf("max product: %d\n", ret.max_product);
    printf("min product: %d\n", ret.min_product);

    return 0;
}
