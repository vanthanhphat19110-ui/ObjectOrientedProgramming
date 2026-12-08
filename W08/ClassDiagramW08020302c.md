```mermaid
classDiagram
    class NumberFormatter {
        <<abstract>>
        +virtual ~NumberFormatter()
        +virtual string formatNumber(long long number)* const
    }

    class ThousandSeparatorFormatter {
        -char separator
        +ThousandSeparatorFormatter(char separator)
        +virtual ~ThousandSeparatorFormatter()
        +string formatNumber(long long number) const
    }

    class DotFormatter {
        +DotFormatter()
        +~DotFormatter()
    }

    class CommaFormatter {
        +CommaFormatter()
        +~CommaFormatter()
    }

    class CurrencyFormatter {
        <<abstract>>
        +virtual ~CurrencyFormatter()
        +virtual string formatCurrency(long long money)* const
    }

    class VNDFormatter {
        -DotFormatter dotFormatter
        +VNDFormatter()
        +~VNDFormatter()
        +string formatCurrency(long long money) const
    }

    class USDFormatter {
        -CommaFormatter commaFormatter
        -double exchangeRate
        +USDFormatter(double exchangeRate = 1.0)
        +~USDFormatter()
        +string formatCurrency(long long money) const
    }

    class Project {
        <<abstract>>
        #string projectName
        +Project(const string& projectName)
        +virtual ~Project()
        +string getProjectName() const
        +virtual string getProjectType()* const
        +virtual string getProjectDetails()* const
        +virtual long long grantMoney()* const
    }

    class Idea {
        -int developingMonth
        -static const long long MONTHLY_GRANTED_MONEY = 20000000
        +Idea(const string& projectName, int developingMonth)
        +~Idea()
        +string getProjectType() const
        +string getProjectDetails() const
        +long long grantMoney() const
    }

    class Mvp {
        -int runningMonth
        -int marketingMonth
        -static const long long MONTHLY_GRANTED_MONEY = 15000000
        +Mvp(const string& projectName, int runningMonth, int marketingMonth)
        +~Mvp()
        +string getProjectType() const
        +string getProjectDetails() const
        +long long grantMoney() const
    }

    class ProjectDisplayer {
        <<abstract>>
        #CurrencyFormatter* currencyFormatter
        #static int utf8Length(const string& s)
        #static string padLeft(const string& s, int width)
        #static string padRight(const string& s, int width)
        #string formatMoney(long long money) const
        +ProjectDisplayer(CurrencyFormatter* currencyFormatter = nullptr)
        +virtual ~ProjectDisplayer()
        +void setCurrencyFormatter(CurrencyFormatter* currencyFormatter)
        +virtual void display(const vector~Project*~& projects)* const
    }

    class LineDisplayer {
        +LineDisplayer(CurrencyFormatter* currencyFormatter = nullptr)
        +~LineDisplayer()
        +void display(const vector~Project*~& projects) const
    }

    class TableDisplayer {
        +TableDisplayer(CurrencyFormatter* currencyFormatter = nullptr)
        +~TableDisplayer()
        +void display(const vector~Project*~& projects) const
    }

    NumberFormatter <|-- ThousandSeparatorFormatter : inherits
    ThousandSeparatorFormatter <|-- DotFormatter : inherits
    ThousandSeparatorFormatter <|-- CommaFormatter : inherits

    CurrencyFormatter <|-- VNDFormatter : inherits
    CurrencyFormatter <|-- USDFormatter : inherits

    VNDFormatter *-- DotFormatter : has
    USDFormatter *-- CommaFormatter : has

    Project <|-- Idea : inherits
    Project <|-- Mvp : inherits

    ProjectDisplayer <|-- LineDisplayer : inherits
    ProjectDisplayer <|-- TableDisplayer : inherits
    ProjectDisplayer o--> CurrencyFormatter : uses
    ProjectDisplayer ..> Project : displays
```