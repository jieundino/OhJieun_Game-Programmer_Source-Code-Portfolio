#pragma once
class Box
{
private:
    double width;
    double height;
    double length;
    bool isEmpty;
public:
    Box();
    Box(double w, double h, double l, bool e);
    double getVolume();
    void setHeight(double h);
    void setWidth(double w);
    void setLength(double l);
    void print();
};
