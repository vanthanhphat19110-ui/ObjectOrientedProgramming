```mermaid
classDiagram
    class Circuit {
        <<abstract>>
        +virtual ~Circuit()
        +virtual double calcResistance() const = 0
    }

    class SingleCircuit {
        -double U
        -double I
        +SingleCircuit(double u, double i)
        +double calcResistance() const override
    }

    class CompositeCircuit {
        <<abstract>>
        #vector~Circuit*~ subCircuits
        +virtual ~CompositeCircuit()
        +void addCircuit(Circuit* c)
    }

    class SeriesCircuit {
        +double calcResistance() const override
    }

    class ParallelCircuit {
        +double calcResistance() const override
    }

    Circuit <|-- SingleCircuit : inherits
    Circuit <|-- CompositeCircuit : inherits
    CompositeCircuit o-- "0..*" Circuit : contains
    CompositeCircuit <|-- SeriesCircuit : inherits
    CompositeCircuit <|-- ParallelCircuit : inherits
```