#include <stdio.h>

int main(void){
    int ArrayA[99];
    int ArrayB[99][99];
    int ArrayC[99];
    int size;

    printf("Input the size of Arrays: ");
    scanf("%d", &size);

    printf("\ninput %d values for Array A:\n", size);
    for(int i = 0; i < size; i++){
        printf("Array A[%d]: ", i);
        scanf("%d", &ArrayA[i]);
    }

    printf("\ninput %d values for Array B:\n", (size * size));
    for(int i = 0; i < size; i++){
        for(int j = 0; j < size; j++){
            printf("Array B[%d][%d]: ", i, j);
            scanf("%d", &ArrayB[i][j]);
        }
    }

    for(int i = 0; i < size; i++){
        ArrayC[i] = 0;
        for(int j = 0; j < size; j++){
            ArrayC[i] += ArrayA[j] * ArrayB[i][j];
        }

    }
    printf("\n---------------------------");
    printf("\nPrinting All the Array: \n\n");

    printf("\n- - Array A - -\n");
    for(int i = 0; i < size; i++){
        printf(" %d ", ArrayA[i]);
    }

    

     printf("\n\n- - Array B - -\n");
     for(int i = 0; i < size; i++){
        for(int j = 0; j < size; j++){
             printf(" %d ", ArrayB[i][j]);
        }
        printf("\n");
    }


    printf("\n- - Array C - -\n");
    for(int i = 0; i < size; i++){
        printf(" %d ", ArrayC[i]);
    }

    return 0;
}