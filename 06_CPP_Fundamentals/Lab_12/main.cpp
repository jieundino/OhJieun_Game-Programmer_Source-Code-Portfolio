#include <iostream>
#include <string>
using namespace std;
class Student {
private:
    string name;
    string snum;
    string major;
    int grade;
    int credit;
public:
    Student(string name, string snum, string major, int grade, int credit);
    void setName(string name);
    void setSnum(string snum);
    void setMajor(string major);
    void setGrade(int grade);
    void setCredit(int credit);
    string getName();
    string getSnum();
    string getMajor();
    int getGrade();
    int getCredit();
    void print();
};
Student::Student(string name, string snum, string major, int grade, int credit)
{
    this->name = name;
    this->snum = snum;
    this->major = major;
    this->grade = grade;
    this->credit = credit;
}
void Student::setName(string name) { this->name = name; }
void Student::setSnum(string snum) { this->snum = snum; }
void Student::setMajor(string major) { this->major = major; }
void Student::setGrade(int grade) { this->grade = grade; }
void Student::setCredit(int credit) { this->credit = credit; }
string Student::getName() { return name; }
string Student::getSnum() { return snum; }
string Student::getMajor() { return major; }
int Student::getGrade() { return grade; }
int Student::getCredit() { return credit; }
void Student::print()
{
    cout << "이    름 : " << name << endl;
    cout << "학    번 : " << snum << endl;
    cout << "소속학과 : " << major << endl;
    cout << "학    년 : " << grade << endl;
    cout << "이수학점 : " << credit << endl;
}
class UnderGraduate : public Student {
private:
    string club;
public:
    UnderGraduate(string name, string snum, string major, int grade, int credit, string club);
    void setClub(string club);
    string getClub();
    void print();
};
UnderGraduate::UnderGraduate(string name, string snum, string major, int grade, int credit, string club):Student(name,snum,major,grade,credit)
{
    this->club = club;
}
void UnderGraduate::setClub(string club) { this->club = club; }
string UnderGraduate::getClub() { return club; }
void UnderGraduate::print()
{
    Student::print();
    cout << "동아리명 : " << club << endl;
}
class Graduate : public Student {
private:
    string assistant;
    double srate;
public:
    Graduate(string name, string snum, string major, int grade, int credit, string assistant, double srate);
    void setAssistant(string assistant);
    void setSrate(double srate);
    string getAssistant();
    double getSrate();
    void print();
};
Graduate::Graduate(string name, string snum, string major, int grade, int credit, string assistant, double srate):Student(name, snum, major, grade, credit)
{
    this->assistant = assistant;
    this->srate = srate;
}
void Graduate::setAssistant(string assistant) { this->assistant = assistant; }
void Graduate::setSrate(double srate) { this->srate = srate; }
string Graduate::getAssistant() { return assistant; }
double Graduate::getSrate() { return srate; }
void Graduate::print()
{
    Student::print();
    cout << "조교유형 : " << assistant << endl;
    cout << "장학비율 : " << srate << endl;
}
int main()
{
    Graduate g("홍길동", "00000001", "컴퓨터학과", 2, 21, "실습조교", 0.7);
    UnderGraduate u("홍길서", "00000002", "디지털미디어학과", 1, 80, "게임개발");
    g.print();
    cout << "-------------------------" << endl;
    u.print();
    return 0;
}
