#include <iostream>
#include <string>
#include <iomanip>
using namespace std;
const double EPS = 1e-6;

class SmartBattery
{
private:
    string brand;
    double capacity;     // capacity >= 0
    double currentLevel; // 0 <= currentLevel <= capacity

public:
    // Constructors.
    SmartBattery() : brand("Generic"), capacity(1000.0), currentLevel(1000.0) {}

    SmartBattery(string brand, double capacity, double currentLevel)
        : brand(brand), capacity(capacity), currentLevel(currentLevel)
    {
        if (this->capacity < 0)
            this->capacity = 0.0;

        if (this->currentLevel < 0)
            this->currentLevel = 0.0;
        else if (this->currentLevel > this->capacity)
            this->currentLevel = this->capacity;
    }

    // Methods.
    double getHealthPercentage() const { return (currentLevel / capacity) * 100.0; }

    void charge(double amount)
    {
        if (amount < 0)
            return;

        currentLevel += amount;
        if (currentLevel > capacity)
            currentLevel = capacity;
    }

    SmartBattery operator+(const SmartBattery &other) const
    {
        string newBrand = "Pack(" + this->brand + "+" + other.brand + ")";
        double newCapacity = this->capacity + other.capacity;
        double newCurrentLevel = this->currentLevel + other.currentLevel;
        return SmartBattery(newBrand, newCapacity, newCurrentLevel);
    }

    // Comparison operators.
    bool operator==(const SmartBattery &other) const { return abs(this->getHealthPercentage() - other.getHealthPercentage()) < EPS; }

    bool operator!=(const SmartBattery &other) const { return !(*this == other); }

    bool operator<(const SmartBattery &other) const { return this->getHealthPercentage() < other.getHealthPercentage(); }

    bool operator>(const SmartBattery &other) const { return this->getHealthPercentage() > other.getHealthPercentage(); }

    bool operator<=(const SmartBattery &other) const { return (*this < other) || (*this == other); }

    bool operator>=(const SmartBattery &other) const { return (*this > other) || (*this == other); }

    // IO operators.
    friend istream &operator>>(istream &in, SmartBattery &battery)
    {
        in >> battery.brand >> battery.capacity >> battery.currentLevel;

        if (battery.capacity < 0)
            battery.capacity = 0.0;

        if (battery.currentLevel < 0)
            battery.currentLevel = 0.0;
        else if (battery.currentLevel > battery.capacity)
            battery.currentLevel = battery.capacity;

        return in;
    }

    friend ostream &operator<<(ostream &out, const SmartBattery &battery)
    {
        out << "Brand: " << battery.brand
            << ", Health: " << fixed << setprecision(1) << battery.getHealthPercentage()
            << "%, Level: " << battery.currentLevel << "/" << battery.capacity << " mAh";
        return out;
    }
};