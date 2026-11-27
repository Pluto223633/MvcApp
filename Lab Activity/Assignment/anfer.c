#include <stdio.h>
#include <stdlib.h>

void KOMPUTE(float *pointA, float *pointB, int size);

int main(void){

    float *pointA, *pointB;
    int size;
    int result, c;
    char runAgain = 'y';

    // Main program loop
    while(runAgain == 'y' || runAgain == 'Y'){
        // Title Page
        printf("\t\tSUM OF TWO SUCCEEDING ELEMENTS\n");

        // Size of Array
        printf("\n\t+-- Size of Array");
        // Looping for Invalid Input
        while(1){
            printf("\n\t| >>> ");
            result = scanf("%d", &size);

            // If invalid input, enter another loop
            if(result != 1){
                printf("\t| Invalid Input! Only Integers are accepted.");
                while((c = getchar()) != '\n' && c != EOF);
                continue;
            }

            // Check if there's garbage after the integer (like .5)
            c = getchar();
            if(c != '\n' && c != EOF){
                printf("\t| Invalid Input! Only Integers are accepted.");
                while((c = getchar()) != '\n' && c != EOF);
                continue;
            }
            break;
        }
        printf("\t+-------------------\n");

    // Memory Allocation
    pointA = (float *)malloc(size * sizeof(float));
    if(pointA == NULL){
        printf("Memory allocation failed\n");
        return 1;
    }

    // Input numbers
    printf("\n\t+-- Enter %d numbers\n", size);
    for(int i = 0; i < size; i++){
        while(1){
            printf("\t| >>> ");
            result = scanf("%f", &pointA[i]);
            if(result != 1){
                printf("\t| Invalid input. Only numbers are accepted\n");
                while((c = getchar()) != '\n' && c != EOF);
                continue;
            }

            // Check if there's value after the number (like extra characters)
            c = getchar();
            if(c != '\n' && c != EOF){
                printf("\t| Invalid input. Only numbers are accepted\n");
                while((c = getchar()) != '\n' && c != EOF);
                continue;
            }
            break;
        }
    }

    // Allocate memory for pointB (size - 1 elements)
    pointB = (float *)malloc((size - 1) * sizeof(float));
    if(pointB == NULL){
        printf("Memory allocation failed\n");
        return 1;
    }

    // Process
    KOMPUTE(pointA, pointB, size);

    // Clear console screen
    system("cls");

    // Title
    printf("\t\t\t   SUM OF TWO SUCCEEDING ELEMENTS\n\n");

    // Output pointA
    printf("\t\t  Values of Point A\t\t  Values of Point B");
    printf("\n\t\t+-------------------+\t\t+-------------------+");
    printf("\n\t\t   INDEX  |  VALUE   \t\t   INDEX  |  VALUE   ");
    printf("\n\t\t+-------------------+\t\t+-------------------+");
    for(int i = 0; i < size - 1; i++){
        printf("\n\t\t     %d    |   %.2f    \t\t     %d    |   %.2f    ", i, pointA[i], i, pointB[i]);
        printf("\n\t\t+-------------------+\t\t+-------------------+");
    }

    // Last row of pointA
    printf("\n\t\t     %d    |   %.2f    ", size - 1, pointA[size - 1]);
    printf("\n\t\t+-------------------+");

    // Clear memory
    free(pointA);
    free(pointB);

    // Ask if user wants to run again
    while(1){
        printf("\n\nDo you want to run again? (y/n): ");
        runAgain = getchar();
        // Clear the input buffer
        while((c = getchar()) != '\n' && c != EOF);
        
        if(runAgain == 'y' || runAgain == 'Y' || runAgain == 'n' || runAgain == 'N'){
            break;
        }
        printf("Invalid input! Please enter 'y' or 'n'.\n");
    }

    // If user said no, ask for confirmation
    if(runAgain == 'n' || runAgain == 'N'){
        while(1){
            printf("Are you sure you want to exit? (y/n): ");
            char confirm = getchar();
            // Clear the input buffer
            while((c = getchar()) != '\n' && c != EOF);
            
            if(confirm == 'y' || confirm == 'Y'){
                runAgain = 'n'; // Exit the main loop
                break;
            }
            else if(confirm == 'n' || confirm == 'N'){
                runAgain = 'y'; // Go back to the main loop
                break;
            }
            printf("Invalid input! Please enter 'y' or 'n'.\n");
        }
    }

    system("cls");
    }

    printf("\n\nThank you for using this program!\n");
    return 0;
}

// FUNCTION KOMPUTE
void KOMPUTE(float *pointA, float *pointB, int size){
    for(int i = 0; i < size - 1; i ++){
        pointB[i] = pointA[i] + pointA[i + 1];
    }
}