#include <stdio.h>

void multiplyByTwo(int *num){
    *num = (*num) * 2;
}

int main(){
    int original[5] = {1, 2, 3, 4, 5};
    int i, n = 5;
    
    for(int i = 0; i < n; i++){
        multiplyByTwo(&original[i]);
    }


    for(i = 0; i < n; i++){
        printf("%d ", original[i]);
    }
    
    return 0;
}

/*int binary_search(int array[], int size, int find_num){
    int left = 0
    int right = size - 1

    while (left <= right){
        int mid = left + (left - right) / 2

        if (array[mid] == find_num){
            return mid;
        }

        if (array[mid] < find_num){
            left = mid + 1
        }
        else {
            right = mid - 1
        }

        return -1
    }
}*/

/*void bubblesort(int arr[], int n){
    int temp, flag;

    for(int i = 0; i < n - 1; i++){
        flag = 0;

        for(j = 0; j < n - 1 - i; j++){
            if (arr[j] > arr[j + 1]){
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                flag = 1;
            }
        }

        if (!flag){
            break;
        }
    }
}*/

/*int binarySearch(int arr[], int size, int key){
    int left = 0;
    int right = size - 1;
    int middle = left + (right - left) / 2;

    while(left <= right){
        if(arr[middle] == key){
            return middle;
        }

        if (arr[middle] < key){
            left = middle + 1
        }

        else{
            right = middle - 1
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
            left = middle + 1;
        }
        else{
            right = middle - 1;
        }

    }
    return -1;
}*/












void bubblesort(int arr[], int n[]){
    int temp, flag, i, j;

    for(i = 0; i < n -1; i++){
        flag = 0;

        for(j = 0; j < n - 1 - i; j++){
            if(arr[j] > arr[j + 1]){
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                flag = 1;
                
            }
        }

        if (!flag){
            break;
        }
    }
}

int binarySearch(int arr[], int size)