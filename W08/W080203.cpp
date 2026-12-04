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
class CurrencyFormatter
{
public:
    // Virtual destructor.
    virtual ~CurrencyFormatter() {}

    // Pure virtual function.
    virtual string formatCurrency(long long money) const = 0;
};

class VNDFormatter : public CurrencyFormatter
{
private:
    DotFormatter dotFormatter;

public:
    // Constructor.
    VNDFormatter() : dotFormatter() {}

    // Destructor.
    ~VNDFormatter() {}

    // Override pure virtual function.
    string formatCurrency(long long money) const override { return dotFormatter.formatNumber(money) + " VND"; }
};

class USDFormatter : public CurrencyFormatter
{
private:
    CommaFormatter commaFormatter;
    double exchangeRate;

public:
    // Constructor.
    USDFormatter(double exchangeRate = 1.0) : commaFormatter(), exchangeRate(exchangeRate) {}

    // Destructor.
    ~USDFormatter() {}

    // Override pure virtual function.
    string formatCurrency(long long money) const override
    {
        long long convertedMoney = static_cast<long long>(money / exchangeRate);
        return "$ " + commaFormatter.formatNumber(convertedMoney);
    }
};

// Abstract class.
class Project
{
protected:
    string projectName;
    CurrencyFormatter *currencyFormatter;

public:
    // Constructor.
    Project(const string &projectName, CurrencyFormatter *currencyFormatter = nullptr) : projectName(projectName), currencyFormatter(currencyFormatter) {}

    // Virtual destructor.
    virtual ~Project() {}

    // Setter.
    void setCurrencyFormatter(CurrencyFormatter *currencyFormatter) { this->currencyFormatter = currencyFormatter; }

    // Pure virtual functions.
    virtual long long grantMoney() const = 0;
    virtual void print() const = 0;

    // Method.
    string formatMoney(long long money) const
    {
        if (currencyFormatter == nullptr)
            return to_string(money);
        return currencyFormatter->formatCurrency(money);
    }
};

class Idea : public Project
{
private:
    int developingMonth;
    static const long long MONTHLY_GRANTED_MONEY = 20000000;

public:
    // Constructor.
    Idea(const string &projectName, int developingMonth, CurrencyFormatter *currencyFormatter = nullptr) : Project(projectName, currencyFormatter), developingMonth(developingMonth) {}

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
    Mvp(const string &projectName, int runningMonth, int marketingMonth, CurrencyFormatter *currencyFormatter = nullptr) : Project(projectName, currencyFormatter), runningMonth(runningMonth), marketingMonth(marketingMonth) {}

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

    // Khởi tạo các bộ định dạng tiền tệ.
    CurrencyFormatter *VietnameseFormatter = new VNDFormatter();
    CurrencyFormatter *USADirectFormatter = new USDFormatter();
    CurrencyFormatter *USAConvertedFormatter = new USDFormatter(25000);

    vector<Project *> projects = {
        new Idea("SuperTech", 6, VietnameseFormatter),
        new Mvp("FutureCar", 6, 3, VietnameseFormatter),
        new Idea("VirtualHouse", 7, VietnameseFormatter),
        new Idea("NightVision", 4, VietnameseFormatter),
        new Mvp("SmartKey", 4, 5, VietnameseFormatter)};

    long long sum = 0;
    for (Project *p : projects)
        sum += p->grantMoney();

    // 01. Hiển thị tiền tệ Việt Nam (VND).
    cout << "=== 01. TIỀN TỆ VIỆT NAM (VND) ===\n";
    for (int i = 0; i < projects.size(); i++)
    {
        cout << i + 1 << ". ";
        projects[i]->print();
        cout << ".\n";
    }
    cout << "Tổng tiền tài trợ: " << VietnameseFormatter->formatCurrency(sum) << ".\n\n";

    // 02. Hiển thị tiền tệ Mỹ (USD - không quy đổi tỷ giá).
    cout << "=== 02. TIỀN TỆ MỸ (USD - KHÔNG QUY ĐỔI TỶ GIÁ) ===\n";
    for (int i = 0; i < projects.size(); i++)
    {
        projects[i]->setCurrencyFormatter(USADirectFormatter);
        cout << i + 1 << ". ";
        projects[i]->print();
        cout << ".\n";
    }
    cout << "Tổng tiền tài trợ: " << USADirectFormatter->formatCurrency(sum) << ".\n\n";

    // 03. Hiển thị tiền tệ Mỹ (USD - có quy đổi tỷ giá: 01 USD = 25,000 VND).
    cout << "=== 03. TIỀN TỆ MỸ (USD - CÓ QUY ĐỔI TỶ GIÁ: 01 USD = 25,000 VND) ===\n";
    for (int i = 0; i < projects.size(); i++)
    {
        projects[i]->setCurrencyFormatter(USAConvertedFormatter);
        cout << i + 1 << ". ";
        projects[i]->print();
        cout << ".\n";
    }
    cout << "Tổng tiền tài trợ: " << USAConvertedFormatter->formatCurrency(sum) << ".\n";

    // Giải phóng bộ nhớ.
    for (Project *p : projects)
        delete p;
    projects.clear();
    delete VietnameseFormatter;
    delete USADirectFormatter;
    delete USAConvertedFormatter;

    return 0;
}