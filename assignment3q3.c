#include<stdio.h>
#include <string.h>

typedef struct emp {
    int id;
    char name[50];
    char designation[50];
    int salary;

} emp;

void displayEmployees(struct emp x[], int n){
    printf ("--------------------------------------------\n");
    printf ("ID\tName\tDesignation\tsalary\n");
    printf ("--------------------------------------------\n");
    for(int i = 0; i<n; i++){
        printf ("%d\t%s\t %s\t\t%d\n", x[i].id, x[i].name, x[i].designation, x[i].salary);
    }
    printf ("--------------------------------------------\n");

    return;
}

void HighestSalary(struct emp x[], int n){
     int highest_salary = x[0].salary;
     int index = 0;
     for (int i = 0; i<n;i++){
        if (x[i].salary > highest_salary){
            highest_salary = x[i].salary;
            index = i;
        }
     }
     printf ("Employee with highest salary of: %d\n", highest_salary);
     printf ("%d\t%s\t %s\t %d\n", x[index].id, x[index].name, x[index].designation, x[index].salary);

}
 void searchEmployees(struct emp x[], int n){
    int sId,choice;
    char sName[50];
    int flag = 0;
    printf ("Enter 1 to search by id and 2 to search ny name: ");
    scanf ("%d", &choice);
    switch (choice){
        case 1: {
            printf ("Enter Id you want to search: ");
            scanf ("%d", &sId);
            for (int i = 0; i<n; i++){
                if (x[i].id == sId){
                flag = 1;
                break;}
            }
            if (flag){
                printf ("ID found\n");
            }else {
                printf ("ID not found\n");
            }
            break;
        }

        case 2: {
            printf ("Enter Name to search: ");
            scanf ("%s", sName);
            for (int i = 0; i<n; i++){
            if (strcmp(x[i].name, sName)==0){
                flag = 1;
                break;     
        }
    }
        if (flag){
            printf ("Name found\n");
        }else {
            printf ("Not found\n");
        }
        break;
    }
        default:
        printf ("Wrong choice");
    }
    
 }
 




int main ()
{
    int n, c;
    printf ("Enter the number of employees whose data you want to store: ");
    scanf ("%d", &n);
    emp empinfo [n];
    printf ("Enter the ID, Name, Designation, salary respectively: ");
    for (int i = 0; i<n; i++){
        scanf ("%d", &empinfo[i].id);
        scanf ("%s", empinfo[i].name);
        scanf ("%s", empinfo[i].designation);
        scanf ("%d", &empinfo[i].salary);


    }

    printf ("Enter\n1 to display Employess\n2 to find employee with highest salary\n3 to search employee\n4 to exit");
    scanf ("%d", &c);
    if (c == 1){
        displayEmployees(empinfo, n);
    }
    else if (c == 2){
        HighestSalary(empinfo, n);
    }
    else if (c == 3){
        searchEmployees(empinfo, n);
    }
    else if (c == 4){
        return 0;
    }else {
        printf ("Invalid choice");
    }


}


/* I will make a fuction to update the salary which will have parameters structure array, size and threshold.
And as array is deacyed to pointers when passing to function. It's value will bw passed by reference
function will be
void bonus (struct emp x[], int n, int threshold){
for (Int i = 0; i<n; i++){
    if (x[i].salary < threshold){
         x[i].salary += x[i].salary*0.1;
    }
}

}
*/