#include <iostream>
#include <cmath>
#include <vector>

double f(double xp, double yp);

int main()
{

    std::vector<double> x;
    std::vector<double> y;

    double h = 0.05;
    double yp = 1.3333333333333333;
    double xp = 0;
    int n = 200;
    for(int i = 0; i < n; i++){
        y.emplace_back(yp);
        x.emplace_back(xp);
        yp = yp + h * f(xp, yp);
        xp += h;
    }

    for(int i = 0; i < x.size(); i++){
        std::cout << "(" << x.at(i) << ", " << y.at(i) << "), ";
    }

}

double f(double xp, double yp) {
    double f = 2 * yp * (1 - (yp/4));
    return f;
}