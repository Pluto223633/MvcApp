#include <stdio.h>

int main(){
    float grades[50][10];
    int Nstudents;
    int Nsubjects;
    int sum;
    float average;

    printf("Number of Students (maximum 50): ");
    scanf("%d", &Nstudents);
    printf("Number of Subjects (maximum 10): ");
    scanf("%d", &Nsubjects);

    printf("\n\n");

    for(int i = 0; i < Nstudents; i++){
        for(int j = 0; j < Nsubjects; j++){
            printf("Please Input Student[%d] Grade in Subject[%d]: ", i + 1, j + 1);
            scanf("%f", &grades[i][j]);
            if (grades[i][j] > 100){
                printf("\nPlease Try not Putting Over 100 Grade. Run It Again!");
                return 1;
            }
        }
    }

    printf("\n");

    for(int i = 0; i < Nstudents; i++){
        sum = 0;
        for(int j = 0; j < Nsubjects; j++){
            sum += grades[i][j];
        }

        average = sum / Nsubjects;
        if(average < 75){
        printf("Student%d Average Grade: %.2f FAILED!", i + 1, average);
        printf("\n");
        }
        
        else {
        printf("Student%d Average Grade: %.2f PASSED!", i + 1, average);
        printf("\n");
        }
        
    }

    return 0;
}

/*int binarySearch(int arr[], int size, int key){
    int left = 0;
    int right = size - 1;

    while (left <= right){
        int middle = left + (right - left) / 2;

        if (arr[middle] == key){
            return middle;
        }

        if(arr[key] < middle){
            left = middle + 1;
        }
        else{
            right = middle - 1;
        }
    }

    return -1;
}*/

/*int binarySearch(int arr[], int size, int key){
    int left = 0;
    int right = size - 1;

    while (left <= right){
        int middle = left + (right - left) / 2;

        if(arr[middle] == key){
            return middle;
        }

        if (arr[middle] < key){
            left = middle + 1
        }
        else{
            right = middle - 1;
        }
    }

    return -1:
}*/

/*void bubbleSort(int arr[], int n){
    int temp;
    int flag;

    for(int i = 0; i < n - 1; i++){
        flag = 0

        for(int j = 0; j < n - 1 -i; j++){
            if(arr[j] > arr[j + 1]){
                temp = arr[j];
                arr[j] = arr[j+1]
                arr[j+1] = temp;
                flag = 1;
            }
        }

        if(!flag){
            break;
        }
    }
}*/