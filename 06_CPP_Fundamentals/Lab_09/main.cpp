#include <iostream>
using namespace std;
class Complex {
public:
    friend Complex operator+(const Complex& c1, const Complex& c2);
    friend ostream& operator<<(ostream& os, const Complex& c);
    ostream& operator<<(ostream& os);
    Complex(double r, double i) { re = r; im = i; }
    Complex(double r) { re = r; im = 0; }
    Complex() { re = im = 0; }
private:
    double re, im;
};
Complex operator+(const Complex& c1, const Complex& c2)
{
    Complex c(0,0);
    c.re = c1.re + c2.re; c.im = c1.im + c2.im;
    return c;
}
ostream& operator<<(ostream& os, const Complex& c)
{
    os << c.re << " + " << c.im << "i" << endl;
    return os;
}
ostream& Complex::operator<<(ostream& os)
{
    os << re << " + " << im << "i" << endl;
    return os;
}
int main()
{
    Complex c1(1,2), c2(3,4);
    Complex c3 = c1 + c2;
    c1 << cout;
    cout << c3 << endl;
    c3 = c3 + 1;
    cout << c3 << endl;
    cout << "c1, c2, c3 : " << endl;
    c3 << (c2 << (c1 << cout));
    cout << endl;
    cout << "c1, c2, c3 : " << endl;
    cout << c1 << c2 << c3 << endl;
    return(0);
}
