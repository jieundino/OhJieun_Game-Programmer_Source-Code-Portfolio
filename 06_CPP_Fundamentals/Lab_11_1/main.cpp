#include <iostream>
#include <string>
using namespace std;
class Shape {
private:
    double height;
    double width;
public:
    Shape(double h, double w)
    {
        height = h;
        width = w;
    }
    void setHeight(double h)
    {
        height = h;
    }
    void setWidth(double w)
    {
        width = w;
    }
    double getHeight()
    {
        return height;
    }
    double getWidth()
    {
        return width;
    }
};
class Rectangle : public Shape
{
public:
    double getArea();
    Rectangle(double h = 0, double w = 0);
    ~Rectangle(){}
};
Rectangle::Rectangle(double h, double w) :Shape(h, w){}
double Rectangle::getArea()
{
    return getHeight() * getWidth();
}
class Triangle : public Shape
{
public:
    double getArea();
    Triangle(double h = 0, double w = 0);
    ~Triangle(){}
};
Triangle::Triangle(double h, double w) :Shape(h, w){}
double Triangle::getArea()
{
    return (getHeight() * getWidth())*1/2;
}
int main()
{
    Rectangle r(5, 2);
    Triangle t(3, 5);
    cout << "Rectangle(5,2)의 면적 : " << r.getArea() << endl;
    cout << " Triangle(3,5)의 면적 : " << t.getArea() << endl;
    return 0;
}
