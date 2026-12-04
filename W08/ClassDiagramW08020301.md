```mermaid
classDiagram
    class Project {
        <<abstract>>
        #string projectName
        +Project(const string& projectName)
        +virtual ~Project()
        +virtual long long grantMoney()* const
        +virtual void print()* const
    }

    class Idea {
        -int developingMonth
        -static const long long MONTHLY_GRANTED_MONEY = 20000000
        +Idea(const string& projectName, int developingMonth)
        +~Idea()
        +long long grantMoney() const
        +void print() const
    }

    class Mvp {
        -int runningMonth
        -int marketingMonth
        -static const long long MONTHLY_GRANTED_MONEY = 15000000
        +Mvp(const string& projectName, int runningMonth, int marketingMonth)
        +~Mvp()
        +long long grantMoney() const
        +void print() const
    }

    Project <|-- Idea : inheritance
    Project <|-- Mvp : inheritance
```