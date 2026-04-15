#include <iostream>
#include <vector>
#include "Methods.h"

using namespace std;

int main(int argc, char** argv) {
    Methods methods;
    vector<double> mydata;
    bool running = true;
    bool data_success = false;
    char choice;
    while(running) {
        cout << "\nМеню:" << endl;
        cout << "1. Ввести информацию (a, b, eps)" << endl;
        cout << "2. Метод левых прямоугольников" << endl;
        cout << "3. Метод средних прямоугольников" << endl;
        cout << "4. Метод правых прямоугольников" << endl;
        cout << "5. Метод трапеций" << endl;
        cout << "6. Метод Симпсона" << endl;
        cout << "7. Метод 3 порядка" << endl;
        cout << "8. Метод 4 порядка" << endl;
        cout << "9. Метод 5 порядка" << endl;
        cout << "ESC. Выход" << endl;
        cout << "Выберите действие: ";
        cin >> choice;
        
        switch (choice) {
            case '1':
                mydata = methods.InputInfo();
                data_success = true;
                break;
            case '2':
                cout << "Выбран Метод левых прямоугольников" << endl;
                if (data_success)
                 methods.TheRungeRule(mydata, "LeftRectangleIntegral", 1);
                break;
            case '3':
                cout << "Выбран Метод средних прямоугольников" << endl;
                if (data_success)
                    methods.TheRungeRule(mydata, "AverageRectangleIntegral", 1);
                break;
            case '4':
                cout << "Выбран Метод правых прямоугольников" << endl;
                if (data_success)
                    methods.TheRungeRule(mydata, "RightRectangleIntegral", 1);
                break;
            case '5':
                cout << "Метод трапеций" << endl;
                if (data_success)
                    methods.TheRungeRule(mydata, "TrapezoidIntegral", 1);
                break;
            case '6':
                cout << "Выбран Метод Симпсона" << endl;
                if (data_success)
                    methods.TheRungeRule(mydata, "SimpsonIntegral", 2);
                break;
            case '7':
                cout << "Выбран Метод 3 порядка" << endl;
                if (data_success)
                    methods.TheRungeRule(mydata, "ThirdOrderIntegral", 3);
                break;
            case '8':
                cout << "Выбран Метод 4 порядка" << endl;
                if (data_success)
                    methods.TheRungeRule(mydata, "FourthOrderIntegral", 4);
                break;
            case '9':
                cout << "Выбран Метод 5 порядка" << endl;
                if (data_success)
                    methods.TheRungeRule(mydata, "FifthOrderIntegral", 5);
                break;
            case 27:
                running = false;
                exit(0);
                break;
            default:
                cout << "Некорректный ввод. Пожалуйста, повторите." << endl;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
        }
    }
   
    return 0;
}
