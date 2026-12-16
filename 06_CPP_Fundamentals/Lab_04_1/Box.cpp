#include <iostream>
#include "Box.h"
using namespace std;

Box::Box()
{
    width = 5;
    height = 6;
    length = 7;
    isEmpty = true;
}
Box::Box(double w, double h, double l, bool e)
{
    width = w;
    height = h;
    length = l;
    isEmpty = e;
}
double Box::getVolume() { return width * height * length; }
void Box::setHeight(double h) { height = h; }
void Box::setWidth(double w) { width = w; }
void Box::setLength(double l) { length = l; }
void Box::print() { cout << "부피는 : " << width * height * length << endl; }
