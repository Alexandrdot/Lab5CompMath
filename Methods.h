using namespace std;

class Methods{
public:
    vector<double> InputInfo();
    void PrintResult(double integral_value, double h);
    void TheRungeRule(vector<double> mydata, string choice, int order);
    double RectangleIntegral(vector<double> mydata, string choice, double h);
    double TrapezoidIntegral(vector<double> mydata, double h);
    double SimpsonIntegral(vector<double> mydata, double h);
    double ThirdOrderIntegral(vector<double> mydata, double h);
    double FourthOrderIntegral(vector<double> mydata, double h);
    double FifthOrderIntegral(vector<double> mydata, double h);
};
