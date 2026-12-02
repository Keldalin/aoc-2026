#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#define HT_IMPLEMENTATION
#include "thirdparty/ht/ht.h"

#define BUFA_SIZE 832
#define TOP_K 3
#define BOTTOM_K 3


long long array_product(long* arr, size_t size_arr) {
    long long prod = 1L;
    for (int i=0; i < size_arr; i++) {
        prod *= arr[i];
    }
    return prod;
}

int main(void)
{
    // input1.txt is a LF separated file of positive whole numbers; see https://adventofcode.com/2026/day/1/input
    static const char FILENAME[] = "input1.txt";
    FILE *stream;
    static char line_bufa[BUFA_SIZE];
    char *endptr;
    
    // keys are read numbers as longs, values are frequencies as ints
    Ht(long, int) freqt = {
        .hasheq = NULL,  // binary-comparison of keys for equality
    };
        
    size_t max_freq = 1;
    
    stream = fopen(FILENAME, "r");
    if (stream == NULL) { 
        printf("Failed to open file to-read: %s", FILENAME);
        return 1;
    }
    while (fgets(line_bufa, BUFA_SIZE, stream)) {
        errno = 0;
        long num = strtol(line_bufa, &endptr, 10);
        if ((endptr == line_bufa) || (errno != 0)) {
            continue;   // we don't worry about validating input file; skip bad lines
        }
        
        int *count = ht_find(&freqt, num);
        if (count) {
            *count += 1;
            if (max_freq < *count) { max_freq = *count; }
        } else {
            *ht_put(&freqt, num) = 1;
        }
    }
    fclose(stream);
    
    // should have a frequency table at this point
    
    // ooga-booga    
    long* top_keys = (long*) malloc(TOP_K*sizeof(long));
    if (!top_keys) { goto alloc_fail; }
    for (int i=0; i < TOP_K; i++) { top_keys[i] = -1L; }
    
    long* bottom_keys = (long*) malloc(BOTTOM_K*sizeof(long));
    if (!bottom_keys) { goto alloc_fail; }
    for (int i=0; i < BOTTOM_K; i++) { bottom_keys[i] = -1L; }
    
    int* top_freqs = (int*) malloc(TOP_K*sizeof(int));
    if (!top_freqs) { goto alloc_fail; }
    for (int i=0; i < TOP_K; i++) { top_freqs[i] = 1; }
    
    int* bottom_freqs = (int*) malloc(BOTTOM_K*sizeof(int));
    if (!bottom_freqs) { goto alloc_fail; }
    for (int i=0; i < BOTTOM_K; i++) { bottom_freqs[i] = max_freq; }
    int least_freq = 1;
    int most_freq = max_freq;
        
    ht_foreach(value, &freqt) {
        int curr_freq = *value;
        // Part I
        if (curr_freq > least_freq) {
            for (int i=0; i < TOP_K; i++) {
                if (curr_freq > top_freqs[i]) {
                    for (int j = TOP_K-1; j >= i+1; j--) {
                        top_keys[j] = top_keys[j-1];
                        top_freqs[j] = top_freqs[j-1];
                    }                                        
                    top_freqs[i] = curr_freq;
                    top_keys[i] = ht_key(&freqt, value);
                    least_freq = top_freqs[TOP_K-1];
                    break;
                }
            }
        }
        // Part II
        if (curr_freq < most_freq) {
            for (int i=0; i < BOTTOM_K; i++) {
                if (curr_freq < bottom_freqs[i]) {
                    for (int j = BOTTOM_K-1; j >= i+1; j--) {
                        bottom_keys[j] = bottom_keys[j-1];
                        bottom_freqs[j] = bottom_freqs[j-1];
                    }                                        
                    bottom_freqs[i] = curr_freq;
                    bottom_keys[i] = ht_key(&freqt, value);
                    most_freq = bottom_freqs[BOTTOM_K-1];
                    break;
                }
            }
        }
    }
    
    
    long long top_prod = array_product(top_keys, TOP_K);
    long long bottom_prod = array_product(bottom_keys, BOTTOM_K);
    printf("The product of the top %d most frequent numbers (IDs) is: %lld\n", TOP_K, top_prod);
    printf("The product of the %d least frequent numbers (IDs) is: %lld\n", BOTTOM_K, bottom_prod);
    
    free(top_freqs);
    free(top_keys);
    free(bottom_freqs);
    free(bottom_keys);
    ht_free(&freqt);
    
    return 0;

alloc_fail:
    printf("Failed to allocate memory for most & least frequent arrangement!\n");
    exit(2);
}
