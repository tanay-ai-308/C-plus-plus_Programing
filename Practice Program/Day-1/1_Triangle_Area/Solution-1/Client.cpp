#include <iostream>
#include "Server.h"

using std::cout;
using std::endl;

int main (void)
{
    Triangle obj1;
    Triangle obj2(20,10);

    auto Ret = obj1.Area();
    cout<<"Area of default triangle = "<<Ret<<endl;

    Ret = obj2.Area();
    cout<<"Area of triangle (20,10 ) = "<<Ret<<endl;
}