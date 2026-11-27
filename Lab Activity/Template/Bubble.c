/*ASCENDING*/

void BubbleSort(int arr[], int size){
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

/*DESCENDING*/

void Sort(int arr[], int size){
    int temp;
    int flag;

    for(int i = 0; i < size - 1; i++){
        flag = 0;
        for(int j = 0; j < size - 1 - i; j++){
            if (arr[j] < arr[j + 1]){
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


