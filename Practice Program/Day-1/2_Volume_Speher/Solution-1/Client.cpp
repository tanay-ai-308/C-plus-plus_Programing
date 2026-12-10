#include <iostream>
#include "Server.h"

using std :: cout;
using std :: cin;
using std :: endl;

int main(void)
{
    double dRadius;

    Sphere Obj1;
    Sphere Obj2(20);
    
    cout<<"Enter the Radius of Circle = ";
    cin>>dRadius;

    Sphere Obj3(dRadius);

    cout<<"Volume of Sphere with no value = "<<Obj1.Volume()<<endl;
    cout<<"Volume of Sphere When Radius is 20 = "<<Obj2.Volume()<<endl;
    cout<<"Volume of Sphere When Radius is "<<dRadius<<" = "<<Obj3.Volume()<<endl;

    return 0;
}