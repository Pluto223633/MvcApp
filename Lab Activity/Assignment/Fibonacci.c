#include <stdio.h>

int FIBO(int RABBIT[], int months) {
    
    RABBIT[0] = 0; 
    RABBIT[1] = 1; 

    for (int i = 2; i <= months; i++) {
        RABBIT[i] = RABBIT[i-1] + RABBIT[i-2];
    }
    
     return RABBIT[months]; 
}

int main() {
   
    int RABBIT[13]; 
    int total_rabbits;

    total_rabbits = FIBO(RABBIT, 12);

    printf("Month\t  Rabbits Per Month\n");
    printf("------------------------\n");
    for(int i = 1; i <= 12; i++) {
        printf("%d\t%d\n", i, RABBIT[i]);
    }

    printf("\nTotal rabbits at the end of the year: %d\n", total_rabbits);

    return 0;
}
