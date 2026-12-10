#include "Server.h"

Sphere :: Sphere()
{
    dRadius = 0.0; 
}

Sphere :: Sphere(double Radius)
{
    dRadius=Radius;
}

double Sphere :: Volume()
{
    double dVolume;

    dVolume = (4/3)*Pi*(dRadius*dRadius*dRadius);
        
    return dVolume;
}