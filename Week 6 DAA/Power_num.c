//Write a Code for powering of number using pow() function.

// #include <stdio.h>
// #include <math.h>
// int main(){
//     double base, power, result;
//     printf("Enter Base:");
//     scanf("%lt", &base);
//     printf("Enter power:");
//     scanf("%lf", &power)

//     result = pow(base, power);

//     printf(".1lf raised to the power of %.1lf is .1lf\n", base, power, result);
//     return 0;
// }





#include <stdio.h>
#include <math.h>

int main()
{
    double base, power, result;

    printf("Enter Base: ");
    scanf("%lf", &base);

    printf("Enter power: ");
    scanf("%lf", &power);

    result = pow(base, power);

    printf("%.1lf raised to the power of %.1lf is %.1lf\n",
           base, power, result);

    return 0;
}