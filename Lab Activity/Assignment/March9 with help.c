#include<stdio.h>

int MERGE(int size, int array_A[], int array_B[], int merged_array[]);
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
    int merged_array[10];
    int original_merged[10];
    int merged_size;
    int MenuOption;
    char SortOption;
    char AD_Option;
    char TryAgain;
    
    do{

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

    merged_size = MERGE(size, array_A, array_B, merged_array);

    switch(MenuOption){

        case 1:{
        	char choice;
        	
            printf("\nMerged Array: ");
            for(int i=0;i<merged_size;i++){
                printf("%d ", merged_array[i]);
            }
            printf("\n");
        
       		printf("\n\nDo you want to continue to sorting? (y/n): ");
    		scanf(" %c", &choice);

   			if(choice == 'y' || choice == 'Y'){
    		} else {
        	break;
   			  }
   		}
   	

        case 2:{
        	
        	for(int i = 0; i < merged_size; i++){
    			original_merged[i] = merged_array[i];
			}

            printf("\nA. Bubble\n");
            printf("B. Insertion\n");
            printf("C. Selection\n");
            printf("Choose: ");
            scanf(" %c", &SortOption);

            printf("\na. Ascending\n");
            printf("b. Descending\n");
            printf("Choose: ");
            scanf(" %c", &AD_Option);

            switch(SortOption){

                case 'A':
                case 'a':

                    if(AD_Option == 'a' || AD_Option == 'A')
                        ABubble(merged_size, merged_array);
                    else
                        DBubble(merged_size, merged_array);

                break;

                case 'B':
                case 'b':

                    if(AD_Option == 'a' || AD_Option == 'A')
                        AInsertion(merged_size, merged_array);
                    else
                        DInsertion(merged_size, merged_array);

                break;

                case 'C':
                case 'c':

                    if(AD_Option == 'a' || AD_Option == 'A')
                        ASelection(merged_size, merged_array);
                    else
                        DSelection(merged_size, merged_array);

                break;
            }
            
            printf("\n\n------- PRINTING -------\n\n");
            
            printf("\nOriginal Merged Array: ");
			for(int i=0;i<merged_size;i++){
    			printf("%d ", original_merged[i]);
			}

            printf("\nSorted Array: ");
            for(int i=0;i<merged_size;i++){
                printf("%d ", merged_array[i]);
            }

        }
    }
    
    printf("\n\nTry again? (y/n): ");
	scanf(" %c", &TryAgain);
	
	printf("\n\n");

	}while(TryAgain == 'y' || TryAgain == 'Y');
	
    return 0;
}

int MERGE(int size, int array_A[], int array_B[], int merged_array[]) {

    int unique_count = 0;

    for (int i = 0; i < size; i++) {

        int duplicate = 0;

        for (int j = 0; j < unique_count; j++) {
            if (array_A[i] == merged_array[j]) {
                duplicate = 1;
                break;
            }
        }

        if (!duplicate) {
            merged_array[unique_count++] = array_A[i];
        }
    }

    for (int i = 0; i < size; i++) {

        int duplicate = 0;

        for (int j = 0; j < unique_count; j++) {
            if (array_B[i] == merged_array[j]) {
                duplicate = 1;
                break;
            }
        }

        if (!duplicate) {
            merged_array[unique_count++] = array_B[i];
        }
    }

    return unique_count;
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

