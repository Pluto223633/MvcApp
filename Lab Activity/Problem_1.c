#include <stdio.h>

void MERGE(int N, int Array_A[], int Array_B[]);

int main (){
        int Array_A [99];
        int Array_B [99];
        int size = 0;

        printf("Please input the size of Array: ");
        scanf("%d", &size);
        
        printf("Input values to Array A:\n");
        for(int i = 0; i < size; i++){
            scanf("%d", &Array_A[i]);
        }
        
        printf("Input values to Array B:\n");
        for(int j = 0; j < size; j++){
            scanf("%d", &Array_B[j]);
        }

        MERGE(size, Array_A, Array_B);
   
        return 0;
    }

void MERGE(int N, int Array_A[], int Array_B[]){
        int MERGE[198];
        int sizeMerge = 0;
        int found;

        for(int i = 0; i < N; i++){
            MERGE[sizeMerge++] = Array_A[i];
        }

        for(int i = 0; i < N; i++){
            found = 0;

            for(int j = 0; j < sizeMerge; j++){
                if(Array_B[i] == MERGE[j]){
                    found = 1;
                    break;
                }
            }

            if(!found){
                MERGE[sizeMerge++] = Array_B[i];
            }

        }
        printf("Merge Array: \n");
        for(int i = 0; i < sizeMerge; i++){
            printf("%d ", MERGE[i]);
        }

    }
