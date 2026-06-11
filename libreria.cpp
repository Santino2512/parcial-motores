#include <iostream>
#include <cmath>
#include "libreria.hpp"

Motor::Motor(FILE *f)
{
    fseek(f, 0, SEEK_END);

    cant = ftell(f) / (3 * sizeof(double));

    v = new double[cant];
    c = new double[cant];
    t = new double[cant];

    fseek(f, 0, SEEK_SET);

    for(int i = 0; i < cant; i++)
    {
        fread(&v[i], sizeof(double), 1, f);
        fread(&c[i], sizeof(double), 1, f);
        fread(&t[i], sizeof(double), 1, f);
    }

    P = 0.0;
    S = 0.0;
}

Motor::~Motor()
{
    delete[] v;
    delete[] c;
    delete[] t;
}

void Motor::pot_ac()
{
    double tmax = 0.0;
    double tmin = 0.0;

    for(int i = 0; i < cant; i++)
    {
        if(i == 0)
        {
            tmax = t[i];
            tmin = t[i];
        }
        else
        {
            if(t[i] > tmax)
            {
                tmax = t[i];
            }

            if(t[i] < tmin)
            {
                tmin = t[i];
            }
        }
    }

    double suma = 0.0;

    for(int i = 0; i < cant; i++)
    {
        suma = suma + v[i] * c[i];
    }

    P = (1.0 / (tmax - tmin)) * suma;

    std::cout << "Potencia activa: " << P << std::endl;
}

void Motor::pot_ap()
{
    double sumaV = 0.0;
    double sumaC = 0.0;

    for(int i = 0; i < cant; i++)
    {
        sumaV = sumaV + v[i] * v[i];
        sumaC = sumaC + c[i] * c[i];
    }

    double Vrms = sqrt(sumaV / cant);
    double Irms = sqrt(sumaC / cant);

    S = Vrms * Irms;

    std::cout << "Potencia aparente: " << S << std::endl;
}

double Motor::getP()
{
    return P;
}

double Motor::getS()
{
    return S;
}
