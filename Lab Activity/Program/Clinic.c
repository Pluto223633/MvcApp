#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Struct
struct Time{
    int hour;
    int minutes;
    char meridiem[10];
};

struct Date{
    int month;
    int day;
    int year;
};

struct Appointment{
    int ID;
    char patient_name[50];
    char doctor_name[50];
    char specialization[25];
    char sub_specialty[25];
    struct Date schedule_date;
    struct Time schedule_time;
};

// Function
void display_welcome();
void main_menu();
void handle_choice(int *chosen, struct Appointment *schedule, int *count, int max_capacity);

int main(void){

    int max_appointments;
    int choices = -1;
    int *chosen = &choices;
    int appointment_count = 0;
	
	//Validation for num of appointments
	do{
        printf("Enter the maximum number of appointments for today: ");
        if (scanf("%d", &max_appointments) != 1) {
            printf("---Integers only! PLs Try Again.---\n");
            while (getchar() != '\n');
            max_appointments = -1;
        } else {
            // Reject garbage
            int tc = getchar();
            if (tc != '\n' && tc != EOF) {
                while (getchar() != '\n');
                printf("---Integers only! PLs Try Again.---\n");
                max_appointments = -1;
            } else if (max_appointments <= 0) {
                printf("---Invalid Input! 1-100 integers only. PLs Try Again.---\n");
            } else if (max_appointments > 100) {
                printf("---Invalid Input! 100 Max appointments only. PLs Try Again.---\n");
            }
        }
	} while (max_appointments <= 0 || max_appointments > 100);

    system("cls");

    struct Appointment *clinic_schedule = (struct Appointment *)malloc(max_appointments * sizeof(struct Appointment));
    if(clinic_schedule == NULL){
        printf("\nMemory Allocation failed");
        return 1;
    }
	
    // Display Screen
    display_welcome();

    do{
        system("cls");

        main_menu();
		
        printf("\nEnter your choice");
        printf("\n>> ");
        if (scanf("%d", chosen) != 1) {
            while (getchar() != '\n');
            *chosen = -1;
        } else {
            int tc = getchar();
            if (tc != '\n' && tc != EOF) {
                while (getchar() != '\n');
                *chosen = -1;
            }
        }

        handle_choice(chosen, clinic_schedule, &appointment_count, max_appointments);

    }while(*chosen != 0);

    free(clinic_schedule);

    return 0;
}

void display_welcome(){
	
    //getchar();

    printf("\n====================================================================="
            "\n||                                                                 ||"
            "\n||                    +-----------------------+                    ||"
            "\n||                    | SCHOOLCARE POLYCLINIC |                    ||"
            "\n||                    +-----------------------+                    ||"
            "\n||                                                                 ||"
            "\n||                  APPOINTMENT MANAGEMENT SYSTEM                  ||"
            "\n||                           Version x.0                           ||"
            "\n||                                                                 ||"
            "\n=====================================================================");

    printf("\n\n\t\t  [ Press any key to Initialize ]\n\n\t\t\t\t   ");
    getchar();
}

void main_menu(){

    printf("\n====================================================================="
            "\n                         --- MAIN MENU ---"
            "\n====================================================================="
            "\n\n[1] Book an Appointment"
            "\n[2] View Daily Schedule"
            "\n[0] Exit System"
            "\n\n=====================================================================\n");
}

void handle_choice(int *chosen, struct Appointment *schedule, int *count, int max_appointment){

    if(*chosen == 1){

        if(*count >= max_appointment){
            system("cls");
            printf("\nClinic is fully booked for the day!");
            printf("\n\nPress ENTER to continue...");
            getchar();
            return;
        }

        system("cls");

        printf("\n====================================================================="
                "\n                     --- BOOK AN APPOINTMENT ---"
                "\n====================================================================="
                "\nPlease enter the following details\n\n");

        // while(getchar() != '\n');

        do {
            printf("Patient Name         : ");
            fgets(schedule[*count].patient_name,
                    sizeof(schedule[*count].patient_name), stdin);
            schedule[*count].patient_name[
            strcspn(schedule[*count].patient_name, "\n")] = '\0';
            if (schedule[*count].patient_name[0] == '\0')
                printf("Patient name cannot be empty! Please try again.\n");
        } while (schedule[*count].patient_name[0] == '\0');

        do {
            printf("Doctor's Name        : ");
            fgets(schedule[*count].doctor_name,
                    sizeof(schedule[*count].doctor_name), stdin);
            schedule[*count].doctor_name[
            strcspn(schedule[*count].doctor_name, "\n")] = '\0';
            if (schedule[*count].doctor_name[0] == '\0')
                printf("Doctor's name cannot be empty! Please try again.\n");
        } while (schedule[*count].doctor_name[0] == '\0');

        do {
            printf("Specialization       : ");
            fgets(schedule[*count].specialization,
                    sizeof(schedule[*count].specialization), stdin);
            schedule[*count].specialization[
            strcspn(schedule[*count].specialization, "\n")] = '\0';
            if (schedule[*count].specialization[0] == '\0')
                printf("Specialization cannot be empty! Please try again.\n");
        } while (schedule[*count].specialization[0] == '\0');

        do {
            printf("Sub-specialty        : ");
            fgets(schedule[*count].sub_specialty,
                    sizeof(schedule[*count].sub_specialty), stdin);
            schedule[*count].sub_specialty[
            strcspn(schedule[*count].sub_specialty, "\n")] = '\0';
            if (schedule[*count].sub_specialty[0] == '\0')
                printf("Sub-specialty cannot be empty! Please try again.\n");
        } while (schedule[*count].sub_specialty[0] == '\0');
		
        int schedule_conflict;

        do {
            schedule_conflict = 0;

            //Validation for Date
            do {
                printf("Date (MM-DD-YYYY)    : ");

                if (scanf("%d-%d-%d",
                    &schedule[*count].schedule_date.month,
                    &schedule[*count].schedule_date.day,
                    &schedule[*count].schedule_date.year) != 3) {
                    printf("Invalid format! Use MM-DD-YYYY.\n");
                    while (getchar() != '\n');
                    continue;
                }

                // Reject garbage
                {
                    int tc = getchar();
                    if (tc != '\n' && tc != EOF) {
                        while (getchar() != '\n');
                        printf("Invalid format! Use MM-DD-YYYY.\n");
                        continue;
                    }
                }

                if (schedule[*count].schedule_date.month < 1 || schedule[*count].schedule_date.month > 12) {
                    printf("Invalid month!\n");
                    continue;
                }

                if (schedule[*count].schedule_date.year > 2030) {
                    printf("Invalid year! Year must be between 2026 and 2030.\n");
                    continue;
                }

                // Minimum date: today 05-23-2026 â€” no past dates allowed
                if (schedule[*count].schedule_date.year < 2026 ||
                    (schedule[*count].schedule_date.year == 2026 &&
                    schedule[*count].schedule_date.month < 5) ||
                    (schedule[*count].schedule_date.year == 2026 &&
                    schedule[*count].schedule_date.month == 5 &&
                    schedule[*count].schedule_date.day < 23)) {
                    printf("Invalid date! Cannot book past dates. Minimum date is 05-23-2026.\n");
                    continue;
                }

                int leap = (schedule[*count].schedule_date.year % 4 == 0 &&
                    schedule[*count].schedule_date.year % 100 != 0) ||
                    (schedule[*count].schedule_date.year % 400 == 0);

                int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
                if (leap) days[1] = 29;

                if (schedule[*count].schedule_date.day < 1 ||
                    schedule[*count].schedule_date.day >
                    days[schedule[*count].schedule_date.month - 1]) {
                    printf("Invalid day for this month!\n");
                    continue;
                }
                break;
            } while (1);

            //Validation for Time
            do {
                printf("Time (HH:MM AM/PM)   : ");
                if (scanf("%d:%d %s",
                    &schedule[*count].schedule_time.hour,
                    &schedule[*count].schedule_time.minutes,
                    schedule[*count].schedule_time.meridiem) != 3) {

                    printf("Invalid format! Use HH:MM AM/PM.\n");
                    while (getchar() != '\n');
                    continue;
                }

                if (schedule[*count].schedule_time.hour < 1 ||
                    schedule[*count].schedule_time.hour > 12) {

                    printf("Invalid hour!\n");
                    continue;
                }

                if (schedule[*count].schedule_time.minutes < 0 ||
                    schedule[*count].schedule_time.minutes > 59) {

                    printf("Invalid minutes!\n");
                    continue;
                }

                if (strcmp(schedule[*count].schedule_time.meridiem, "AM") != 0 &&
                    strcmp(schedule[*count].schedule_time.meridiem, "PM") != 0 &&
                    strcmp(schedule[*count].schedule_time.meridiem, "am") != 0 &&
                    strcmp(schedule[*count].schedule_time.meridiem, "pm") != 0) {
                    printf("Invalid format! Use AM/am or PM/pm only.\n");
                    continue;
                }

                // Convert meridiem to uppercase so output always shows AM/PM
                int k;
                for (k = 0; schedule[*count].schedule_time.meridiem[k]; k++) {
                    schedule[*count].schedule_time.meridiem[k] =
                        toupper(schedule[*count].schedule_time.meridiem[k]);
                }

                break;
            } while (1);

            // Check for doctor time conflict against existing appointments
            int i;
            for (i = 0; i < *count; i++) {
                if (strcmp(schedule[i].doctor_name, schedule[*count].doctor_name) == 0 &&
                    schedule[i].schedule_date.month   == schedule[*count].schedule_date.month &&
                    schedule[i].schedule_date.day     == schedule[*count].schedule_date.day   &&
                    schedule[i].schedule_date.year    == schedule[*count].schedule_date.year  &&
                    schedule[i].schedule_time.hour    == schedule[*count].schedule_time.hour  &&
                    schedule[i].schedule_time.minutes == schedule[*count].schedule_time.minutes &&
                    strcmp(schedule[i].schedule_time.meridiem,
                            schedule[*count].schedule_time.meridiem) == 0) {
                    schedule_conflict = 1;
                    break;
                }
            }

            if (schedule_conflict) {
                printf("\n[!] Schedule conflict! %s already has an appointment at %02d:%02d %s.\n",
                    schedule[*count].doctor_name,
                    schedule[*count].schedule_time.hour,
                    schedule[*count].schedule_time.minutes,
                    schedule[*count].schedule_time.meridiem);
                printf("    Please enter a different date and time.\n\n");
            }

        } while (schedule_conflict);

        schedule[*count].ID = 1000 + *count;

        printf("\n\nAppointment Successfully Added!");
        printf("\nAppointment ID: %d", schedule[*count].ID);

        (*count)++;

        printf("\n\nPress ENTER to continue...");
        getchar();
    }

    else if(*chosen == 2){

        int i;

        system("cls");

        printf("\n=============================================================================================================================================");
        printf("\n                                                              --- SCHEDULE ---");
        printf("\n=============================================================================================================================================");

        printf("\n%-6s %-20s %-20s %-20s %-30s %-20s %-12s %-10s",
            "ID",
            "Patient Name",
            "Doctor",
            "Specialization",
            "Sub-Specialty",
            "Date",
            "Time",
            "Status");

        printf("\n=============================================================================================================================================");

        if(*count == 0){
            printf("\n\nNo appointments scheduled.\n");
        }

        for(i = 0; i < *count; i++){

            printf("\n%-6d %-20s %-20s %-20s %-30s %02d-%02d-%04d           %02d:%02d %-2s     %-10s",
                    schedule[i].ID,
                    schedule[i].patient_name,
                    schedule[i].doctor_name,
                    schedule[i].specialization,
                    schedule[i].sub_specialty,
                    schedule[i].schedule_date.month,
                    schedule[i].schedule_date.day,
                    schedule[i].schedule_date.year,
                    schedule[i].schedule_time.hour,
                    schedule[i].schedule_time.minutes,
                    schedule[i].schedule_time.meridiem,
                    "Scheduled");
        }

        printf("\n=============================================================================================================================================");
        printf("\n Total Records: %d", *count);
        printf("\n=============================================================================================================================================");

        printf("\n\nPress ENTER to go back...");
        getchar();
    }

    else if(*chosen == 0){

        system("cls");

        printf("\nThank you for using the program");
    }

    else{

        printf("\nInvalid Choice!");

        printf("\nPress ENTER to continue...");
        getchar();
    }
}
