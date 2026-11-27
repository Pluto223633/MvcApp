#include<stdio.h>

void MERGE(int size, int array_A[], int array_B[]);
void ABubble(int size, int arr[]);
void DBubble(int size, int arr[]);
void AInsertion(int size, int arr[]);
void DInsertion(int size, int arr[]);
void ASelection(int size, int arr[]);
void DSelection(int size, int arr[]);
 

int main(void) {
    int size = 5;
    int array_A[5];
    int array_B[5];
    int MenuOption;
    char SortOption;
    char AD_Option;


    
    printf("Input 5 values to array_A:\n");
    for (int i = 0; i < size; i++) {
        printf("ArrayA[%d]: ", i);
        scanf("%d", &array_A[i]);
    }

    
    printf("\nInput 5 values to array_B:\n");
    for (int i = 0; i < size; i++) {
        printf("ArrayB[%d]: ", i);
        scanf("%d", &array_B[i]);
    }

    printf("\n\n------- MENU -------\n\n");
    printf("1. Merge\n");
    printf("2. Sort\n");
    printf("Choose: ");
    scanf("%d", &MenuOption);

    switch(MenuOption){
        case 1:{
            MERGE(size, array_A, array_B);
            break;
        }
        case 2:{
            printf("\nA. Bubble\n");
            printf("B. Insertion\n");
            printf("C. Selection\n");
            printf("Choose: ");
            scanf(" %c", &SortOption);

            switch(SortOption){
                case 'A':
                case 'a':{
                    printf("\na. Ascending\n");
                    printf("b. Descending");
                    printf("Choose: ");
                    scanf(" %c", &AD_Option);

                    if(AD_Option == 'a' || AD_Option == 'A'){
                        ABubble(size, merged_array);
                    }

                    else if (AD_Option == 'b' || AD_Option == 'B'){
                        DBubble(size, merged_array);
                    }

                    break;

                }
                case 'B':
                case 'b':{
                    printf("\na. Ascending\n");
                    printf("b. Descending");
                    printf("Choose: ");
                    scanf(" %c", &AD_Option);

                    if(AD_Option == 'a' || AD_Option == 'A'){
                        AInsertion(size, merged_array);
                    }

                    else if(AD_Option == 'b' || AD_Option == 'B'){
                        DInsertion(size, merged_array);
                    }
                    
                    break;
                    
                }
                case 'C':
                case 'c':{
                    printf("\na. Ascending\n");
                    printf("b. Descending");
                    printf("Choose: ");
                    scanf(" %c", &AD_Option);
                    
                    if(AD_Option == 'a' || AD_Option == 'A'){
                        ASelection(size, merged_array);
                    }

                    else if(AD_Option == 'b' || AD_Option == 'B'){
                        DSelection(size, merged_array);
                    }
                    
                    break;
                    
                }
            }
            break;
        }
    }
    

    return 0;
}

void MERGE(int size, int array_A[], int array_B[]) {
   
    int merged_array[10]; 
    int unique_count = 0; 

    for (int i = 0; i < size; i++) {
        int is_duplicate = 0; 
        
       
        for (int j = 0; j < unique_count; j++) {
            if (array_A[i] == merged_array[j]) {
                is_duplicate = 1; 
                break;            
            }
        }
        
     
        if (is_duplicate == 0) {
            merged_array[unique_count] = array_A[i];
            unique_count++;
        }
    }

    
    for (int i = 0; i < size; i++) {
        int is_duplicate = 0; 
        
        for (int j = 0; j < unique_count; j++) {
            if (array_B[i] == merged_array[j]) {
                is_duplicate = 1; 
                break;            
            }
        }
        
        if (is_duplicate == 0) {
            merged_array[unique_count] = array_B[i];
            unique_count++;
        }
    }

    
    printf("\nMERGE array: ");
    for (int i = 0; i < unique_count; i++) {
        printf("%d ", merged_array[i]);
    }
    printf("\n");
}

void ABubble(int size, int arr[]){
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

void DBubble(int size, int arr[]){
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

void AInsertion(int size, int arr[])
{
    for (int i = 1; i < size; ++i) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

void DInsertion(int size, int arr[])
{
    for (int i = 1; i < size; ++i) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] < key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

void ASelection (int size, int arr[]) {
    for (int i = 0; i < size - 1; i++) {
      
        int min_idx = i;

        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        if(min_idx != i){
        int temp = arr[i];
        arr[i] = arr[min_idx];
        arr[min_idx] = temp;
        }
    }
}

void DSelection (int size, int arr[]) {
    for (int i = 0; i < size - 1; i++) {
      
        int min_idx = i;

        for (int j = i + 1; j < size; j++) {
            if (arr[j] > arr[min_idx]) {
                min_idx = j;
            }
        }
        if(min_idx != i){
        int temp = arr[i];
        arr[i] = arr[min_idx];
        arr[min_idx] = temp;
        }
    }
}