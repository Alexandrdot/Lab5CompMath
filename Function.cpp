#include "Function.h"
#include <vector>
#include <iostream>
#include <math.h>

using namespace std;

double Function::MyFunction(double x){
    
    double y = log(x) / pow((1.2 + 0.3 * x), 0.5); ///<-- функция по вариантам
    
    return y;
}
