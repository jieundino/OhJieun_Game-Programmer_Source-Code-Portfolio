#include <iostream>
using namespace std;

class Rectangle
{
private:
    int height;
    int width;
    int area;
public:
    void setHeight(int h);
    void setWidth(int w);
    int getWidth();
    int getHeight();
    int getArea();
};
void Rectangle::setHeight(int h) { height = h; }
void Rectangle::setWidth(int w) { width = w; }
int Rectangle::getWidth() { return width; }
int Rectangle::getHeight() { return height; }
int Rectangle::getArea() { return area = width * height; }

int main()
{
    Rectangle r1;
    r1.setHeight(3);
    r1.setWidth(7);
    cout << "Width = " << r1.getWidth() << endl;
    cout << "Height = " << r1.getHeight() << endl;
    cout << "Area = " << r1.getArea() << endl << endl;
    return 0;
}
