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
        #CurrencyFormatter* currencyFormatter
        +Project(const string& projectName, CurrencyFormatter* currencyFormatter = nullptr)
        +virtual ~Project()
        +void setCurrencyFormatter(CurrencyFormatter* currencyFormatter)
        +virtual long long grantMoney()* const
        +virtual void print()* const
        +string formatMoney(long long money) const
    }

    class Idea {
        -int developingMonth
        -static const long long MONTHLY_GRANTED_MONEY = 20000000
        +Idea(const string& projectName, int developingMonth, CurrencyFormatter* currencyFormatter = nullptr)
        +~Idea()
        +long long grantMoney() const
        +void print() const
    }

    class Mvp {
        -int runningMonth
        -int marketingMonth
        -static const long long MONTHLY_GRANTED_MONEY = 15000000
        +Mvp(const string& projectName, int runningMonth, int marketingMonth, CurrencyFormatter* currencyFormatter = nullptr)
        +~Mvp()
        +long long grantMoney() const
        +void print() const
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
    Project o--> CurrencyFormatter : uses
```