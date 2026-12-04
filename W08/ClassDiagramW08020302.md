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

    class Project {
        <<abstract>>
        #string projectName
        #NumberFormatter* formatter
        +Project(const string& projectName, NumberFormatter* formatter = nullptr)
        +virtual ~Project()
        +void setFormatter(NumberFormatter* formatter)
        +virtual long long grantMoney()* const
        +virtual void print()* const
        +string formatMoney(long long money) const
    }

    class Idea {
        -int developingMonth
        -static const long long MONTHLY_GRANTED_MONEY = 20000000
        +Idea(const string& projectName, int developingMonth, NumberFormatter* formatter = nullptr)
        +~Idea()
        +long long grantMoney() const
        +void print() const
    }

    class Mvp {
        -int runningMonth
        -int marketingMonth
        -static const long long MONTHLY_GRANTED_MONEY = 15000000
        +Mvp(const string& projectName, int runningMonth, int marketingMonth, NumberFormatter* formatter = nullptr)
        +~Mvp()
        +long long grantMoney() const
        +void print() const
    }

    NumberFormatter <|-- ThousandSeparatorFormatter : inherits
    ThousandSeparatorFormatter <|-- DotFormatter : inherits
    ThousandSeparatorFormatter <|-- CommaFormatter : inherits
    Project <|-- Idea : inherits
    Project <|-- Mvp : inherits
    Project o--> NumberFormatter : uses
```