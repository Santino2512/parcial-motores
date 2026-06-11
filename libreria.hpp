#include <iostream>
#pragma once
#include <stdio.h>


class Motor
{
private:
    double *v;
    double *c;
    double *t;

    int cant;

    double P;
    double S;

public:
    Motor(FILE *f);
    ~Motor();

    void pot_ac(); 
    void pot_ap();

    double getP();
    double getS();
};