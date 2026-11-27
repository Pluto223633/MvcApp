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
        for(int j = 0; j < Nstudents; j++){
            printf("PLease Input Student[%d] Grade in Subject[%d]: ", i, j);
            scanf("%d", &grades[i][j]);
        }
    }

    for(int i = 0; i < Nstudents; i++){
        sum = 0;
        for(int j = 0; j < Nstudents; j++){
            sum += grades[i][j];
        }

        average = sum / Nsubjects;
        printf("The Average of Student[%d] is: %d", i, average);
    }

    return 0;
}