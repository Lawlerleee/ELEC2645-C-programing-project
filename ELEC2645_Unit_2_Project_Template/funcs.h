#ifndef FUNCS_H
#define FUNCS_H
/*header guard*/
#define MAX_RESISTORS 100/*maximum the number of resistors is 100*/
extern double g_resistors[MAX_RESISTORS];
extern int g_resistor_count;
void load_resistor_table(const char *filename);
void menu_item_1();
void menu_item_2();
void menu_item_3();
void menu_item_4();
void menu_item_5();
void menu_item_6();
void menu_item_7();
#endif