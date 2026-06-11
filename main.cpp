#include <iostream>
#include "libreria.hpp"

int main()
{
    FILE *f1 = fopen("motor1.dat", "rb");

    if(f1 == NULL)
    {
        std::cout << "Error al abrir el archivo 1" << std::endl;
        return 1;
    }

    FILE *f2 = fopen("motor2.dat", "rb");

    if(f2 == NULL)
    {
        std::cout << "Error al abrir el archivo 2" << std::endl;
        fclose(f1);
        return 1;
    }

    FILE *f3 = fopen("motor3.dat", "rb");

    if(f3 == NULL)
    {
        std::cout << "Error al abrir el archivo 3" << std::endl;
        fclose(f1);
        fclose(f2);
        return 1;
    }

    Motor m1(f1);
    Motor m2(f2);
    Motor m3(f3);

    std::cout << "\nMotor 1" << std::endl;
    m1.pot_ac();
    m1.pot_ap();

    std::cout << "\nMotor 2" << std::endl;
    m2.pot_ac();
    m2.pot_ap();

    std::cout << "\nMotor 3" << std::endl;
    m3.pot_ac();
    m3.pot_ap();

    double P1 = m1.getP();
    double P2 = m2.getP();
    double P3 = m3.getP();

    double S1 = m1.getS();
    double S2 = m2.getS();
    double S3 = m3.getS();

    std::cout << "\nComparacion final" << std::endl;

    if(P1 > P2 && P1 > P3 && S1 < S2 && S1 < S3)
    {
        std::cout << "El motor 1 tiene mayor P y menor S" << std::endl;
    }
    else if(P2 > P1 && P2 > P3 && S2 < S1 && S2 < S3)
    {
        std::cout << "El motor 2 tiene mayor P y menor S" << std::endl;
    }
    else if(P3 > P1 && P3 > P2 && S3 < S1 && S3 < S2)
    {
        std::cout << "El motor 3 tiene mayor P y menor S" << std::endl;
    }
    else
    {
        std::cout << "Ningun motor cumple ambas condiciones al mismo tiempo" << std::endl;
    }

    fclose(f1);
    fclose(f2);
    fclose(f3);
    return 0;
}