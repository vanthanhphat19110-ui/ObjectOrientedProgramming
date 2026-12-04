#include <windows.h>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Abstract class.
class NumberFormatter
{
public:
    // Virtual destructor.
    virtual ~NumberFormatter() {}

    // Pure virtual function.
    virtual string formatNumber(long long number) const = 0;
};

class ThousandSeparatorFormatter : public NumberFormatter
{
private:
    char separator;

public:
    // Constructor.
    ThousandSeparatorFormatter(char separator) : separator(separator) {}

    // Virtual destructor.
    virtual ~ThousandSeparatorFormatter() {}

    // Override pure virtual function.
    string formatNumber(long long number) const override
    {
        if (number == 0)
            return "0";

        bool isNegative = false;
        if (number < 0)
        {
            number = -number;
            isNegative = true;
        }

        string inputNumber = to_string(number);
        string outputNumber = "";
        int countDigits = 0;

        for (int i = inputNumber.size() - 1; i >= 0; i--)
        {
            outputNumber = inputNumber[i] + outputNumber;
            countDigits++;
            if (countDigits == 3 && i != 0)
            {
                outputNumber = separator + outputNumber;
                countDigits = 0;
            }
        }

        if (isNegative)
            outputNumber = "-" + outputNumber;

        return outputNumber;
    }
};

class DotFormatter : public ThousandSeparatorFormatter
{
public:
    // Constructor.
    DotFormatter() : ThousandSeparatorFormatter('.') {};

    // Destructor.
    ~DotFormatter() {}
};

class CommaFormatter : public ThousandSeparatorFormatter
{
public:
    // Constructor.
    CommaFormatter() : ThousandSeparatorFormatter(',') {}

    // Destructor.
    ~CommaFormatter() {}
};

// Abstract class.
class Project
{
protected:
    string projectName;
    NumberFormatter *formatter;

public:
    // Constructor.
    Project(const string &projectName, NumberFormatter *formatter = nullptr) : projectName(projectName), formatter(formatter) {}

    // Virtual destructor.
    virtual ~Project() {}

    // Setter.
    void setFormatter(NumberFormatter *formatter) { this->formatter = formatter; }

    // Pure virtual functions.
    virtual long long grantMoney() const = 0;
    virtual void print() const = 0;

    // Method.
    string formatMoney(long long money) const
    {
        if (formatter == nullptr)
            return to_string(money);
        return formatter->formatNumber(money);
    }
};

class Idea : public Project
{
private:
    int developingMonth;
    static const long long MONTHLY_GRANTED_MONEY = 20000000;

public:
    // Constructor.
    Idea(const string &projectName, int developingMonth, NumberFormatter *formatter = nullptr) : Project(projectName, formatter), developingMonth(developingMonth) {}

    // Destructor.
    ~Idea() {}

    // Override pure virtual functions.
    long long grantMoney() const override { return developingMonth * MONTHLY_GRANTED_MONEY; }

    void print() const override
    {
        cout << "Ý tưởng: " << projectName << ". "
             << "Phát triển: " << developingMonth << " tháng. "
             << "Kinh phí: " << formatMoney(grantMoney());
    }
};

class Mvp : public Project
{
private:
    int runningMonth, marketingMonth;
    static const long long MONTHLY_GRANTED_MONEY = 15000000;

public:
    // Constructor.
    Mvp(const string &projectName, int runningMonth, int marketingMonth, NumberFormatter *formatter = nullptr) : Project(projectName, formatter), runningMonth(runningMonth), marketingMonth(marketingMonth) {}

    // Destructor.
    ~Mvp() {}

    // Override pure virtual functions.
    long long grantMoney() const override { return (runningMonth + marketingMonth) * MONTHLY_GRANTED_MONEY; }

    void print() const override
    {
        cout << "Sản phẩm: " << projectName << ". "
             << "Vận hành: " << runningMonth << " tháng. "
             << "Marketing: " << marketingMonth << " tháng. "
             << "Kinh phí: " << formatMoney(grantMoney());
    }
};

int main()
{
    // Thiết lập bảng mã xuất (Output) và nhập (Input) là UTF-8.
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    // Khởi tạo hai bộ định dạng số.
    NumberFormatter *dotFormatter = new DotFormatter();
    NumberFormatter *commaFormatter = new CommaFormatter();

    cout << "Chương trình hỗ trợ Hackathon của AlphaTech tháng 06/2023.\n";
    vector<Project *> projects = {
        new Idea("SuperTech", 6, dotFormatter),
        new Mvp("FutureCar", 6, 3, dotFormatter),
        new Idea("VirtualHouse", 7, dotFormatter),
        new Idea("NightVision", 4, dotFormatter),
        new Mvp("SmartKey", 4, 5, dotFormatter)};

    cout << "Số dự án: " << projects.size() << ".\n";
    int sum = 0;
    for (int i = 0; i < projects.size(); i++)
    {
        sum += projects[i]->grantMoney();
        cout << i + 1 << ". ";
        projects[i]->print();
        cout << ".\n";
    }

    cout << "Tổng tiền tài trợ: " << dotFormatter->formatNumber(sum) << ".\n";

    // Dọn dẹp bộ nhớ.
    for (Project *p : projects)
        delete p;
    projects.clear();
    delete dotFormatter;
    delete commaFormatter;

    return 0;
}