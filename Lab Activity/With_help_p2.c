#include <stdio.h>

int merged[198];
int sizeMerge;  

void MERGE(int size, int Array_A[], int Array_B[]){
    sizeMerge = 0;
    int found;

    for(int i = 0; i < size; i++){
        merged[sizeMerge++] = Array_A[i];
    }

    for(int i = 0; i < size; i++){
        found = 0;
        for(int j = 0; j < sizeMerge; j++){
            if(Array_B[i] == merged[j]){
                found = 1;
                break;
            }
        }
        if(!found){
            merged[sizeMerge++] = Array_B[i];
        }
    }
}

void Sort(int arr[], int size){
    int temp;
    int flag;

    for(int i = 0; i < size - 1; i++){
        flag = 0;
        for(int j = 0; j < size - 1 - i; j++){
            if (arr[j] > arr[j + 1]){
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                flag = 1;
            }
        }
        if(!flag){
            break;
        }
    }
}

int main (){
    int Array_A[99];
    int Array_B[99];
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
    Sort(merged, sizeMerge);

    printf("Sorted Merge Array:\n");
    for(int i = 0; i < sizeMerge; i++){
        printf("%d ", merged[i]);
    }
    printf("\n");

    return 0;
}