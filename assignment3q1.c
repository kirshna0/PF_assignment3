#include <stdio.h>

double calculateRepayment(double loan, double Ir, int years){
    if (loan<=0 || years == 0){
        return 0;
    }
    double I = loan/years;
    double r = loan - I;
    r+= r*Ir;
    printf ("Year %d: Remaining Loan = %0.3f\n", (4-years), r);

    return I+calculateRepayment(r,Ir,years - 1);
}

int main (){
    double loan, Ir;
    int years;
    double paid  = calculateRepayment(100000,0.05,3);
    printf ("total repayment in 3 years is %lf", paid);

    
}

/* Tracing 
  year 1
  I = 100000/3 = 33333.33
  100000-33333.33 = 66666.67
  after 5% interest
  66666.67+3333.33 = 70000
  year 1: remaining loan = 70000

  year 2
  70000/2 = 35000
  35000+1750 = 36750
  year 2: remaining loan = 36750

  year 3
  36750/1 = 36750 = 0
  I = 0+0 = 0
  year 3: remaining loan = 0

  tital repayment 
  33333.33 + 35000 + 36750
  105083.33

  Recursion helps here because each year has previous amount and year by year loan decreases and recursion tracks those things
  it has the loan for each other and it has base case to stop when years are 0 or loan has been paid.


*/