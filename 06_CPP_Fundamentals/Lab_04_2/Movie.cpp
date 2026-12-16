#include <iostream>
#include <string>
#include "Movie.h"
using namespace std;

Movie::Movie()
{
    name = "";
    director = "";
    point = 0.0;
}
Movie::Movie(string n, string d, double p)
{
    name = n;
    director = d;
    point = p;
}
string Movie::getName() { return name; }
double Movie::getPoint() { return point; }
void Movie::setName(string n) { name = n; }
void Movie::setDirector(string d) { director = d; }
void Movie::setPoint(double p) { point = p; }
void Movie::print()
{
    cout << "영화제목 : " << name << endl;
    cout << "감 독 : " << director << endl;
    cout << "평 점 : " << point << endl;
}
