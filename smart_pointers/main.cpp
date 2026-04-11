#include <iostream>
#include "SzerdPojter.h"

class A
{
    private:    
        double wartosc;
        double drugaWartosc;

    public:
        A(double a, double b): wartosc(a), drugaWartosc(b) {}
        ~A() = default;
        double getWartosc() {return wartosc;}
        double getDrugaWartosc() {return drugaWartosc;}

};

int main(int argc, char const *argv[])
{
    SzerdPojter<int> ptr1 = zbudujSzerd<int>(600);

    std::cout << *ptr1 << " "<< ptr1.count() << "\n";

    SzerdPojter<int> ptr2 = ptr1;

    std::cout << *ptr2 << " "<< ptr2.count() << "\n";
    std::cout << *ptr1 << " "<< ptr1.count() << "\n";

    SzerdPojter<int> ptr3 = zbudujSzerd<int>(222);

    ptr3 = ptr1;

    std::cout << *ptr3 << " "<< ptr3.count() << "\n";
    std::cout << *ptr2 << " "<< ptr2.count() << "\n";
    std::cout << *ptr1 << " "<< ptr1.count() << "\n";


    SzerdPojter<int> ptr4 = std::move(ptr1);


    std::cout << *ptr3 << " "<< ptr3.count() << "\n";
    std::cout << *ptr2 << " "<< ptr2.count() << "\n";
    std::cout << *ptr4 << " "<< ptr4.count() << "\n";


    return 0;
}
 