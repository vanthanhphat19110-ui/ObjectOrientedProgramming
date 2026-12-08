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

public:
    // Constructor.
    Project(const string &projectName) : projectName(projectName) {}

    // Virtual destructor.
    virtual ~Project() {}

    // Getters.
    string getProjectName() const { return projectName; }
    virtual string getProjectType() const = 0;
    virtual string getProjectDetails() const = 0;
    virtual long long grantMoney() const = 0;
};

class Idea : public Project
{
private:
    int developingMonth;
    static const long long MONTHLY_GRANTED_MONEY = 20000000;

public:
    // Constructor.
    Idea(const string &projectName, int developingMonth) : Project(projectName), developingMonth(developingMonth) {}

    // Destructor.
    ~Idea() {}

    // Override pure virtual functions.
    string getProjectType() const override { return "Ý tưởng"; }
    string getProjectDetails() const override { return "Phát triển: " + to_string(developingMonth) + " tháng"; }
    long long grantMoney() const override { return developingMonth * MONTHLY_GRANTED_MONEY; }
};

class Mvp : public Project
{
private:
    int runningMonth, marketingMonth;
    static const long long MONTHLY_GRANTED_MONEY = 15000000;

public:
    // Constructor.
    Mvp(const string &projectName, int runningMonth, int marketingMonth) : Project(projectName), runningMonth(runningMonth), marketingMonth(marketingMonth) {}

    // Destructor.
    ~Mvp() {}

    // Override pure virtual functions.
    string getProjectType() const override { return "Sản phẩm"; }
    string getProjectDetails() const override { return "Vận hành: " + to_string(runningMonth) + " tháng. " + "Marketing: " + to_string(marketingMonth) + " tháng"; }
    long long grantMoney() const override { return (runningMonth + marketingMonth) * MONTHLY_GRANTED_MONEY; }
};

class ProjectDisplayer
{
protected:
    CurrencyFormatter *currencyFormatter;

    static int utf8Length(const string &s)
    {
        int len = 0;
        for (unsigned char c : s)
        {
            if ((c & 0xC0) != 0x80)
                len++;
        }
        return len;
    }

    static string padLeft(const string &s, int width)
    {
        int padding = width - utf8Length(s);
        return (padding > 0 ? string(padding, ' ') : "") + s;
    }

    static string padRight(const string &s, int width)
    {
        int padding = width - utf8Length(s);
        return s + (padding > 0 ? string(padding, ' ') : "");
    }

    string formatMoney(long long money) const
    {
        if (currencyFormatter == nullptr)
            return to_string(money);
        return currencyFormatter->formatCurrency(money);
    }

public:
    // Constructor.
    ProjectDisplayer(CurrencyFormatter *currencyFormatter = nullptr) : currencyFormatter(currencyFormatter) {}

    // Virtual destructor.
    virtual ~ProjectDisplayer() {}

    // Setter.
    void setCurrencyFormatter(CurrencyFormatter *currencyFormatter) { this->currencyFormatter = currencyFormatter; }

    // Pure virtual function.
    virtual void display(const vector<Project *> &projects) const = 0;
};

class LineDisplayer : public ProjectDisplayer
{
public:
    // Constructor.
    LineDisplayer(CurrencyFormatter *currencyFormatter = nullptr) : ProjectDisplayer(currencyFormatter) {}

    // Destructor.
    ~LineDisplayer() {}

    // Override pure virtual function.
    void display(const vector<Project *> &projects) const override
    {
        for (int i = 0; i < projects.size(); i++)
        {
            cout << i + 1 << ". "
                 << projects[i]->getProjectType() << ": "
                 << projects[i]->getProjectName() << ". "
                 << projects[i]->getProjectDetails() << ". "
                 << "Kinh phí: " << formatMoney(projects[i]->grantMoney()) << ".\n";
        }
    }
};

class TableDisplayer : public ProjectDisplayer
{
public:
    // Constructor.
    TableDisplayer(CurrencyFormatter *currencyFormatter = nullptr) : ProjectDisplayer(currencyFormatter) {}

    // Destructor.
    ~TableDisplayer() {}

    // Override pure virtual function.
    void display(const vector<Project *> &projects) const override
    {
        // Điều chỉnh độ rộng từng cột.
        const int WIDTH_TYPE = 12;
        const int WIDTH_NAME = 15;
        const int WIDTH_DETAIL = 38;
        const int WIDTH_MONEY = 16;

        // In tiêu đề bảng.
        cout << padRight("Loại dự án", WIDTH_TYPE) << " | "
             << padRight("Tên dự án", WIDTH_NAME) << " | "
             << padRight("Thông tin", WIDTH_DETAIL) << " | "
             << padLeft("Kinh phí", WIDTH_MONEY) << "\n";

        cout << string(WIDTH_TYPE, '-') << "-+-"
             << string(WIDTH_NAME, '-') << "-+-"
             << string(WIDTH_DETAIL, '-') << "-+-"
             << string(WIDTH_MONEY, '-') << "\n";

        // In từng dòng dữ liệu.
        for (const Project *p : projects)
        {
            cout << padRight(p->getProjectType(), WIDTH_TYPE) << " | "
                 << padRight(p->getProjectName(), WIDTH_NAME) << " | "
                 << padRight(p->getProjectDetails(), WIDTH_DETAIL) << " | "
                 << padLeft(formatMoney(p->grantMoney()), WIDTH_MONEY) << "\n";
        }
    }
};

int main()
{
    // Thiết lập bảng mã xuất (Output) và nhập (Input) là UTF-8.
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    // Create formatters.
    CurrencyFormatter *VietnameseFormatter = new VNDFormatter();
    CurrencyFormatter *USADirectFormatter = new USDFormatter();
    CurrencyFormatter *USAConvertedFormatter = new USDFormatter(25000.0);

    // Create line view modes.
    ProjectDisplayer *DefaultLineView = new LineDisplayer(nullptr);
    ProjectDisplayer *VietnameseLineView = new LineDisplayer(VietnameseFormatter);
    ProjectDisplayer *USADirectLineView = new LineDisplayer(USADirectFormatter);
    ProjectDisplayer *USAConvertedLineView = new LineDisplayer(USAConvertedFormatter);

    // Create table view modes.
    ProjectDisplayer *DefaultTableView = new TableDisplayer(nullptr);
    ProjectDisplayer *VietnameseTableView = new TableDisplayer(VietnameseFormatter);
    ProjectDisplayer *USADirectTableView = new TableDisplayer(USADirectFormatter);
    ProjectDisplayer *USAConvertedTableView = new TableDisplayer(USAConvertedFormatter);

    // Create projects.
    vector<Project *> projects = {
        new Idea("SuperTech", 6),
        new Mvp("FutureCar", 6, 3),
        new Idea("VirtualHouse", 7),
        new Idea("NightVision", 4),
        new Mvp("SmartKey", 4, 5)};

    cout << "=== 01. DEFAULT LINE VIEW ===\n";
    DefaultLineView->display(projects);

    cout << "=== 02. VIETNAMESE LINE VIEW ===\n";
    VietnameseLineView->display(projects);

    cout << "=== 03. USA DIRECT LINE VIEW ===\n";
    USADirectLineView->display(projects);

    cout << "=== 04. USA CONVERTED LINE VIEW ===\n";
    USAConvertedLineView->display(projects);

    cout << "=== 05. DEFAULT TABLE VIEW ===\n";
    DefaultTableView->display(projects);

    cout << "=== 06. VIETNAMESE TABLE VIEW ===\n";
    VietnameseTableView->display(projects);

    cout << "=== 07. USA DIRECT TABLE VIEW ===\n";
    USADirectTableView->display(projects);

    cout << "=== 08. USA CONVERTED TABLE VIEW ===\n";
    USAConvertedTableView->display(projects);

    // Free pointers.
    for (Project *p : projects)
        delete p;
    projects.clear();

    delete DefaultLineView;
    delete VietnameseLineView;
    delete USADirectLineView;
    delete USAConvertedLineView;

    delete DefaultTableView;
    delete VietnameseTableView;
    delete USADirectTableView;
    delete USAConvertedTableView;

    delete VietnameseFormatter;
    delete USADirectFormatter;
    delete USAConvertedFormatter;

    return 0;
}