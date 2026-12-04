#include <windows.h>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Abstract class.
class Project
{
protected:
    string projectName;

public:
    // Constructor.
    Project(const string &projectName) : projectName(projectName) {}

    // Virtual destructor.
    virtual ~Project() {}

    // Pure virtual functions.
    virtual long long grantMoney() const = 0;
    virtual void print() const = 0;
};

class Idea : public Project
{
private:
    int developingMonth;
    static const long long MONTHLY_GRANDTED_MONEY = 20000000;

public:
    // Constructor.
    Idea(const string &projectName, int developingMonth) : Project(projectName), developingMonth(developingMonth) {}

    // Destructor.
    ~Idea() {}

    // Override pure virtual functions.
    long long grantMoney() const override { return developingMonth * MONTHLY_GRANDTED_MONEY; }

    void print() const override
    {
        cout << "Ý tưởng: " << projectName << ". "
             << "Phát triển: " << developingMonth << " tháng. "
             << "Kinh phí: " << grantMoney();
    }
};

class Mvp : public Project
{
private:
    int runningMonth, marketingMonth;
    static const long long MONTHLY_GRANDTED_MONEY = 15000000;

public:
    // Constructor.
    Mvp(const string &projectName, int runningMonth, int marketingMonth) : Project(projectName), runningMonth(runningMonth), marketingMonth(marketingMonth) {}

    // Destructor.
    ~Mvp() {}

    // Override pure virtual functions.
    long long grantMoney() const override { return (runningMonth + marketingMonth) * MONTHLY_GRANDTED_MONEY; }

    void print() const override
    {
        cout << "Sản phẩm: " << projectName << ". "
             << "Vận hành: " << runningMonth << " tháng. "
             << "Marketing: " << marketingMonth << " tháng. "
             << "Kinh phí: " << grantMoney();
    }
};

int main()
{
    // Thiết lập bảng mã xuất (Output) và nhập (Input) là UTF-8.
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    cout << "Chương trình hỗ trợ Hackathon của AlphaTech tháng 06/2023.\n";
    vector<Project *> projects = {
        new Idea("SuperTech", 6),
        new Mvp("FutureCar", 6, 3),
        new Idea("VirtualHouse", 7),
        new Idea("NightVision", 4),
        new Mvp("SmartKey", 4, 5)};

    cout << "Số dự án: " << projects.size() << ".\n";
    int sum = 0;
    for (int i = 0; i < projects.size(); i++)
    {
        sum += projects[i]->grantMoney();
        cout << i + 1 << ". ";
        projects[i]->print();
        cout << ".\n";
    }

    cout << "Tổng tiền tài trợ: " << sum << ".\n";

    return 0;
}