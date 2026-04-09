#include <iostream>
#include "UnikPojter.h"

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
    UnikPojter<A> pojter = zbudujUnik<A>(3.4, 5.11);

    std::cout << (*pojter).getDrugaWartosc() << "\n";

    UnikPojter<A> pojter2;

    //pojter2 = pojter blad kompilacji

    pojter2 = std::move(pojter);

    std::cout << (*pojter2).getDrugaWartosc()  << "\n";

    UnikPojter<A> pojter3 = std::move(pojter2);

    std::cout << (*pojter3).getDrugaWartosc() << "\n";


    return 0;
}
