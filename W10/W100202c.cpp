#include <iostream>
#include <cmath>   // for sqrt
#include <iomanip> // for set precision
using namespace std;

class CelestialBody
{
protected:
    string name;

public:
    CelestialBody(string n) : name(n) { cout << "CelestialBody constructor: " << name << endl; }

    virtual void show() const { cout << "Celestial body: " << name << endl; }

    virtual ~CelestialBody() { cout << "CelestialBody destructor: " << name << endl; }
};

class Star : public CelestialBody
{
private:
    double temperature;

public:
    Star(string n, double t) : CelestialBody(n), temperature(t) { cout << "Star constructor: " << name << endl; }

    void show() const override { cout << name << ": star, " << temperature << " K" << endl; }

    ~Star() override { cout << "Star destructor: " << name << endl; }
};

class Planet : public CelestialBody
{
private:
    int moons;
    double distanceAU;

public:
    Planet(string n, int m, double d) : CelestialBody(n), moons(m), distanceAU(d) { cout << "Planet constructor: " << name << endl; }

    void show() const override { cout << name << ": " << moons << " moon(s), " << distanceAU << " AU" << endl; }

    double orbitalPeriod() const { return sqrt(distanceAU * distanceAU * distanceAU); }

    ~Planet() override { cout << "Planet destructor: " << name << endl; }
};

int main()
{
    cout << fixed << setprecision(2);
    Star sun("Sun", 5778);
    Planet mercury("Mercury", 0, 0.39);
    Planet earth("Earth", 1, 1.00);
    Planet mars("Mars", 2, 1.52);
    CelestialBody *bodies[] = {&sun, &mercury, &earth, &mars};
    for (CelestialBody *body : bodies)
    {
        CelestialBody current = *body;
        current.show();
    }
    return 0;
}