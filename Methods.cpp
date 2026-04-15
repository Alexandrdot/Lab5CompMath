#include <iostream>
#include <fstream>
#include <vector>
#include <math.h>
#include "Methods.h"
#include "Function.h"

using namespace std;

vector<double> Methods::InputInfo(){
    vector<double> mydata(3); //[a, b, eps]
    bool valid_input = false;
    
    while (!valid_input) {
        cout << "Введите нижний предел интегрирования: ";
        cin >> mydata[0];

        cout << "Введите верхний предел интегрирования: ";
        cin >> mydata[1];

        cout << "Введите необходимую точность (Пример: -6, точность равна 10^(-6)): ";
        cin >> mydata[2];

        if (cin.fail()) {
            cout << "Ошибка: Введены некорректные данные. Пожалуйста, введите числа." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        if (mydata[1] <= mydata[0]) {
            cout << "Ошибка: Верхний предел интегрирования должен быть больше нижнего." << endl;
            continue;
        }
        if (mydata[2] > 1) {
            cout << "Ошибка: Точность должна быть отрицательным числом (например, -6 для 10^-6)." << endl;
            continue;
        }
        mydata[2] = pow(10, mydata[2]);
        valid_input = true;
    }
    return mydata;
}

void Methods::PrintResult(double integral_value, double h){
    cout << "Вычисленное значение интеграла: "<< integral_value << endl;
    cout << "Шаг: "<< h << endl;
}

void Methods::TheRungeRule(vector<double> mydata, string choice, int order){
    float r = 2;
    double h = (mydata[1] - mydata[0]);
    int iteration = 0;
    int max_iteration = 100;
    float eps = mydata[2];
    double min_h = 5 * 1e-7; //-> мин шаг, дальше смотреть нет смысла, программа очень долго высчитывает следущее приближение
    if (choice == "LeftRectangleIntegral"){
        while (iteration < max_iteration){
            if (h < min_h)
                break;
            double Sh = RectangleIntegral(mydata, "left", h);
            double Shr = RectangleIntegral(mydata, "left", h / r);

            if (abs(Sh - Shr) / (pow(r, order) - 1) < eps){
                PrintResult(Shr, h / r);
                return;
            }
            iteration++;
            h /= r;
        }
        cout << "Метод не нашел значение с заданной точностью, попробуйте увеличить eps" << endl;
    }
    else if (choice == "AverageRectangleIntegral"){
        while (iteration < max_iteration){
            if (h < min_h)
                break;
            double Sh = RectangleIntegral(mydata, "average", h);
            double Shr = RectangleIntegral(mydata, "average", h / r);
            
            if (abs(Sh - Shr) / (pow(r, order) - 1) < eps){
                PrintResult(Shr, h / r);
                return;
            }
            iteration++;
            h /= r;
        }
        cout << "Метод не нашел значение с заданной точностью, попробуйте увеличить eps" << endl;
    }
    else if (choice == "RightRectangleIntegral"){
        while (iteration < max_iteration){
            if (h < min_h)
                break;
            
            double Sh = RectangleIntegral(mydata, "right", h);
            double Shr = RectangleIntegral(mydata, "right", h / r);
            
            if (abs(Sh - Shr) / (pow(r, order) - 1) < eps){
                PrintResult(Shr, h / r);
                return;
            }
            iteration++;
            h /= r;
        }
        cout << "Метод не нашел значение с заданной точностью, попробуйте увеличить eps" << endl;
    }
    else if (choice == "TrapezoidIntegral"){
        while (iteration < max_iteration){
            if (h < min_h)
                break;
            
            double Sh = TrapezoidIntegral(mydata, h);
            double Shr = TrapezoidIntegral(mydata, h / r);

            if (abs(Sh - Shr) / (pow(r, order) - 1) < eps){
                PrintResult(Shr, h / r);
                return;
            }
            iteration++;
            h /= r;
        }
        cout << "Метод не нашел значение с заданной точностью, попробуйте увеличить eps" << endl;
    }
    else if (choice == "SimpsonIntegral"){
        while (iteration < max_iteration){
            if (h < min_h)
                break;
           int segment = (int)((mydata[1] - mydata[0]) / h);
           if (segment % 2 != 0) {
               segment++; //четное количество интервалов  (r = 2 -> четность для h/r соблюдается)
            }
            h = (mydata[1] - mydata[0]) / segment;
            
            double Sh = SimpsonIntegral(mydata, h);
            double Shr = SimpsonIntegral(mydata, h / r);
            if (abs(Sh - Shr) / (pow(r, order) - 1) < eps){
                PrintResult(Shr, h / r);
                return;
            }
            iteration++;
            h /= r;
        }
        cout << "Метод не нашел значение с заданной точностью, попробуйте увеличить eps" << endl;
    }
    else if (choice == "ThirdOrderIntegral"){
        h =(mydata[1] - mydata[0]);
        while (iteration < max_iteration){
            if (h < min_h)
                break;
            int segment = (int)((mydata[1] - mydata[0]) / h);
            
            if (segment % 3 != 0){
                segment = segment + (3 - (segment % 3));
            }
            h = (mydata[1] - mydata[0]) / segment;
            
            double hr = h/r;
            segment = (int)((mydata[1] - mydata[0]) / hr);
            if (segment % 3 != 0){
                segment = segment + (3 - (segment % 3));
            }
            hr = (mydata[1] - mydata[0]) / segment;
            
            double Sh = ThirdOrderIntegral(mydata, h);
            double Shr = ThirdOrderIntegral(mydata, hr);
            
            if (abs(Sh - Shr) / (pow(r, order) - 1) < eps){
                PrintResult(Shr, hr);
                return;
            }
            iteration++;
            h = hr;
        }
        cout << "Метод не нашел значение с заданной точностью, попробуйте увеличить eps" << endl;
    }
    else if (choice == "FourthOrderIntegral"){
        h =(mydata[1] - mydata[0]);
        while (iteration < max_iteration){
            if (h < min_h)
                break;
            int segment = (int)((mydata[1] - mydata[0]) / h);
            
            if (segment % 4 != 0){
                segment = segment + (4 - (segment % 4));
            }
            h = (mydata[1] - mydata[0]) / segment;
            
            double hr = h/r;
            segment = (int)((mydata[1] - mydata[0]) / hr);
            if (segment % 4 != 0){
                segment = segment + (4 - (segment % 4));
            }
            hr = (mydata[1] - mydata[0]) / segment;
            
            double Sh = FourthOrderIntegral(mydata, h);
            double Shr = FourthOrderIntegral(mydata, h);
            
            if (abs(Sh - Shr) / (pow(r, order) - 1) < eps){
                PrintResult(Shr, hr);
                return;
            }
            iteration++;
            h = hr;
        }
        cout << "Метод не нашел значение с заданной точностью, попробуйте увеличить eps" << endl;
    }
    else{
        h =(mydata[1] - mydata[0]);
        while (iteration < max_iteration){
            if (h < min_h)
                break;
            int segment = (int)((mydata[1] - mydata[0]) / h);
            
            if (segment % 5 != 0){
                segment = segment + (5 - (segment % 5));
            }
            h = (mydata[1] - mydata[0]) / segment;
            
            double hr = h/r;
            segment = (int)((mydata[1] - mydata[0]) / hr);
            if (segment % 5 != 0){
                segment = segment + (5 - (segment % 5));
            }
            hr = (mydata[1] - mydata[0]) / segment;
            
            double Sh = FifthOrderIntegral(mydata, h);
            double Shr = FifthOrderIntegral(mydata, h);
            
            if (abs(Sh - Shr) / (pow(r, order) - 1) < eps){
                PrintResult(Shr, hr);
                return;
            }
            iteration++;
            h = hr;
        }
        cout << "Метод не нашел значение с заданной точностью, попробуйте увеличить eps" << endl;
    }
}

double Methods::RectangleIntegral(vector<double> mydata, string choice, double h){
    Function func;
    double integral_value = 0;
    
    if (choice == "left"){
        while (mydata[0] < mydata[1]){ //5.1
            integral_value += func.MyFunction(mydata[0]);
            mydata[0] += h;
        }
        integral_value *= h;
    }
    else if(choice == "average"){
        while (mydata[0] < mydata[1]){
            integral_value += func.MyFunction((mydata[0] + mydata[0] + h) / 2); //5.4
            mydata[0] += h;
        }
        integral_value *= h;
    }
    else{
        mydata[0] += h;
        while (mydata[0] < mydata[1] + h){ //5.3
            integral_value += func.MyFunction(mydata[0]);
            mydata[0] += h;
        }
        integral_value *= h;
    }
    return integral_value;
   
}

double Methods::TrapezoidIntegral(vector<double> mydata, double h){
    Function func;
    double integral_value = h / 2 * (func.MyFunction(mydata[0]) + func.MyFunction(mydata[1])); //сразу закидываем в значение, так как работаем с границами
    
    mydata[0] += h;
    while (mydata[0] < mydata[1]){
        integral_value += h * func.MyFunction(mydata[0]); //5.6
        mydata[0] += h;
    }
    return integral_value;
}

double Methods::SimpsonIntegral(vector<double> mydata, double h){
    Function func;
    double integral_value = 0;
    
    int i = 1;
    for (double x = mydata[0] + h; x < mydata[1]; x+= h){
        if ((i - 1) % 2 == 0){
            integral_value += 4 * func.MyFunction(x);
        }
        else{
            integral_value += 2 * func.MyFunction(x);
        }
        i++;
    }
    integral_value += func.MyFunction(mydata[0]) + func.MyFunction(mydata[1]);
    integral_value *= (h / 3);
    
    return integral_value;
}

double Methods::ThirdOrderIntegral(vector<double> mydata, double h){ // [3/8 1 3 3 1]
    Function func;
    double integral_value = 0;
    
    for (double x = mydata[0]; x < mydata[1]; x+=3*h){ // x0 x1 x2 x3 ->
        integral_value += 1 * func.MyFunction(x);
        integral_value += 3 * func.MyFunction(x + h);
        integral_value += 3 * func.MyFunction(x + 2 * h);
        integral_value += 1 * func.MyFunction(x + 3 * h);
    }
    integral_value *= (3 * h / 8);
    
    return integral_value;
}

double Methods::FourthOrderIntegral(vector<double> mydata, double h){
    Function func;
    double integral_value = 0;
    for (double x = mydata[0]; x < mydata[1]; x+=4*h){
        integral_value += 7 * func.MyFunction(x);
        integral_value += 32 * func.MyFunction(x + h);
        integral_value += 12 * func.MyFunction(x + 2 * h);
        integral_value += 32 * func.MyFunction(x + 3 * h);
        integral_value += 7 * func.MyFunction(x + 4 * h);
    }
    integral_value *= (2 * h / 45);
    
    return integral_value;
}

double Methods::FifthOrderIntegral(vector<double> mydata, double h){
    Function func;
    double integral_value = 0;
    
    for (double x = mydata[0]; x < mydata[1]; x+= 5*h){
        integral_value += 19 * func.MyFunction(x);
        integral_value += 75 * func.MyFunction(x + h);
        integral_value += 50 * func.MyFunction(x + 2 * h);
        integral_value += 50 * func.MyFunction(x + 3 * h);
        integral_value += 75 * func.MyFunction(x + 4 * h);
        integral_value += 19 * func.MyFunction(x + 5 * h);
    }
    integral_value *= (5 * h / 288);
    
    return integral_value;
}
