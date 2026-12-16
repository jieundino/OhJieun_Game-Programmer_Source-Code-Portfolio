#include <iostream>
#include <string>
#include "Employee.h"
using namespace std;

int main()
{
    Employee emplo;
    emplo.setName("홍길동");
    emplo.setPhone("000-0000-0000");
    emplo.setSalary(4000000);
    cout << "이름 : " << emplo.getName() << ", 전화번호 : " << emplo.getPhone() << ", 연봉 : " << emplo.getSalary() << "원" << endl;
}
