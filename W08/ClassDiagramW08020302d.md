```mermaid
classDiagram
    direction TB

    class NumberFormatter {
        <<abstract>>
        +~NumberFormatter()*
        +formatNumber(long long number)* string
    }

    class ThousandSeparatorFormatter {
        -char separator
        +ThousandSeparatorFormatter(char separator)
        +formatNumber(long long number) string
    }

    class DotFormatter {
        +DotFormatter()
    }

    class CommaFormatter {
        +CommaFormatter()
    }

    class CurrencyFormatter {
        <<abstract>>
        +~CurrencyFormatter()*
        +formatCurrency(long long money)* string
    }

    class VNDFormatter {
        -DotFormatter dotFormatter
        +VNDFormatter()
        +formatCurrency(long long money) string
    }

    class USDFormatter {
        -CommaFormatter commaFormatter
        -double exchangeRate
        +USDFormatter(double exchangeRate)
        +formatCurrency(long long money) string
    }

    NumberFormatter <|-- ThousandSeparatorFormatter
    ThousandSeparatorFormatter <|-- DotFormatter
    ThousandSeparatorFormatter <|-- CommaFormatter
    CurrencyFormatter <|-- VNDFormatter
    CurrencyFormatter <|-- USDFormatter
    VNDFormatter *-- DotFormatter
    USDFormatter *-- CommaFormatter

    class OfficeGrant {
        -string address
        -string roomName
        +OfficeGrant(string address, string roomName)
        +getFullLocation() string
    }

    class GrantPackage {
        -long long fiatMoneyVND
        -double cryptoAmount
        -string cryptoUnit
        -OfficeGrant* office
        +GrantPackage(long long fiat, double crypto, string unit, OfficeGrant* office)
        +getFiatMoneyVND() long long
        +getCryptoAmount() double
        +getCryptoUnit() string
        +getOffice() OfficeGrant*
        +getSummary(CurrencyFormatter* fmt) string
    }

    GrantPackage o-- OfficeGrant : includes

    class GrantPolicy {
        <<abstract>>
        +~GrantPolicy()*
        +calculateGrant(const Project* project)* GrantPackage
    }

    class StandardGrantPolicy {
        +calculateGrant(const Project* project) GrantPackage
    }

    class ExtendedBonusGrantPolicy {
        -int bonusThresholdMonths
        -double bonusRate
        -double defaultCrypto
        -string defaultAddress
        +ExtendedBonusGrantPolicy(int threshold, double rate, double crypto, string address)
        +calculateGrant(const Project* project) GrantPackage
    }

    GrantPolicy <|-- StandardGrantPolicy
    GrantPolicy <|-- ExtendedBonusGrantPolicy
    GrantPolicy ..> GrantPackage : creates
    GrantPolicy ..> Project : reads

    class Project {
        <<abstract>>
        #string projectName
        #GrantPolicy* grantPolicy
        +Project(string projectName, GrantPolicy* policy)
        +~Project()*
        +setGrantPolicy(GrantPolicy* policy) void
        +getProjectName() string
        +getProjectType()* string
        +getProjectDetails()* string
        +getTotalMonths()* int
        +getMonthlyRate()* long long
        +calculateBaseMoney()* long long
        +getGrantPackage() GrantPackage
    }

    class Idea {
        -int developingMonth
        -long long MONTHLY_GRANTED_MONEY$
        +Idea(string projectName, int developingMonth, GrantPolicy* policy)
        +getProjectType() string
        +getProjectDetails() string
        +getTotalMonths() int
        +getMonthlyRate() long long
        +calculateBaseMoney() long long
    }

    class Mvp {
        -int runningMonth
        -int marketingMonth
        -long long MONTHLY_GRANTED_MONEY$
        +Mvp(string projectName, int runningMonth, int marketingMonth, GrantPolicy* policy)
        +getProjectType() string
        +getProjectDetails() string
        +getTotalMonths() int
        +getMonthlyRate() long long
        +calculateBaseMoney() long long
    }

    Project <|-- Idea
    Project <|-- Mvp
    Project o-- GrantPolicy : uses

    class ProjectDisplayer {
        <<abstract>>
        #CurrencyFormatter* currencyFormatter
        +ProjectDisplayer(CurrencyFormatter* formatter)
        +~ProjectDisplayer()*
        +setCurrencyFormatter(CurrencyFormatter* formatter) void
        +display(vector~Project*~ projects)* void
    }

    class LineDisplayer {
        +LineDisplayer(CurrencyFormatter* formatter)
        +display(vector~Project*~ projects) void
    }

    class TableDisplayer {
        +TableDisplayer(CurrencyFormatter* formatter)
        +display(vector~Project*~ projects) void
    }

    ProjectDisplayer <|-- LineDisplayer
    ProjectDisplayer <|-- TableDisplayer
    ProjectDisplayer o-- CurrencyFormatter : uses
    ProjectDisplayer ..> Project : displays
```