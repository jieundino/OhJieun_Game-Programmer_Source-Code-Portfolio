#include <iostream>
#include <string>
using namespace std;

class Date
{
private:
    int year;
    int month;
    int day;
public:
    Date();
    Date(int y, int m, int d);
    ~Date();
    int getY();
    int getM();
    int getD();
    void setY(int y);
    void setM(int m);
    void setD(int d);
    void print();
};
Date::Date()
{
    year = 0;
    month = 0;
    day = 0;
}
Date::Date(int y, int m, int d)
{
    year = y;
    month = m;
    day = d;
}
Date::~Date()
{ }
int Date::getY() { return year; }
int Date::getM() { return month; }
int Date::getD() { return day; }
void Date::setY(int y) { year = y; }
void Date::setM(int m) { month = m; }
void Date::setD(int d) { day = d; }
void Date::print()
{
    cout << year << "년 " << month << "월 " << day << "일 " << endl;
}

class Employee
{
private:
    string name;
    Date birthDay;
    Date hiredDay;
public:
    Employee(string name, Date birthDay, Date hiredDay);
    ~Employee();
    void print();
};
Employee::Employee(string name, Date birthDay, Date hiredDay)
{
    this->name = name;
    this->birthDay = birthDay;
    this->hiredDay = hiredDay;
}
Employee::~Employee()
{ }
void Employee::print()
{
    cout << "이 름 : " << name << endl;
    cout << "생 일 : ";
    birthDay.print();
    cout << "입사일 : ";
    hiredDay.print();
}

int main()
{
    Date bir(2001, 10, 01);
    Date hir(2020, 10, 01);
    Employee emp("홍길동", bir, hir);
    emp.print();
    return 0;
}
