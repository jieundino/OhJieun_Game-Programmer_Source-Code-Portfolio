#include <iostream>
#include <string>
using namespace std;
class Animal
{
private:
    int age;
    int weight;
    string type;
public:
    Animal() {}
    Animal(int age, int weight, string type)
    {
        this->age = age;
        this->weight = weight;
        this->type = type;
    }
    void eat();
    void sleep();
    int getAge();
    void setAge(int age);
    int getWeight();
    void setWeight(int weight);
    string getType();
    void setType(string type);
    void showAnimal();
};
void Animal::eat() { cout << "Animal::eat()" << endl; }
void Animal::sleep() { cout << "Animal::sleep()" << endl; }
int Animal::getAge() { return age; }
void Animal::setAge(int age) { this->age = age; }
int Animal::getWeight() { return weight; }
void Animal::setWeight(int weight) { this->weight = weight; }
string Animal::getType() { return type; }
void Animal::setType(string type) { this->type = type; }
void Animal::showAnimal()
{
    cout << "Age = " << age << endl;
    cout << "Weight = " << weight << endl;
    cout << "Type = " << type << endl;
}
class Cat : public Animal
{
private:
    int tail_length;
public:
    Cat();
    Cat(int age, int weight, string type);
    Cat(int age, int weight, string type, int tail_length);
    void Meow();
    int getTailLength();
    void setTailLength(int tail_length);
    void showCat();
};
Cat::Cat()
{
    setAge(0);
    setWeight(0);
    setType(" ");
    tail_length = 0;
}
Cat::Cat(int age, int weight, string type) :Animal(age, weight, type), tail_length(0) { }
Cat::Cat(int age, int weight, string type, int tail_length) : Animal(age, weight, type)
{
    this->tail_length = tail_length;
}
void Cat::Meow()
{
    cout << "애옹" << endl;
}
int Cat::getTailLength()
{
    return tail_length;
}
void Cat::setTailLength(int tail_length)
{
    this->tail_length = tail_length;
}
void Cat::showCat()
{
    if (tail_length == 0)
        showAnimal();
    else
    {
        showAnimal();
        cout << "Tail length = " << tail_length << endl;
    }
}
int main()
{
    Cat frisky(3, 7, "Russian blue");
    frisky.showCat();
    cout << endl;
    Cat oreo(5, 10, "American shortcut", 23);
    oreo.showCat();
    return 0;
}
