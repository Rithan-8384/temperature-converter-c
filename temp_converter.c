/*
 * Temperature Converter (Celsius - Fahrenheit)
 * 26GE005 Problem Solving Using C - Mini Project (Title 5)
 * Concepts: if-else, loops, functions, type conversion
 */
#include <stdio.h>
#include <stdlib.h>

#define ZERO_C (-273.15)   /* absolute zero in Celsius */
#define ZERO_F (-459.67)   /* absolute zero in Fahrenheit */
#define LIMIT 1000000.0

double toFahrenheit(double c);
double toCelsius(double f);
double readNumber(const char *prompt, double min, double max);
void printCategory(double c);

double toFahrenheit(double c)
{
    return c * 9 / 5 + 32;
}

double toCelsius(double f)
{
    return (f - 32) * 5 / 9;
}

/* Ask until a number within the range is typed */
double readNumber(const char *prompt, double min, double max)
{
    char line[64], extra;
    double value;
    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\nInput closed.\n");
            exit(0);
        }
        if (sscanf(line, "%lf %c", &value, &extra) == 1 &&
            value >= min && value <= max)
            return value;
        printf("Invalid input. Enter a value from %.2f to %.2f.\n", min, max);
    }
}

/* Describe how the temperature feels */
void printCategory(double c)
{
    if (c <= 0)
        printf("Category: Freezing\n");
    else if (c < 20)
        printf("Category: Cold\n");
    else if (c < 30)
        printf("Category: Pleasant\n");
    else if (c < 40)
        printf("Category: Hot\n");
    else
        printf("Category: Very hot\n");
}

int main(void)
{
    int choice, i;
    double c, f, start, end;

    do {
        printf("\n===== TEMPERATURE CONVERTER =====\n");
        printf("1. Celsius to Fahrenheit\n2. Fahrenheit to Celsius\n");
        printf("3. Conversion table\n4. Exit\n");
        /* explicit type conversion: double to int */
        double typed = readNumber("Enter your choice: ", 1, 4);
        choice = (int)typed;

        if (typed != choice) {
            printf("Choice must be a whole number.\n");
            choice = 0;
        } else if (choice == 1) {
            c = readNumber("Celsius: ", ZERO_C, LIMIT);
            printf("%.2f C = %.2f F\n", c, toFahrenheit(c));
            printCategory(c);
        } else if (choice == 2) {
            f = readNumber("Fahrenheit: ", ZERO_F, LIMIT);
            c = toCelsius(f);
            printf("%.2f F = %.2f C\n", f, c);
            printCategory(c);
        } else if (choice == 3) {
            start = readNumber("Start (C): ", -273, 1000);
            end = readNumber("End (C): ", start, start + 50);
            printf("\n%10s %12s\n", "Celsius", "Fahrenheit");
            for (i = 0; start + i <= end; i++)
                printf("%10.2f %12.2f\n", start + i, toFahrenheit(start + i));
        } else {
            printf("Thank you.\n");
        }
    } while (choice != 4);

    return 0;
}
