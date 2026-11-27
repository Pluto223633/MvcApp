#include <stdio.h>

void inputData(float A[], float B[]);
int mergeArrays(float A[], float B[], float merged[], int n);

void chooseOrderAndSort(float numbers[], int n, int sortType);

void bubbleSort(float numbers[], int n, int ascending);
void insertionSort(float numbers[], int n, int ascending);
void selectionSort(float numbers[], int n, int ascending);

void printArray(float numbers[], int n);

int main(){

    float A[5];
    float B[5];
    float merged[10];

    int mergedSize;

    int mainChoice;

    inputData(A,B);

    do{

        printf("\nMAIN MENU\n");
        printf("1. MERGE\n");
        printf("2. SORT\n");
        printf("3. EXIT\n");
        printf("Enter choice: ");
        if(scanf("%d",&mainChoice) != 1){
            printf("\nInvalid Input! Program terminated");
            return 0;
        }

        switch(mainChoice){
        case 1:
            mergedSize = mergeArrays(A,B,merged,5);
            printf("\nMerged Array:\n");
            printArray(merged,mergedSize);
            break;

        case 2:
            mergedSize = mergeArrays(A,B,merged,5);
            printf("\nOriginal Merge:\n");
            printArray(merged,mergedSize);

            int sortChoice;

            printf("\nSORT MENU\n");
            printf("1. Bubble Sort\n");
            printf("2. Insertion Sort\n");
            printf("3. Selection Sort\n");
            printf("Enter choice: ");
            if(scanf("%d",&sortChoice) != 1){
                printf("\nInvalid Input! Program terminated");
                return 0;
            }

            chooseOrderAndSort(merged,mergedSize,sortChoice);
            printf("\nSorted Result:\n");
            printArray(merged,mergedSize);
            break;

        case 3:
            printf("\nThank you!.\n");
            break;

        default:
            printf("\nInvalid choice.\n");
        }
    }while(mainChoice != 3);

    return 0;
}

void inputData(float A[], float B[]){

    printf("Enter 5 numbers for Array A\n");

    for(int i = 0; i < 5; i++){
        printf("A[%d]: ", i + 1);
        scanf("%f", &A[i]);
    }

    printf("\nEnter 5 numbers for Array B\n");

    for(int i = 0; i < 5; i++){
        printf("B[%d]: ", i + 1);
        scanf("%f", &B[i]);
    }

}

int mergeArrays(float A[], float B[], float merged[], int n){

    int count = 0;
    int exists;

    for(int i = 0; i < n; i++){

        exists = 0;

        for(int j = 0; j < count; j++){
            if(merged[j] == A[i]){
                exists = 1;
            }
        }

        if(exists == 0){
            merged[count] = A[i];
            count++;
        }
    }

    for(int i = 0; i < n; i++){

        exists = 0;

        for(int j = 0; j < count; j++){
            if(merged[j] == B[i]){
                exists = 1;
            }
        }

        if(exists == 0){
            merged[count] = B[i];
            count++;
        }
    }

    return count;
}

void chooseOrderAndSort(float numbers[], int n, int sortType){

    int orderChoice;
    int ascending;

    printf("\nChoose Order\n");
    printf("1. Ascending\n");
    printf("2. Descending\n");
    printf("Enter choice: ");
    scanf("%d",&orderChoice);

    if(orderChoice == 1){
        ascending = 1;
    }
    else if(orderChoice == 2){
        ascending = 0;
    }
    else{
        printf("Invalid order. Default is Ascending.\n");
        ascending = 1;
    }

    if(sortType == 1){

        bubbleSort(numbers,n,ascending);

    }
    else if(sortType == 2){

        insertionSort(numbers,n,ascending);

    }
    else if(sortType == 3){

        selectionSort(numbers,n,ascending);

    }
    else{

        printf("Invalid Sort Type.\n");

    }

}

void bubbleSort(float numbers[], int n, int ascending){

    for(int i = 0; i < n - 1; i++){
        for(int j = 0; j < n - 1 - i; j++){

            if(ascending == 1){
                if(numbers[j] > numbers[j + 1]){

                    float temp = numbers[j];
                    numbers[j] = numbers[j + 1];
                    numbers[j + 1] = temp;
                }
            }
            else{
                if(numbers[j] < numbers[j + 1]){

                    float temp = numbers[j];
                    numbers[j] = numbers[j + 1];
                    numbers[j + 1] = temp;
                }
            }
        }
    }

}

void insertionSort(float numbers[], int n, int ascending){

    for(int i = 1; i < n; i++){

        float key = numbers[i];
        int j = i - 1;

        if(ascending == 1){

            while(j >= 0 && numbers[j] > key){
                numbers[j + 1] = numbers[j];
                j--;
            }
        }
        else{

            while(j >= 0 && numbers[j] < key){
                numbers[j + 1] = numbers[j];
                j--;
            }
        }
        numbers[j + 1] = key;
    }

}

void selectionSort(float numbers[], int n, int ascending){

    for(int i = 0;i < n - 1; i++){

        int index = i;
        for(int j = i + 1; j < n; j++){

            if(ascending == 1){
                if(numbers[j] < numbers[index]){
                    index = j;
                }
            }
            else{

                if(numbers[j] > numbers[index]){
                    index = j;
                }
            }
        }

        float temp = numbers[i];
        numbers[i] = numbers[index];
        numbers[index] = temp;
    }

}

void printArray(float numbers[], int n){

    for(int i = 0; i < n; i++){
        printf("%.2f ",numbers[i]);
    }

    printf("\n");
}