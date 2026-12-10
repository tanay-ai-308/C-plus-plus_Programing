#ifndef SERVER_H
#define SERVER_H

#include <iostream>

class Triangle
{
    public:

    static void Area(void);

    template <typename T1, typename T2>
    static void Area(T1 Height, T2 Base)
    {
        std::cout << "\nArea of Triangle = "
                  << (0.5 * Height * Base) << std::endl;
    }
};

#endif
