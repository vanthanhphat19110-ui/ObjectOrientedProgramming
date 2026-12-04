#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

/* AI declaration: Sinh viên không sử dụng AI trong quá trình làm bài tập này. */

class Date
{
private:
    int day, month, year;

public:
    // Constructors.
    Date(int day = 1, int month = 1, int year = 1) : day(day), month(month), year(year) {}
    Date(const Date &other)
    {
        day = other.day;
        month = other.month;
        year = other.year;
    }

    // IO operators.
    friend istream &operator>>(istream &in, Date &date)
    {
        char slash;
        in >> date.day >> slash >> date.month >> slash >> date.year;
        return in;
    }

    friend ostream &operator<<(ostream &out, const Date &date)
    {
        out << setfill('0')
            << setw(2) << date.day << "/"
            << setw(2) << date.month << "/"
            << setw(4) << date.year;
        return out;
    }

    // Comparison operators.
    bool operator<(const Date &other)
    {
        if (year != other.year)
            return year < other.year;
        if (month != other.month)
            return month < other.month;
        return day < other.day;
    }

    bool operator>(const Date &other)
    {
        if (year != other.year)
            return year > other.year;
        if (month != other.month)
            return month > other.month;
        return day > other.day;
    }

    bool operator==(const Date &other)
    {
        return (day == other.day && month == other.month && year == other.year);
    }

    bool operator<=(const Date &other)
    {
        return (*this < other || *this == other);
    }

    bool operator>=(const Date &other)
    {
        return (*this > other || *this == other);
    }
};

class Mobile
{
private:
    string code, name, brand;
    Date manufacturingDate;

public:
    // Constructor.
    Mobile() : code(""), name(""), brand(""), manufacturingDate() {}
    Mobile(const string &code, const string &name, const string &brand, const Date &manufacturingDate) : code(code), name(name), brand(brand), manufacturingDate(manufacturingDate) {}

    // IO operators.
    friend istream &operator>>(istream &in, Mobile &mobile)
    {
        getline(in, mobile.code, ',');
        getline(in, mobile.name, ',');
        getline(in, mobile.brand, ',');
        in >> mobile.manufacturingDate;
        return in;
    }

    friend ostream &operator<<(ostream &out, const Mobile &mobile)
    {
        out << mobile.code << ", " << mobile.name << ", " << mobile.brand << ", " << mobile.manufacturingDate;
        return out;
    }

    // Comparison operators.
    bool operator<(const Mobile &other)
    {
        return this->manufacturingDate < other.manufacturingDate;
    }

    bool operator>(const Mobile &other)
    {
        return this->manufacturingDate > other.manufacturingDate;
    }

    bool operator==(const Mobile &other)
    {
        return this->manufacturingDate == other.manufacturingDate;
    }

    bool operator<=(const Mobile &other)
    {
        return this->manufacturingDate <= other.manufacturingDate;
    }

    bool operator>=(const Mobile &other)
    {
        return this->manufacturingDate >= other.manufacturingDate;
    }
};