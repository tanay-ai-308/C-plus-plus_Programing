#ifndef SERVER_H
#define SERVER_H

#define Pi 3.142

class Sphere
{
    private:
    double dRadius;
    
    public:
    Sphere();
    Sphere(double Radius);
    double Volume();
};

#endif