
#ifndef SERVER_H
#define SERVER_H

#include <iostream>

#define Pi 3.142

class Sphere
{
    public:

    template <typename T1 = double>
    static auto Volume(T1 t1Radius = 0)
    {
        T1 t1Volume;

        t1Volume = (4.0 / 3.0) * Pi *
                   (t1Radius * t1Radius * t1Radius);

        return t1Volume;
    }

    template <typename T2>
    static auto GetRadius()
    {
        T2 t2Value;

        std::cout << "Enter Radius = ";
        std::cin >> t2Value;

        return t2Value;
    }
};

#endif