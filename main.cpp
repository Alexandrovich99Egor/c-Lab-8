#include <iostream>
#include <string>

using namespace std;

// ========== Base class: Car ==========
class Car {
protected:
    string brand;
    int cylinders;
    int power; // horsepower

public:
    // Constructors
    Car(const string& br = "Unknown", int cyl = 0, int pw = 0)
        : brand(br), cylinders(cyl), power(pw) {
    }

    // Virtual destructor for safe polymorphic deletion
    virtual ~Car() = default;

    // Reassign brand (can be overridden)
    virtual void setBrand(const string& br) {
        brand = br;
    }

    // Change power (can be overridden)
    virtual void setPower(int pw) {
        power = pw;
    }

    // Getters
    string getBrand() const { return brand; }
    int getCylinders() const { return cylinders; }
    int getPower() const { return power; }

    // Display info (virtual so derived classes can override)
    virtual void show() const {
        cout << "Car: brand = " << brand
            << ", cylinders = " << cylinders
            << ", power = " << power << " HP"
            << endl;
    }
};

// ========== Derived class: Lorry ==========
class Lorry : public Car {
private:
    int loadCapacity; // in tons (or arbitrary units)

public:
    Lorry(const string& br = "Unknown", int cyl = 0, int pw = 0, int cap = 0)
        : Car(br, cyl, pw), loadCapacity(cap) {
    }

    // Override setBrand to mark it's a lorry (optional behavior)
    void setBrand(const string& br) override {
        // store brand, but also annotate (example)
        brand = br + " (Lorry)";
    }

    // Additional method to change load capacity
    void setCapacity(int cap) {
        loadCapacity = cap;
    }

    int getCapacity() const { return loadCapacity; }

    // show() overridden to include capacity
    void show() const override {
        cout << "Lorry: brand = " << brand
            << ", cylinders = " << cylinders
            << ", power = " << power << " HP"
            << ", capacity = " << loadCapacity << " tons"
            << endl;
    }
};

// ========== Function that receives and returns a Car object ==========
Car processCarByValue(Car obj) {
    // This function demonstrates receiving a Car by value and returning a Car.
    // If a derived object is passed, slicing will occur (only Car part is copied).
    cout << "[processCarByValue] Received object inside function:\n";
    obj.show();

    // Modify the base-part: increase power by 10
    int newPower = obj.getPower() + 10;
    obj.setPower(newPower);

    cout << "[processCarByValue] Modified object inside function:\n";
    obj.show();

    // Return the (possibly modified) Car object by value
    return obj;
}

int main() {
    cout << "=== Creating objects ===\n";

    Car car1("BMW", 6, 250);
    Lorry lorry1("Volvo", 8, 400, 20);

    cout << "\nOriginal objects:\n";
    car1.show();
    lorry1.show();

    cout << "\n=== Demonstrating substitution with pointers/references ===\n";
    Car* p = &car1;
    p->show(); // calls Car::show()

    p = &lorry1; // pointer to base actually points to derived object
    p->show();   // calls Lorry::show() because show() is virtual -> polymorphism

    cout << "\n=== Demonstrating function that receives and returns Car by value ===\n";

    cout << "\nPassing base object to processCarByValue():\n";
    Car resultFromCar = processCarByValue(car1);
    cout << "[main] Returned object:\n";
    resultFromCar.show();

    cout << "\nPassing derived object (Lorry) to processCarByValue():\n";
    Car resultFromLorry = processCarByValue(lorry1); // slicing occurs here
    cout << "[main] Returned object (after slicing):\n";
    resultFromLorry.show();

    cout << "\n=== Notes ===\n";
    cout << "When passing by value, a Lorry is sliced to a Car (derived parts are lost).\n";
    cout << "When using a Car* or Car& to refer to a Lorry, virtual functions preserve polymorphic behavior.\n";

    return 0;
}
