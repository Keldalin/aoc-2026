#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define BUFA_SIZE 16384  // 16 KB for a single line

int color_index(char c) {
    if (c >= 'A' && c <= 'Z') { c = c | 0b01100000; }  // hacky lowercase
    switch (c) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
        default: {             
            printf("Was given character [0x%zX] outside problem domain\n", (size_t) c);
            assert(0 && "Bad input"); 
        }
    }
}

int sort_index(char c) {
    if (c == 'R' || c == 'r') { return 6; }
    return color_index(c);
}

int dist_traveled(int curr, int next) {
    if (curr >= next) {
        return 6 + next - curr;
    } else {
        return next - curr;
    }
}

int main() {
    /* input02.txt is a file with a single long line madeup of the characters in 'roygbv' (repeatable chars, no specific order); 
     * see https://adventofcode.com/2026/day/2/input
     */
    static const char FILENAME[] = "input02.txt";
    FILE *stream;
    static char line_bufa[BUFA_SIZE];
    
    stream = fopen(FILENAME, "r");
    if (stream == NULL) { 
        printf("Failed to open file to-read: %s", FILENAME);
        return 1;
    }
    if (!fgets(line_bufa, BUFA_SIZE, stream)) {  // read just 1st line
        printf("Empty file: %s", FILENAME);
        return 2;
    }
    fclose(stream);
    
    int next_index = -1;
    int curr_index = 0;
    int curr_sort_ind = 0;
    int d = 0;
    int max_d = 0;
    int* counts = (int*) calloc(7, sizeof(int));    // we use only counts[1]..counts[6] 
    if (!counts) { printf("Failed to allocate memory for counting!\n"); return 3; }
    
    for (char* s = line_bufa; *s; s++) {
        if (*s != '\0' && *s != '\n') {     // excluding expected terminal chars
            // Part I
            next_index = color_index(*s);
            d += dist_traveled(curr_index, next_index);
            // Part II
            curr_sort_ind = sort_index(*s);
            counts[curr_sort_ind] += 1;
            
            curr_index = next_index;
        } else { break; }
    }
    
    // Part II
    curr_index = 0;
    // rearrangement is listing them in descending sort_index order; if some chars are missing, counts[i] == 0
    for (int i = 6; i > 0; i--) {
        for (int j = counts[i]; j > 0; j--) {
            next_index = i % 6;
            max_d += dist_traveled(curr_index, next_index);
            curr_index = next_index;
        }
    }
    
    free(counts);
    
    printf("Distance traveled was: %d\n", d);
    printf("Max distance that can be traveled after rearrangement: %d\n", max_d);
    return 0;
}
