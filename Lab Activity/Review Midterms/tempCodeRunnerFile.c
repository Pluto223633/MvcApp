#include <stdio.h>
#include <string.h>

void Military_Time(int time);

int main() {
    char input[20];
    int input_time;
    char extra;

    printf("Enter military time (0000 to 2400): ");
    
    if (scanf("%19s", input) != 1) {
        printf("Input error.\n");
        return 1;
    }

    if (strlen(input) != 4) {
        printf("Input error: Time must be exactly 4 digits (e.g., 0930).\n");
        return 1;
    }

    if (sscanf(input, "%d%c", &input_time, &extra) != 1) {
        printf("Input error: Invalid format (no letters or symbols allowed).\n");
        return 1;
    }

    if (input_time < 0 || input_time > 2400) {
        printf("Input error: Value must be between 0 and 2400.\n");
        return 1;
    }

    Military_Time(input_time);
    return 0;
}

void Military_Time(int time) {
    int hours = time / 100;
    int minutes = time % 100;
    char period[] = "AM";

    if (minutes >= 60) {
        printf("Input error: Minutes cannot be 60 or greater.\n");
        return;
    }

    if (hours == 0 || hours == 24) {
        hours = 12;
    } else if (hours == 12) {
        period[0] = 'P';
    } else if (hours > 12) {
        hours = hours - 12;
        period[0] = 'P';
    }

    printf("Converted time: %d:%02d %s\n", hours, minutes, period);
}