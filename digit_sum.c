#include <stdio.h>

#define MAXD 10  
#define MAXS 91   

long long ways[MAXD + 1][MAXS];


void buildTable(void) {
    for (int i = 0; i <= MAXD; i++)
        for (int s = 0; s < MAXS; s++)
            ways[i][s] = 0;

    ways[0][0] = 1;
    for (int i = 1; i <= MAXD; i++)
        for (int s = 0; s < MAXS; s++)
            for (int d = 0; d <= 9 && d <= s; d++)
                ways[i][s] += ways[i - 1][s - d];
}

long long countUpTo(long long N, int S) {
    if (N < 0) return 0;

    int digits[MAXD + 1], len = 0;
    if (N == 0) digits[len++] = 0;
    while (N > 0) {
        digits[len++] = (int)(N % 10); 
        N /= 10;
    }

    long long count = 0;
    int pref = 0;
    for (int p = len - 1; p >= 0; p--) {         
        int D = digits[p];
        int rem = p;                             
        for (int d = 0; d < D; d++) {
            int need = S - pref - d;
            if (need >= 0 && need < MAXS)
                count += ways[rem][need];
        }
        pref += D;
    }
    if (pref == S) count++;                     
    return count;
}

int main(void) {
    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        printf("Error: cannot open input file\n");
        return 1;
    }
    long long L, R;
    int S;
    if (fscanf(fp, "%lld %lld %d", &L, &R, &S) != 3) {
        printf("Error: invalid input\n");
        fclose(fp);
        return 1;
    }
    fclose(fp);

    buildTable();
    long long result = countUpTo(R, S) - countUpTo(L - 1, S);
    printf("Count: %lld\n", result);
    return 0;
}
