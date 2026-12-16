#include <iostream>
#include <string>
using namespace std;
class Employee {
private:
    string name;
    int salary;
public:
    Employee() {
        name = "Unknown";
        salary = 0;
    }
    Employee(string name, int salary)
    {
        this->name = name;
        this->salary = salary;
    }
    operator int() const
    {
        return salary;
    }
    friend ostream& operator<<(ostream& os, const Employee& e);
    friend bool operator>(const Employee& e1, const Employee& e2);
};
ostream& operator<<(ostream& os, const Employee& e)
{
    os << e.salary;
    return os;
}
bool operator>(const Employee& e1, const Employee& e2)
{
    if (e1.salary > e2.salary)
        return 1;
    else
        return 0;
}
int main()
{
    Employee e1("홍길동", 100);
    Employee e2("홍길서", 110);
    int salary = e1;
    cout << "홍길동의 salary = " << salary << endl;
    cout << "홍길서의 salary = " << e2 << endl;
    if (e1 > e2)
        cout << "홍길동의 급여가 높다" << endl;
    else
        cout << "홍길서의 급여가 높다" << endl;
    return 0;
}
