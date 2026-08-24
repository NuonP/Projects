#include <iostream>
#include <cmath>
#include <iomanip>
#include <vector>

struct object{
    double mass = 0;
    double x = 0;
    double y = 0;
    std::vector<double> coordinates_x;
    std::vector<double> coordinates_y;

    double velocity_x = 0;
    double velocity_y = 0;
    double velocity = sqrt(pow(velocity_x, 2) + pow(velocity_y, 2));
    double acceleration_x = 0;
    double acceleration_y = 0;
};

int main()
{

    double G = 6.674 * pow(10, -11);
    double c = 299792458;

    object object1;
    object object2;

    object1.mass = 2 * pow(10, 30);
    object2.mass = 2 * pow(10, 30);

    object1.x = 0;
    object1.y = 0;
    object2.x = 1.5 * pow(10, 11);
    object2.y = 0;

    object1.velocity_x = 0;
    object1.velocity_y = 3000;
    object2.velocity_x = 0;
    object2.velocity_y = 4 * 6000;

    double time_interval = 1 * 365 * 24 * 3600;
    double dt = 1;
    double repetitions = time_interval / 2;
    double data_points = 1;
    double divisor = 1;
    double denominator = 24 * 3600;

/*
    object1.x = 27308252887.187740325927734;
    object1.y = 2890290055.899474620819092;
    object2.x = 148634587355.639068603515625;
    object2.y = 15722035497.205486297607422;

    object1.velocity_x = 89135.499714911420597;
    object1.velocity_y = 7700.469473448546523;
    object2.velocity_x = -4456.774985745436425;
    object2.velocity_y = 23764.976526327565807;

    double time_interval = 1 * 365 * 3600;
    double dt = 1;
    double repetitions = time_interval / 2;
    double data_points = 1;
    double divisor = 1;
    double denominator = 1800;
*/

//-------------------------------------------------------------------------------------------------------

    std::cout << std::fixed << std::setprecision(15);

    for(double i = 1; i <= repetitions; i++){

        double delta_xp = object2.x - object1.x;
        double delta_yp = object2.y - object1.y;
        double delta_x = object1.x - object2.x;
        double delta_y = object1.y - object2.y;

        double rp = sqrt(pow(delta_xp, 2) + pow(delta_yp, 2));
        if(rp == 0){
            rp = 0.000001;
        }
        double r = sqrt(pow(delta_x, 2) + pow(delta_y, 2));
        if(r == 0){
            r = 0.000001;
        }

        double cos_thetap = delta_xp / rp;
        double sin_thetap = delta_yp / rp;
        double cos_theta = delta_x / r;
        double sin_theta = delta_y / r;

        object1.acceleration_x = ((G * object2.mass) / pow(rp, 2)) * cos_thetap;
        object1.acceleration_y = ((G * object2.mass) / pow(rp, 2)) * sin_thetap;
        object2.acceleration_x = ((G * object1.mass) / pow(r, 2)) * cos_theta;
        object2.acceleration_y = ((G * object1.mass) / pow(r, 2)) * sin_theta;

        object1.velocity_x = object1.acceleration_x * dt + object1.velocity_x;
        object1.velocity_y = object1.acceleration_y * dt + object1.velocity_y;
        object2.velocity_x = object2.acceleration_x * dt + object2.velocity_x;
        object2.velocity_y = object2.acceleration_y * dt + object2.velocity_y;

        object1.x = object1.velocity_x * dt + object1.x;
        object1.y = object1.velocity_y * dt + object1.y;
        object2.x = object2.velocity_x * dt + object2.x;
        object2.y = object2.velocity_y * dt + object2.y;

//-------------------------------------------------------------------------------------------------------

        if(i == denominator * data_points){
            data_points++;
            if(data_points >= 1){
                object1.coordinates_x.emplace_back(object1.x);
                object1.coordinates_y.emplace_back(object1.y);

                object2.coordinates_x.emplace_back(object2.x);
                object2.coordinates_y.emplace_back(object2.y);
            }
        }
    }

    std::cout << "Data points: " << data_points;

    std::cout << "Object 1: " << '\n';
    for(double i = 0; i < object1.coordinates_y.size(); i++){
        std::cout << "(" << object1.coordinates_x.at(i) << ", " << object1.coordinates_y.at(i) << "), ";
    }

    std::cout << '\n';

    std::cout << "Object 2: " << '\n';
    for(double i = 0; i < object2.coordinates_y.size(); i++){
        std::cout << "(" << object2.coordinates_x.at(i) << ", " << object2.coordinates_y.at(i) << "), ";
    }

    std::cout << '\n';

    std::cout << "LAST STATS:" << '\n';
    std::cout << "Object 1 position: " << '\n';;
    std::cout << "(" << object1.x << ", " << object1.y << "), " << '\n';;
    std::cout << "Object 2 position: ";
    std::cout << "(" << object2.x << ", " << object2.y << ")" << '\n';
    std::cout << "Velocities (x, y):";
    std::cout << "(1): " << object1.velocity_x << ", "<< object1.velocity_y << '\n';
    std::cout << "(2): " << object2.velocity_x << ", " << object2.velocity_y;
    return 0;
}

/*
    double delta_x = object1.x - object2.x;
    double delta_y = object1.y - object2.y;

    double r = sqrt(pow(delta_x, 2) + pow(delta_y, 2));

    if(r == 0){
        r = 0.000000001;
    }

    double cos_theta = delta_x / r;
    double sin_theta = delta_y / r;

    object2.acceleration_x = ((G * object1.mass) / pow(r, 2)) * cos_theta;
    object2.acceleration_y = ((G * object1.mass) / pow(r, 2)) * sin_theta;

    object2.velocity_x = object2.acceleration_x * dt + object2.initial_velocity_x;
    object2.velocity_y = object2.acceleration_y * dt + object2.initial_velocity_y;

    object2.x = object2.velocity_x * dt + object2.x;
    object2.y = object2.velocity_y * dt + object2.y;
*/

    /*
    //initial position
    std::cout << "What is object 1's current x position on a cartesian graph?: ";
    std::cin >> object1.x;
    std::cout << "What is object 1's current y position on a cartesian graph?: ";
    std::cin >> object1.y;
    std::cout << "\n";

    std::cout << "What is object 2's current x position on a cartesian graph?: ";
    std::cin >> object2.x;
    std::cout << "What is object 2's current y position on a cartesian graph?: ";
    std::cin >> object2.y;
    std::cout << "\n";

    //mass
    std::cout << "What is object 1's mass?: ";
    std::cin >> object1.mass;
    std::cout << "\n";

    std::cout << "What is object 2's mass?: ";
    std::cin >> object2.mass;
    std::cout << "\n";

    //initial velocity
    std::cout << "What is object 1's initial velocity in the x direction?: ";
    std::cin >> object1.initial_velocity_x;
    std::cout << "What is object 1's initial velocity in the y direction?: ";
    std::cin >> object1.initial_velocity_y;
    std::cout << "\n";

    std::cout << "What is object 2's initial velocity in the x direction?: ";
    std::cin >> object2.velocity_x;
    std::cout << "What is object 2's initial velocity in the y direction?: ";
    std::cin >> object2.velocity_y;
    std::cout << "\n";

    std::cout << "How much time would elapse (in seconds)?: ";
    std::cin >> time_interval;
    std::cout << "\n";
    */