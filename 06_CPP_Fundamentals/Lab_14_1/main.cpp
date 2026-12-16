#include <iostream>
#include <string>
using namespace std;
class GameCharacter
{
public:
    virtual void draw() = 0;
    virtual void attack() = 0;
    virtual void move() = 0;
    virtual void gohome() = 0;
    virtual void die() = 0;
};
class Hobbit : public GameCharacter
{
public:
    Hobbit() {}
    void draw() { cout << "호빗을 그립니다." << endl; }
    void attack() { cout << "호빗이 공격합니다." << endl; }
    void move() { cout << "호빗이 이동합니다." << endl; }
    void gohome() { cout << "호빗이 자신의 진영으로 이동합니다." << endl; }
    void die() { cout << "호빗이 사망했습니다." << endl; }
};
class Titan : public GameCharacter
{
public:
    Titan() {}
    void draw() { cout << "타이탄을 그립니다." << endl; }
    void attack() { cout << "타이탄이 공격합니다." << endl; }
    void move() { cout << "타이탄이 이동합니다." << endl; }
    void gohome() { cout << "타이탄이 자신의 진영으로 이동합니다." << endl; }
    void die() { cout << "타이탄이 사망했습니다." << endl; }
};
class Magician : public GameCharacter
{
public:
    Magician() {}
    void draw() { cout << "주술사를 그립니다." << endl; }
    void attack() { cout << "주술사가 공격합니다." << endl; }
    void move() { cout << "주술사가 이동합니다." << endl; }
    void gohome() { cout << "주술사가 자신의 진영으로 이동합니다." << endl; }
    void die() { cout << "주술사가 사망했습니다." << endl; }
};
int main(void)
{
    GameCharacter* arrayOfGames[3];
    arrayOfGames[0] = new Hobbit();
    arrayOfGames[1] = new Titan();
    arrayOfGames[2] = new Magician();
    for (int i = 0; i < 3; i++) {
        cout << "======================" << endl;
        arrayOfGames[i]->draw();
        cout << "======================" << endl;
    }
    return 0;
}
