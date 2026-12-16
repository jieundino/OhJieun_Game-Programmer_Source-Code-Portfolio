// 2026-12-16: AI-assisted revision of the 2021 coursework.
#include <cassert>
#include <iostream>

class MyData
{
public:
    explicit MyData(int value) : m_pnData(new int(value)) {}
    MyData(const MyData& d) : m_pnData(new int(*d.m_pnData)) {}
    MyData& operator=(const MyData& d)
    {
        if (this != &d)
            *m_pnData = *d.m_pnData;
        return *this;
    }
    ~MyData() { delete m_pnData; }
    int getData() const { return *m_pnData; }
    void setData(int value) { *m_pnData = value; }
private:
    int* m_pnData;
};

int main()
{
    MyData a(10), b(a), c(0), d(0);
    a.setData(20);
    assert(a.getData() == 20 && b.getData() == 10);
    std::cout << "PASS: copy construction (20, 10)\n";
    c = a;
    a.setData(30);
    assert(c.getData() == 20 && a.getData() == 30);
    c.setData(40);
    assert(a.getData() == 30 && c.getData() == 40);
    std::cout << "PASS: copy assignment and independent values\n";
    const MyData& alias = c;
    c = alias;
    assert(c.getData() == 40);
    std::cout << "PASS: self-assignment\n";
    d = b = c;
    c.setData(50);
    assert(d.getData() == 40 && b.getData() == 40);
    b.setData(60);
    assert(d.getData() == 40 && c.getData() == 50);
    std::cout << "PASS: chained assignment\n";
}
