#include <iostream>
#include <string>
#define PI 3.141592
using namespace std;
class Shape
{
protected:
    int width;
    int height;
public:
    Shape(int width, int height):width(width),height(height) {}
    virtual void print() = 0;
    int getWidth() { return width; }
    int getHeight() { return height; }
    void setWidth(int w) { width = w; }
    void setHeight(int h) { height = h; }
};
class TwoDimShape : public Shape
{
private:
    int area;
public:
    TwoDimShape(int width, int height):Shape(width, height), area(0){}
    virtual double getArea() = 0;
    void print() {}
};
class ThreeDimShape : public Shape
{
private:
    int volume;
public:
    ThreeDimShape(int width, int height) :Shape(width, height), volume(0){}
    virtual double getVolume() = 0;
    void print() {}
};
class Rectangle : public TwoDimShape
{
public:
    Rectangle(int width, int height):TwoDimShape(width, height){}
    double getArea() { return width * height; }
    void print()
    {
        cout << "Rectangle" << endl;
        cout << "면적 : " << getArea() << endl;
    }
};
class Ellipse : public TwoDimShape
{
public:
    Ellipse(int width, int height) :TwoDimShape(width, height) {}
    double getArea() { return width * height * PI / 4; }
    void print()
    {
        cout << "Ellipse" << endl;
        cout << "면적 : " << getArea() << endl;
    }
};
class Triangle : public TwoDimShape
{
public:
    Triangle(int width, int height) :TwoDimShape(width, height) {}
    double getArea() { return width * height / 2; }
    void print()
    {
        cout << "Triangle" << endl;
        cout << "면적 : " << getArea() << endl;
    }
};
class Sphere : public ThreeDimShape
{
private:
    int radius;
public:
    Sphere(int width, int height, int radius) :ThreeDimShape(width, height),radius(radius) {}
    double getVolume() { return ((double)3 / 4) * radius * radius * radius * PI; }
    void print()
    {
        cout << "Sphere" << endl;
        cout << "체적 : " << getVolume() << endl;
    }
};
class Cube : public ThreeDimShape
{
private:
    int base;
public:
    Cube(int width, int height, int base) :ThreeDimShape(width, height), base(base) {}
    double getVolume() { return width * height * base; }
    void print()
    {
        cout << "Cube" << endl;
        cout << "체적 : " << getVolume() << endl;
    }
};
class Cylinder : public ThreeDimShape
{
private:
    int radius;
public:
    Cylinder(int width, int height, int radius) :ThreeDimShape(width, height), radius(radius) {}
    double getVolume() { return radius * radius * PI * height; }
    void print()
    {
        cout << "Cylinder" << endl;
        cout << "체적 : " << getVolume() << endl;
    }
};
void printShape(Shape* s)
{
    s->print();
}
int main(void)
{
    TwoDimShape* arrayOfTwo[3] = { new Ellipse(1, 2), new Rectangle(3, 4), new Triangle(5, 6) };
    ThreeDimShape* arrayOfThree[3] = { new Sphere(7, 8, 9), new Cube(10, 11, 12), new Cylinder(13, 14, 15) };
    for (int i = 0; i < 3; i++)
    {
        printShape(arrayOfTwo[i]);
        printShape(arrayOfThree[i]);
    }
    return 0;
}
