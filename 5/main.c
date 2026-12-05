#include <assert.h>
#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_N 1000000
#define MAX_M 1000000


typedef struct sparse_set {
    uint64_t dense[MAX_N];
    uint64_t sparse[MAX_M];
    uint64_t n;
    uint64_t iter_idx;
}  sparse_set;

void ss_iter_clear(sparse_set* ss) {
    ss->iter_idx = 0;
}

void ss_clear(sparse_set* ss) {
    ss->n = 0;
    ss->iter_idx = 0;
}

bool ss_is_member(sparse_set* ss, uint64_t i) {
    return ss->sparse[i] < ss->n && ss->dense[ss->sparse[i]] == i;
}

bool ss_add_member(sparse_set* ss, uint64_t i) {
    assert(i < MAX_M);

    if (ss_is_member(ss, i)) {
        return false;
    }

    assert(ss->n < MAX_N);

    ss->dense[ss->n] = i;
    ss->sparse[i] = ss->n;
    ss->n++;
    return true;
}


bool ss_next(sparse_set* ss, uint64_t* val) {
    if (ss->iter_idx >= ss->n) {
        return false;
    }
    *val = ss->dense[ss->iter_idx++];
    return true;
}


bool process_input(char* input, char* out[], uint64_t *count) {
    char* delims = " ";
    for (char* item = strtok(input, delims); item != NULL; item = strtok(NULL, delims)) {
        out[(*count)++] = item;
    }

    return true;
}

static inline bool is_bksp(const char *btn) {
    return btn[1] == 'b';
}

static inline bool is_oct(const char *btn) {
    return btn[1] == 'o';
}

typedef struct rep_ret {
    bool is_rep;
    char source;
    char dest;
} rep_ret;

static rep_ret inline is_rep(char* btn) {
     rep_ret ret = {0};
     if (btn[2] == '-') {
         ret.is_rep = true;
         ret.source = btn[1];
         ret.dest = btn[4];
     }
     return ret;
}


uint64_t dec_to_oct(uint64_t n) {
    uint8_t octal[22];
    size_t i = 0;

    while (n > 0) {
        octal[i++] = n % 8;
        n /= 8;
    }

    uint64_t result = 0;
    while (i > 0) {
        uint64_t digit = octal[--i];

        if (result > (UINT64_MAX - digit) / 10) {
            errno = ERANGE;
            return 0;
        }

        result = result * 10 + digit;
    }

    return result;
}


// int digit_count(int n) {
//     int r = 1;
//     if (n < 0) n = (n == INT_MIN) ? INT_MAX: -n;
//     while (n > 9) {
//         n /= 10;
//         r++;
//     }
//     return r;
// }

static uint64_t apply_button(uint64_t val, char* comb) {
    uint64_t tmp_val = val;
    // printf("val before=%" PRIu64 "\n", val);
    rep_ret r = is_rep(comb);
    if (is_oct(comb)) {
        tmp_val = dec_to_oct(val);
    } else if (is_bksp(comb)) {
        tmp_val/=10;
    } else if (r.is_rep) {
        char digits[21];
        snprintf(digits, sizeof digits, "%" PRIu64, tmp_val);

        for (char *p = digits; *p != '\0'; ++p) {
            if (*p == r.source) {
                *p = r.dest;
            }
        }

        errno = 0;
        uintmax_t result = strtoumax(digits, NULL, 10);
        if (errno != ERANGE && result <= UINT64_MAX) {
            tmp_val = (uint64_t)result;
        }
    } else if (comb[1] == '/') {
        uint64_t operand = comb[2] - '0';
        tmp_val/=operand;
    } else if (comb[1] == '*') {
        uint64_t operand = comb[2] - '0';
        tmp_val*=operand;
    } else {
        char digits[22];
        snprintf(digits, sizeof digits, "%" PRIu64 "%c", tmp_val, comb[1]);

        errno = 0;
        uintmax_t result = strtoumax(digits, NULL, 10);
        if (errno != ERANGE && result <= UINT64_MAX) {
            tmp_val = (uint64_t)result;
        }
    }

    if (tmp_val <= 9999) {
        val = tmp_val;
    }

    return val;
}

static bool inline eval_comb(char* combs[], int k, sparse_set* ss) {
    uint64_t val = 0;
    for (int i = 0; i < k; i++) {
        char* comb = combs[i];
        uint64_t tmp_val = val;
        // printf("val before=%" PRIu64 "\n", val);
        rep_ret r = is_rep(comb);
        if (is_oct(comb)) {
            tmp_val = dec_to_oct(val);
        } else if (is_bksp(comb)) {
            tmp_val/=10;
        } else if (r.is_rep) {
            char digits[21];
            snprintf(digits, sizeof digits, "%" PRIu64, tmp_val);

            for (char *p = digits; *p != '\0'; ++p) {
                if (*p == r.source) {
                    *p = r.dest;
                }
            }

            errno = 0;
            uintmax_t result = strtoumax(digits, NULL, 10);
            if (errno != ERANGE && result <= UINT64_MAX) {
                tmp_val = (uint64_t)result;
            }
        } else if (comb[1] == '/') {
            uint64_t operand = comb[2] - '0';
            tmp_val/=operand;
        } else if (comb[1] == '*') {
            uint64_t operand = comb[2] - '0';
            tmp_val*=operand;
        } else {
            char digits[22];
            snprintf(digits, sizeof digits, "%" PRIu64 "%c", tmp_val, comb[1]);

            errno = 0;
            uintmax_t result = strtoumax(digits, NULL, 10);
            if (errno != ERANGE && result <= UINT64_MAX) {
                tmp_val = (uint64_t)result;
            }
        }

        if (tmp_val <= 9999) {
            val = tmp_val;
        }

    }
    // printf("val after=%" PRIu64 "\n", val);

    if (ss_is_member(ss, val)) {
        return true;
    } else {
        return ss_add_member(ss, val);
    }
}


uint64_t sum_of_unique_btn_combs(char* combs) {
     uint64_t sum = 0;
     static sparse_set sss = {0};
     sparse_set* ss = &sss;
     ss_clear(ss);
     char** out = malloc(10*sizeof(char*));
     uint64_t btn_count = 0;
     if (out == NULL) {
         perror("malloc");
         return 0;
     }

     if (!process_input(combs, out, &btn_count)) {
         printf("process input failed\n");
         return 0;
     }


     // uint64_t real_combination_count = 0;
//      for (size_t i = 0; i < btn_count; i++) {
//          for (size_t j = 0; j < btn_count; j++) {
//              for (size_t k = 0; k < btn_count; k++) {
//                  // real_combination_count++;
//                  uint64_t combination_sum = 0;
//                  char* comb_arr[] = {out[i], out[j], out[k]};
//
//                  if (!eval_comb(comb_arr, 3, ss)) {
//                     printf("eval failed\n");
//                     return 0;
//                  }
//                  sum += combination_sum;
//              }
//          }
//      }
//
        size_t k = btn_count;
//         size_t idx[k];
//         char *path[k];
//         memset(idx, 0, sizeof idx);
//
//         for (;;) {
//             for (size_t pos = 0; pos < k; ++pos) {
//                 path[pos] = out[idx[pos]];
//             }
//
//             if (!eval_comb(path, k, ss)) {
//                 printf("eval failed\n");
//                 return 0;
//             }
//
//             size_t pos = k;
//             while (pos > 0 && ++idx[pos - 1] == btn_count) {
//                 idx[--pos] = 0;
//             }
//
//             if (pos == 0) {
//                 break;
//             }
//         }

     // this is for unique combs only
     // uint64_t expected_combination_count = btn_count < 3 ? 0 : btn_count * (btn_count - 1) * (btn_count - 2) / 6;
     // assert(expected_combination_count == real_combination_count);


     // uint64_t counter = 0;
     // while(ss_next(ss, &counter)) {
     //     // printf("counter=%lu\n", counter);
     //     sum += counter;
     // }


     ss_add_member(ss, 0);

     uint64_t val;
     while (ss_next(ss, &val)) {
         sum += val;

         for (size_t i = 0; i < k; ++i) {
             uint64_t next = apply_button(val, out[i]);
             ss_add_member(ss, next);
         }
     }

     ss_clear(ss);
     return sum;
}



int main(void) {
    // char input1[] = "[9] [*9] [/2] [1->9] [oct] [bksp]";
    char input2[] = "[9] [3] [0->4] [/3] [*6] [bksp] [*9] [oct] [1->9]";
    // printf("sum of all k=3 combs in input1=%" PRIu64 "\n", sum_of_unique_btn_combs(input1));
    printf("sum of all k=k combs in input2=%" PRIu64 "\n", sum_of_unique_btn_combs(input2));
    return 0;
}
