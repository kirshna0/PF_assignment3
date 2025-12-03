#include <stdio.h>
 int calculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets){
    if (fuel<=0){
        printf ("Planet %d: Fuel depleted. Mission failed\n", planet -1);
        return 0;
    }

    if (planet > totalPlanets){
        printf ("All planets visited successfully\n");
        return 1;
    }

    fuel -= consumption;

    fuel += recharge;

    if (planet%4 == 0){
        fuel += solarBonus;
    }

    printf ("Planet %d: Fuel remaining = %d\n", planet, fuel);

    return calculateFuel(fuel, consumption, recharge, solarBonus, planet+1, totalPlanets);

 }
int main(){

    int fuel,consumption, recharge, solarBonus, totalPlanets;

    printf ("Enter fuel: ");
    scanf ("%d", &fuel);

    printf ("Enter fuel consumption per planet: ");
    scanf ("%d", &consumption);

    printf ("Enter gravitational recharge amount: ");
    scanf ("%d",&recharge);

    printf ("Enter solar recharge bonus (every 4th planet): ");
    scanf ("%d", &solarBonus);

    printf ("Enter total planets: ");
    scanf ("%d", &totalPlanets);

    int result = calculateFuel(fuel, consumption, recharge, solarBonus, 1, totalPlanets);

    if (result == 1){
        printf ("Mission completed\n");
    }else {
        printf ("Mission failed! low fuel");
    }


     
    return 0;
}