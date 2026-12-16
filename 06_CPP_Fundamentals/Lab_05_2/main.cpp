#include <iostream>
#include <cstring>
using namespace std;

class Book {
    char* title; // 책 제목
    int price; // 책 가격
public:
    Book(const char* title, int price);
    Book(const Book& book);
    ~Book();
    void set(const char* title, int price);
    void show()
    { cout << title << ' ' << price << "원" << endl; }
};
Book::Book(const char* title, int price)
{
    Book::title = new char[strlen(title) + 1];
    strcpy(Book::title, title);
    Book::price = price;
}
Book::Book(const Book& book)
{
    title = new char[strlen(book.title) + 1];
    strcpy(title, book.title);
    price = book.price;
}
Book::~Book()
{
    delete[] title;
}
void Book::set(const char* title, int price)
{
    delete[] Book::title;
    Book::title = new char[strlen(title) + 1];
    strcpy(Book::title, title);
    Book::price = price;
}

int main() {
    Book cpp("명품C++", 10000);
    Book java(cpp);
    java.set("명품자바", 12000);
    cpp.show();
    java.show();
}
