#include <iostream>
#include <vector>
#include <matplot/matplot.h>

struct Point2D
{
    std::vector<float> x;
    std::vector<float> y;
};



float func(float x, float y1, float y2){ //PLACE AS MANY y as the order of the diff. eq.
    
    //place the function that solves the highest order derivative 
    // Such as: d^n/dt^n = f(t,y,y',y'',...,y^(n-1))
    // EX: y''+2y'-3y=5
    // y'' = 5-2y'+3y
    return {5+3*y1-2*y2}; 
}

Point2D forward_euler(float x0, float y1_x0, float y2_x0, float x_final){ //place as many initial conditions as needed for the IVP
    Point2D numbers;
    float step = 1e-3;
    while (x0<x_final){
        y1_x0 = y1_x0+step*y2_x0;
        y2_x0 = y2_x0+step*(func(x0, y1_x0, y2_x0));
        numbers.x.push_back(x0);
        numbers.y.push_back(y1_x0);
        x0=x0+step;
    }    
    return numbers;
}



int main(){
    //INIT conditions for IVP

    float x0 = 0;
    float y1_x0 = 1;
    float y2_x0 = 0;

    Point2D res = forward_euler(x0, y1_x0, y2_x0, 10);
    

    matplot::plot(res.x, res.y);
    matplot::xlabel("x");
    matplot::ylabel("y");
    matplot::title("Test Plot");

    matplot::show();
    return 0;
}

