#include <iostream>
#include "Server.h"

using std::cout;
using std::endl;
using std::cin;

void Triangle::Area()
{
    double Height;
    double Base;

    cout << "\nEnter Height = ";
    cin >> Height;

    cout << "\nEnter Base = ";
    cin >> Base;

    cout << "\nArea of triangle = "<< (0.5 * Height * Base) << endl;
}
