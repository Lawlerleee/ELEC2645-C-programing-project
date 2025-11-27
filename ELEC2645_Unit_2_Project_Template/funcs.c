#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "funcs.h"

double g_resistors[MAX_RESISTORS];
int g_resistor_count = 0;

/* An array of power supply voltages */
static const double g_supplies[] = {5.0, 9.0, 12.0, 15.0};
static const int g_supply_count = sizeof(g_supplies) / sizeof(g_supplies[0]);

/*read file -> resistors.txt*/
void load_resistor_table(const char *filename)
{
    FILE *fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf("Warning: cannot open %s\n", filename);
        g_resistor_count = 0;
        return;
    }

    char line[100];
    g_resistor_count = 0;

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (g_resistor_count >= MAX_RESISTORS)
            break;

        g_resistors[g_resistor_count] = atof(line);
        g_resistor_count++;
    }

    fclose(fp);

    printf("Loaded %d resistors from %s\n",
           g_resistor_count, filename);
}

/* open file which recording the results of calculation*/
void save_to_history(const char *text)
{
    FILE *fp = fopen("records.txt", "a");
    /*“a" means append which every data will record after last one*/

    if (fp != NULL)
    /*"NULL" means an empty pointer which check whether the file has been opened successfully*/
    {
        fprintf(fp, "%s\n", text);
        fclose(fp);
    }
    else
    {
        printf("Error: cannot open records.txt\n");
    }
}

/* To prevent users from entering random inputs that the code cannot recognize as their specific demands, 
only allow users to input the options I provide. If the input is not one of the provided options, 
keep looping until a correct one is entered.*/
static double get_double(const char *prompt)
{
    double value;
    int result;

    while (1)
    {
        printf("%s", prompt);
        result = scanf("%lf", &value);

        if (result == 1)
            return value;

        printf("Invalid input!\n");

        while (getchar() != '\n');
    }
}

/* 1. Series circuit */
void menu_item_1()
{
    double R1 = get_double("Enter R1 (ohm): ");
    double R2 = get_double("Enter R2 (ohm): ");

    double Req = R1 + R2;
    printf("R_total = %.4f ohm\n", Req);

    char record[200];
    sprintf(record, "[Series] R1=%.2f R2=%.2f => R_total=%.4f",
            R1, R2, Req);
    save_to_history(record);
}

/*2. parallel circuit*/
void menu_item_2()
{
    double R1 = get_double("Enter R1 (ohm): ");
    double R2 = get_double("Enter R2 (ohm): ");

    double Req = (R1 * R2) / (R1 + R2);
    printf("R_total = %.4f ohm\n", Req);

    char record[200];
    sprintf(record, "[Parallel] R1=%.2f R2=%.2f => R_total=%.4f",
            R1, R2, Req);
    save_to_history(record);
}

/* 3. Voltage Divider*/
void menu_item_3()
{
    double Vin = get_double("Enter Vin (V): ");
    double R1 = get_double("Enter R1 (ohm): ");
    double R2 = get_double("Enter R2 (ohm): ");

    double Vout = Vin * (R2 / (R1 + R2));
    printf("Vout = %.4f V\n", Vout);

    char record[200];
    sprintf(record, "[Divider] Vin=%.2f R1=%.2f R2=%.2f => Vout=%.4f",
            Vin, R1, R2, Vout);
    save_to_history(record);
}

/*4.Ohm"s Law*/
void menu_item_4()
{
    printf("1. V = I * R\n");
    printf("2. I = V / R\n");

    int mode;
    scanf("%d", &mode);

    if (mode == 1)
    {
        double I = get_double("Enter I: ");
        double R = get_double("Enter R: ");

        double V = I * R;
        printf("V = %.4f V\n", V);

        char record[200];
        sprintf(record, "[Ohm] I=%.3f R=%.2f => V=%.3f",
                I, R, V);
        save_to_history(record);
    }
    else if (mode == 2)
    {
        double V = get_double("Enter V: ");
        double R = get_double("Enter R: ");

        double I = V / R;
        printf("I = %.4f A\n", I);

        char record[200];
        sprintf(record, "[Ohm] V=%.2f R=%.2f => I=%.4f",
                V, R, I);
        save_to_history(record);
    }
}

/* 5. select power supply + select resistor */
void menu_item_5()
{
    printf("Power supplies:\n");

    for (int i = 0; i < g_supply_count; i++)
        printf("%d. %.1f V\n", i + 1, g_supplies[i]);

    int supply_choice;
    scanf("%d", &supply_choice);

    double V = g_supplies[supply_choice - 1];

    printf("\n1. Choose resistor from file\n");
    printf("2. Enter by hand\n");

    int mode;
    scanf("%d", &mode);

    double R;

    if (mode == 1)
    {
        printf("Resistor list:\n");

        for (int i = 0; i < g_resistor_count; i++)
            printf("%d. %.2f ohm\n", i + 1, g_resistors[i]);

        int r_choice;
        scanf("%d", &r_choice);

        R = g_resistors[r_choice - 1];
    }
    else
    {
        R = get_double("Enter resistance: ");
    }

    double I = V / R;
    double P = V * I;

    printf("I = %.4f A\n", I);
    printf("P = %.4f W\n", P);

    char record[200];
    sprintf(record, "[Power] V=%.2f R=%.2f I=%.4f P=%.4f",
            V, R, I, P);
    save_to_history(record);
}

/* 6. view history*/
void menu_item_6()
{
    FILE *fp = fopen("records.txt", "r");

    if (fp == NULL)
    {
        printf("No history found.\n");
        return;
    }

    char line[200];
    int count = 1;

    while (fgets(line, sizeof(line), fp))
    {
        printf("%d. %s", count, line);
        count++;
    }

    fclose(fp);
}

/* 7.unit conversion*/
void menu_item_7()
{
    double value = get_double("Enter a numerical value: ");

    printf("1. Ohm -> kOhm & MOhm\n");
    printf("2. kOhm -> Ohm & MOhm\n");
    printf("3. MOhm -> Ohm & kOhm\n");
    printf("4. A -> mA & uA\n");
    printf("5. mA -> A & uA\n");
    printf("6. uA -> A & mA\n");
    printf("7. V -> mV & uV\n");
    printf("8. mV -> V & uV\n");
    printf("9. uV -> V & mV\n");

    int choice;
    scanf("%d", &choice);

    char record[200];

    if (choice == 1)
    {
        printf("kOhm = %.3f\n", value / 1000);
        printf("MOhm = %.4f\n", value / 1000000);
        sprintf(record, "[Unit] %.3f ohm converted", value);
    }
    else if (choice == 2)
    {
        printf("Ohm = %.3f\n", value * 1000);
        printf("MOhm = %.4f\n", value / 1000);
        sprintf(record, "[Unit] %.3f kOhm converted", value);
    }
    else if (choice == 3)
    {
        printf("Ohm = %.3f\n", value * 1000000);
        printf("kOhm = %.4f\n", value * 1000);
        sprintf(record, "[Unit] %.3f MOhm converted", value);
    }
    else if (choice == 4)
    {
        printf("mA = %.3f\n", value*1000);
        printf("uA = %.4f\n", value*1000000);
        sprintf(record, "[unit]%.3f A converted", value);
    }
    else if (choice == 5)
    {
        printf("A = %.3f\n", value/1000);
        printf("uA = %.4f\n", value*1000);
        sprintf(record, "[unit]%.3f A converted", value);
    }
    else if (choice == 6)
    {
        printf("A = %.3f\n", value/1000000);
        printf("mA = %.4f\n", value/1000);
        sprintf(record, "[unit]%.3f A converted", value);
    } 
    else if (choice == 7)
    {
        printf("mV = %.3f\n", value*1000);
        printf("uV = %.4f\n", value*1000000);
        sprintf(record, "[unit]%.3f A converted", value);
    }
     else if (choice == 8)
    {
        printf("V = %.3f\n", value/1000);
        printf("uV = %.4f\n", value*1000);
        sprintf(record, "[unit]%.3f A converted", value);
    }
    else
    {
        printf("V = %.3f\n", value/1000000);
        printf("mV = %.4f\n", value/1000);
        sprintf(record, "[unit]%.3f A converted", value);
    }
    save_to_history(record);
}

