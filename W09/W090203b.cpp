#include <iostream>
#include <vector>
#include <stdexcept>
using namespace std;

class Circuit
{
public:
    // Virtual destructor.
    virtual ~Circuit() {}

    // Pure virtual function.
    virtual double calcResistance() const = 0;
};

class SingleCircuit : public Circuit
{
private:
    double U, I;

public:
    // Constructor.
    SingleCircuit(double u, double i) : U(u), I(i)
    {
        if (I == 0)
            throw invalid_argument("Cuong do dong dien phai khac 0");
    }

    // Override pure virtual function.
    double calcResistance() const override { return U / I; }
};

class CompositeCircuit : public Circuit
{
protected:
    vector<Circuit *> subCircuits;

public:
    // Virtual destructor.
    virtual ~CompositeCircuit()
    {
        for (Circuit *c : subCircuits)
            delete c;
        subCircuits.clear();
    }

    // Method.
    void addCircuit(Circuit *c)
    {
        if (c != nullptr)
            subCircuits.push_back(c);
    }
};

class SeriesCircuit : public CompositeCircuit
{
public:
    // Override pure virtual function.
    double calcResistance() const override
    {
        double totalR = 0.0;
        for (const Circuit *c : subCircuits)
            totalR += c->calcResistance();
        return totalR;
    }
};

class ParallelCircuit : public CompositeCircuit
{
public:
    // Override pure virtual function.
    double calcResistance() const override
    {
        if (subCircuits.empty())
            return 0.0;

        double totalInversedR = 0.0;
        for (const Circuit *c : subCircuits)
        {
            double r = c->calcResistance();
            if (r == 0)
                return 0.0;
            totalInversedR += 1.0 / r;
        }
        return 1.0 / totalInversedR;
    }
};

int main()
{
    SeriesCircuit *mainCircuit = new SeriesCircuit();
    mainCircuit->addCircuit(new SingleCircuit(10.0, 2.0));

    ParallelCircuit *parallelSubCircuit = new ParallelCircuit();
    parallelSubCircuit->addCircuit(new SingleCircuit(24.0, 2.0));
    parallelSubCircuit->addCircuit(new SingleCircuit(12.0, 3.0));

    mainCircuit->addCircuit(parallelSubCircuit);

    cout << "Dien tro tuong duong toan mach la: " << mainCircuit->calcResistance() << " Ohm.\n";

    delete mainCircuit;

    return 0;
}