#pragma once
#include <string>
using namespace std;

class Movie
{
private:
    string name;
    string director;
    double point;
public:
    Movie();
    Movie(string n, string d, double p);
    string getName();
    double getPoint();
    void setName(string n);
    void setDirector(string d);
    void setPoint(double p);
    void print();
};
