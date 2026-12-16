#include "Rectangle.h"

void Rectangle::setHeight(int h) { height = h; }
void Rectangle::setWidth(int w) { width = w; }
int Rectangle::getWidth() { return width; }
int Rectangle::getHeight() { return height; }
int Rectangle::getArea()
{
    area = width * height;
    return area;
}
