#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 500
typedef struct { char date[11]; char category[32]; char note[64]; double amount; } Expense;
static Expense items[MAX]; static int count;
static void save(void){FILE*f=fopen("expenses.csv","w");if(!f)return;for(int i=0;i<count;i++)fprintf(f,"%s,%s,%s,%.2f\n",items[i].date,items[i].category,items[i].note,items[i].amount);fclose(f);}
static void load(void){FILE*f=fopen("expenses.csv","r");if(!f)return;char line[256];while(count<MAX&&fgets(line,sizeof line,f)){if(sscanf(line,"%10[^,],%31[^,],%63[^,],%lf",items[count].date,items[count].category,items[count].note,&items[count].amount)==4)count++;}fclose(f);}
static void add(void){if(count>=MAX){puts("Storage full");return;}Expense*e=&items[count];printf("Date (YYYY-MM-DD): ");scanf("%10s",e->date);printf("Category: ");scanf("%31s",e->category);printf("Note: ");scanf(" %63[^\n]",e->note);printf("Amount: ");scanf("%lf",&e->amount);count++;save();puts("Saved.");}
static void list(void){double total=0;printf("\n%-12s %-16s %-28s %10s\n","Date","Category","Note","Amount");for(int i=0;i<count;i++){printf("%-12s %-16s %-28s %10.2f\n",items[i].date,items[i].category,items[i].note,items[i].amount);total+=items[i].amount;}printf("Total: %.2f across %d entries\n",total,count);}
static void summary(void){for(int i=0;i<count;i++){int first=1;for(int j=0;j<i;j++)if(!strcmp(items[i].category,items[j].category))first=0;if(!first)continue;double t=0;for(int j=0;j<count;j++)if(!strcmp(items[i].category,items[j].category))t+=items[j].amount;printf("%-20s %.2f\n",items[i].category,t);}}
int main(void){load();int choice;do{puts("\nExpense Tracker\n1 Add  2 List  3 Category summary  0 Exit");printf("Choice: ");if(scanf("%d",&choice)!=1)return 0;if(choice==1)add();else if(choice==2)list();else if(choice==3)summary();}while(choice);return 0;}
