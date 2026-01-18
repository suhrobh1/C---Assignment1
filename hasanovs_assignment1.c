// CS374 Operating Systems I
// Assignment 1
// Author: Suhrob Hasanov
// hasanovs@orgonstate.edu

#include <stdio.h>
#include <math.h>

#define P 3.14159265359

// Helper function for calculating a
double aCalculator(double r, double ha)
{
    double a = sqrt((r * r) - (ha * ha));
    return a;
}

// Helper function for calculating b
double bCalculator(double r, double hb)
{
    double b = sqrt((r * r) - (hb * hb));
    return b;
}

// Helper function for calculating h
double hCalculator(double ha, double hb)
{
    double h = ha - hb;
    return h;
}

// Helper function for calculating top surface area
double topSurfaceArea(double r, double ha)
{
    double a = aCalculator(r, ha);
    double topSA = P * (a * a);
    return topSA;
}

// Helper function for calculating bottom surface area
double bottomSurfaceArea(double r, double hb)
{
    double b = bCalculator(r, hb);
    double bottomSA = P * (b * b);
    return bottomSA;
}

// Helper function for calculating lateral surface area
double lateralSurfaceArea(double r, double ha, double hb)
{
    double h = hCalculator(ha, hb);
    double lateralSA = 2 * P * r * h;
    return lateralSA;
}

// Helper function for calculating total surface area
double totalSurfaceArea(double r, double ha, double hb)
{
    double totalSA = topSurfaceArea(r, ha) + bottomSurfaceArea(r, hb) + lateralSurfaceArea(r, ha, hb);
    return totalSA;
}

// Helper function for calculating volume
double volumeCalculator(double r, double ha, double hb)
{
    double a = aCalculator(r, ha);
    double b = bCalculator(r, hb);
    double h = hCalculator(ha, hb);
    double volume = (P * h * (3 * (a * a) + 3 * (b * b) + (h * h))) / 6;
    return volume;
}

// Helper function for collecting segment dimensions
int dataGetter(double *radius, double *heightTop, double *heightBottom)
{
    // Getting radius
    printf("What is the radius of the sphere (R)?\n");
    scanf("%lf", radius);

    // Getting top height
    printf("What is the height of the top area of the spherical segment (ha)?\n");
    scanf("%lf", heightTop);

    // Getting bottom height
    printf("What is the height of the bottom area of the spherical segment (hb)?\n");
    scanf("%lf", heightBottom);

    // Display all collected data
    printf("Entered data: R = %.2f, ha = %.2f, hb = %.2f.\n", *radius, *heightTop, *heightBottom);
}

int main(void)
{
    // Variable declarations
    int segmentCount; // Number of segments to be calculated
    double radius;
    double heightTop;
    double heightBottom;
    double areaSum;
    double volumeSum;
    double areaAvg = 0.0;   // Placeholder for areas average
    double volumeAvg = 0.0; // Placeholder for volumes average

    printf("How many spherical segments you want to evaluate [2-10]?\n");
    scanf("%d", &segmentCount);

    // Validating input from user
    while (segmentCount < 2 || segmentCount > 10)
    {
        printf("How many spherical segments you want to evaluate [2-10]?\n");
        scanf("%d", &segmentCount);
    }

    // Initiallizing arrays that will hold areas and volumes
    double surfaceAreas[segmentCount];
    double volumes[segmentCount];

    // Validating segment dimensions, runs while correct data is not provided
    int segmentEnumerator = 0;
    while (segmentCount > segmentEnumerator)
    {
        printf("Obtaining data for spherical segment number %d\n", segmentEnumerator);

        // Calling dataGetter
        dataGetter(&radius, &heightTop, &heightBottom);

        while (radius <= 0 || heightTop <= 0 || heightBottom <= 0 || radius < heightTop || radius < heightBottom || heightTop < heightBottom)
        {
            printf("Invalid Input\n");
            printf("Obtaining data for spherical segment number %d\n", segmentCount);
            // Calling dataGetter
            dataGetter(&radius, &heightTop, &heightBottom);
        }

        double totalSurfaceAreaResult = totalSurfaceArea(radius, heightTop, heightBottom);
        double volumeCalculatorResult = volumeCalculator(radius, heightTop, heightBottom);

        // Appending values to the array
        surfaceAreas[segmentEnumerator] = totalSurfaceAreaResult;
        volumes[segmentEnumerator] = volumeCalculatorResult;

        printf("Total Surface Area = %.2f Volume = %.2f\n", totalSurfaceAreaResult, volumeCalculatorResult);

        segmentEnumerator++;
    }
    // Adding up areas and volumes
    for (int i = 0; i < segmentCount; i++)
    {
        areaSum += surfaceAreas[i];
        volumeSum += volumes[i];
    }
    // Calculating average of area and volume
    areaAvg = areaSum / segmentCount;
    volumeAvg = volumeSum / segmentCount;
    printf("Total average results:\n");
    printf("Average Surface Area = %.2f Average Volume = %.2f\n", areaAvg, volumeAvg);
}
