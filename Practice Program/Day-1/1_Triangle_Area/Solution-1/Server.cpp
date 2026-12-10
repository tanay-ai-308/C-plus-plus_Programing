#include "Server.h"

Triangle::Triangle()
{
    this->dHeight = 0.0;
    this->dBase = 0.0;
}
    
Triangle::Triangle(double Height,double Base)
{
    this->dHeight = Height;
    this->dBase = Base;
}

double Triangle::Area()
{
    double dArea = 0.5*(dHeight*dBase);
    return dArea;
}