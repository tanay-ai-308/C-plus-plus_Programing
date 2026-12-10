
#include <iostream>
#include "Server.h"

using std::cout;
using std::endl;

int main(void)
{
    auto Ret1 = Sphere::Volume();
    auto Ret2 = Sphere::Volume(10);
    auto Ret3 = Sphere::Volume(20.34);

    auto Radius = Sphere::GetRadius<double>();

    cout << "Volume of sphere with 0 parameter = "<< Ret1 << endl;
    
    cout << "Volume of sphere with int parameter = "<< Ret2 << endl;

    cout << "Volume of sphere with double parameter = "<< Ret3 << endl;

    cout << "Volume of sphere with user parameter = "<< Sphere::Volume(Radius) << endl;

    return 0;
}