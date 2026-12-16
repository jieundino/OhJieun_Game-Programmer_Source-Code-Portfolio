// 2026-12-16: AI-assisted revision of the 2021 coursework.
#include <array>
#include <cassert>
#include <iostream>
#include <memory>
#include <type_traits>

std::array<int, 3> draws{}, destroyed{};
int baseDestroyed = 0;

class GameCharacter
{
public:
    virtual ~GameCharacter() { ++baseDestroyed; }
    virtual void draw() = 0;
    virtual void attack() = 0;
    virtual void move() = 0;
    virtual void gohome() = 0;
    virtual void die() = 0;
};
class Hobbit : public GameCharacter
{
public:
    ~Hobbit() override { ++destroyed[0]; }
    void draw() override { ++draws[0]; std::cout << "Hobbit\n"; }
    void attack() override { std::cout << "Hobbit attacks\n"; }
    void move() override { std::cout << "Hobbit moves\n"; }
    void gohome() override { std::cout << "Hobbit goes home\n"; }
    void die() override { std::cout << "Hobbit dies\n"; }
};
class Titan : public GameCharacter
{
public:
    ~Titan() override { ++destroyed[1]; }
    void draw() override { ++draws[1]; std::cout << "Titan\n"; }
    void attack() override { std::cout << "Titan attacks\n"; }
    void move() override { std::cout << "Titan moves\n"; }
    void gohome() override { std::cout << "Titan goes home\n"; }
    void die() override { std::cout << "Titan dies\n"; }
};
class Magician : public GameCharacter
{
public:
    ~Magician() override { ++destroyed[2]; }
    void draw() override { ++draws[2]; std::cout << "Magician\n"; }
    void attack() override { std::cout << "Magician attacks\n"; }
    void move() override { std::cout << "Magician moves\n"; }
    void gohome() override { std::cout << "Magician goes home\n"; }
    void die() override { std::cout << "Magician dies\n"; }
};

int main()
{
    static_assert(std::has_virtual_destructor_v<GameCharacter>);
    std::array<std::unique_ptr<GameCharacter>, 3> arrayOfGames{
        std::make_unique<Hobbit>(),
        std::make_unique<Titan>(),
        std::make_unique<Magician>()
    };
    for (auto& game : arrayOfGames)
        game->draw();
    assert((draws == std::array<int, 3>{1, 1, 1}));
    std::cout << "PASS: virtual dispatch (3 derived classes)\n";
    for (auto& game : arrayOfGames)
        game.reset();
    assert((destroyed == std::array<int, 3>{1, 1, 1}));
    assert(baseDestroyed == 3);
    for (const auto& game : arrayOfGames)
        assert(!game);
    std::cout << "PASS: derived and base destruction (3 each)\n";
}
