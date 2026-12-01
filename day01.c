#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#define HT_IMPLEMENTATION
#include "thirdparty/ht/ht.h"

#define BUFA_SIZE 832
#define TOP_K 3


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
    for (int i=0; i < TOP_K; i++) { top_keys[i] = -1L; }
    int* top_freqs = (int*) malloc(TOP_K*sizeof(int));
    for (int i=0; i < TOP_K; i++) { top_freqs[i] = 1; }
    int least_freq = 1;    
    ht_foreach(value, &freqt) {
        int deref_value = *value;
        if (deref_value >= least_freq) {
            for (int i=0; i < TOP_K; i++) {
                if (deref_value > top_freqs[i]) {
                    for (int j = TOP_K-1; j >= i+1; j--) {
                        top_keys[j] = top_keys[j-1];
                        top_freqs[j] = top_freqs[j-1];
                    }                                        
                    top_freqs[i] = deref_value;
                    top_keys[i] = ht_key(&freqt, value);
                    least_freq = top_freqs[TOP_K-1];
                    break;
                }
            }
        }
    }
    
    /* // Print-debug
    printf("Top freqs: [");
    for (int i=0; i < TOP_K; i++) {
        printf("%d, ", top_freqs[i]);
    }
    printf("]\n");
    
    printf("Top keys: [");
    for (int i=0; i < TOP_K; i++) {
        printf("%ld, ", top_keys[i]);
    }
    printf("]\n");
    */
    
    long long prod = 1L;
    for (int i=0; i < TOP_K; i++) {
        prod *= top_keys[i];
    }
    printf("The product of the top %d most frequent numbers (IDs) is: %lld\n", TOP_K, prod);
    
    free(top_freqs);
    free(top_keys);
    ht_free(&freqt);
    
    return 0;

}
