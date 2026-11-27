/*#include <stdio.h>
#include <stdlib.h>

void KOMPUTE(int *PointA, int *Point_B, int size);

int main() {
    int size = 10;
    
    
    int *PointA = (int *)malloc(size * sizeof(int));
    int *Point_B = (int *)malloc((size - 1) * sizeof(int));
    
  
    if (PointA == NULL || Point_B == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }
    
    printf("Enter 10 numbers for PointA:\n");
    for (int i = 0; i < size; i++) {
        printf("Element %d: ", i + 1);
        
      
          while (scanf("%d", (PointA + i)) != 1) {
            printf("Invalid input! Please enter a number: ");
            while (getchar() != '\n'); 
        }
    }
    
 

    KOMPUTE(PointA, Point_B, size);
    
    printf("\n--- RESULTS ---\n");
    
    printf("Point_A:\n");
    for (int i = 0; i < size; i++) {
    printf("%d ", *(PointA + i)); 
    }
    
    printf("\n\nPoint_B (Sum of succeeding elements):\n");
    for (int i = 0; i < size - 1; i++) {
        printf("%d ", *(Point_B + i));
    }
    printf("\n");
    
      free(PointA);
    free(Point_B);
    
    return 0;
}

void KOMPUTE(int *PointA, int *Point_B, int size) {
    for (int i = 0; i < size - 1; i++) {
     
        *(Point_B + i) = *(PointA + i) + *(PointA + i + 1);
    }
}*/


#include <stdio.h>
#include <malloc.h>

void KOMPUTE(int *A, int *B, int N);

int main (void) 
{
	int *PointA, *Point_B, N=0;
	printf("Compute and Print the Sum of Two Succeeding Elements\nUsing Dynamic Memory Allocation\n\n");
	printf("Input size: ");
	scanf("%d", &N);
	
PointA = (int*) malloc(N *sizeof(int));
Point_B = (int*) malloc(N *sizeof(int));

	if (PointA == NULL || Point_B == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

	printf("Enter content of %d numbers (PointA):\n", N);
		for(int ctr=0; ctr<N; ctr++)
		{ 
			printf("Number %d: ", ctr + 1);
			while (scanf("%d", &PointA[ctr]) != 1){
			printf("Invalid input! (Enter a number only)\nNumber %d: ", ctr + 1);
            while (getchar() != '\n');
			}
        }		
	
	printf("\nPrinting Input Numbers (PointA) and\nSum of Two Succeeding Elements (Point_B)\n\n");
	for(int ctr=0; ctr<N; ctr++)
	{ 
		printf("%d\t", (PointA[ctr]));
	}
	
	KOMPUTE(PointA, Point_B, N);
	
	printf("\n");
	
	free(PointA);
    free(Point_B);
	
	return 0;
}

void KOMPUTE(int *PointA, int *Point_B, int N)
{
	for(int ctr=0; ctr<N-1; ctr++)
	{
		Point_B[ctr] = PointA[ctr] + PointA[ctr+1];
	}
	printf("\n");
		for(int ctr=0; ctr<N-1; ctr++)
		{ 
			printf("    %d\t", Point_B[ctr]);
		}
}