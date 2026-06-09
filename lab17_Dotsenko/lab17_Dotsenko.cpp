#include <iostream>
#include <cstring>

using namespace std;

class Wheel {
private:
    double radius;

public:
    Wheel() : radius(0.0) {}
    Wheel(double radius) : radius(radius) {}
    Wheel(const Wheel& other) : radius(other.radius) {}
    Wheel& operator=(const Wheel& other) = default;

    double getRadius() const { return radius; }
    void setRadius(double radius) { this->radius = radius; }
};

class Car {
protected:
    Wheel wheel;
    char* brand;
    double price;

    static char* copyText(const char* text) {
        if (text == nullptr) {
            text = "";
        }
        size_t length = strlen(text);
        char* copy = new char[length + 1];
        for (size_t i = 0; i <= length; ++i) {
            copy[i] = text[i];
        }
        return copy;
    }

public:
    Car() : wheel(), brand(copyText("Unknown")), price(0.0) {}

    Car(double radius, const char* brand, double price)
        : wheel(radius), brand(copyText(brand)), price(price) {
    }

    Car(const Car& other)
        : wheel(other.wheel), brand(copyText(other.brand)), price(other.price) {
    }

    Car& operator=(const Car& other) {
        if (this != &other) {
            char* newBrand = copyText(other.brand);
            delete[] brand;
            brand = newBrand;
            wheel = other.wheel;
            price = other.price;
        }
        return *this;
    }

    void setBrand(const char* newBrand) {
        char* temp = copyText(newBrand);
        delete[] brand;
        brand = temp;
    }

    virtual ~Car() {
        delete[] brand;
    }

    virtual void print() const {
        cout << "Brand: " << brand << '\n';
        cout << "Price: " << price << '\n';
        cout << "Wheel radius: " << wheel.getRadius() << '\n';
    }
};

class Truck : public Car {
private:
    double loadCapacity;

public:
    Truck() : Car(), loadCapacity(0.0) {}

    Truck(const char* brand) : Car(0.0, brand, 0.0), loadCapacity(0.0) {}

    Truck(double radius, const char* brand, double price, double loadCapacity)
        : Car(radius, brand, price), loadCapacity(loadCapacity) {
    }

    Truck(const Truck& other)
        : Car(other), loadCapacity(other.loadCapacity) {
    }

    Truck& operator=(const Truck& other) {
        if (this != &other) {
            Car::operator=(other);
            loadCapacity = other.loadCapacity;
        }
        return *this;
    }

    ~Truck() override = default;

    void setLoadCapacity(double loadCapacity) {
        if (loadCapacity >= 0.0) {
            this->loadCapacity = loadCapacity;
        }
    }

    void print() const override {
        Car::print();
        cout << "Load capacity: " << loadCapacity << " t\n";
    }
};

int main() {
    cout << "--- Testing Wheel Class ---\n";
    Wheel wheel1;
    Wheel wheel2(18.0);

    wheel1.setRadius(16.0);

    cout << "Wheel 1 radius: " << wheel1.getRadius() << '\n';
    cout << "Wheel 2 radius: " << wheel2.getRadius() << "\n\n";

    cout << "--- Testing Car Class ---\n";
    Car car1;
    Car car2(17.0, "Toyota", 25000.0);
    Car car3(car2);

    cout << "Car 1 (Default):\n";
    car1.print();

    cout << "\nCar 2 (Parameters):\n";
    car2.print();

    cout << "\nCar 3 (Copy of Car 2):\n";
    car3.print();

    cout << "\n--- Testing Truck Class ---\n";
    Truck truck1;
    Truck truck2("Volvo");
    Truck truck3(22.5, "MAN", 90000.0, 18.0);

    cout << "Truck 1 (Default):\n";
    truck1.print();

    cout << "\nTruck 2 (Brand only):\n";
    truck2.print();

    cout << "\nTruck 3 (All parameters):\n";
    truck3.print();

    cout << "\nTruck 4 (Copy of Truck 3):\n";
    Truck truck4(truck3);
    truck4.print();

    cout << "\nTruck 4 after modification:\n";
    truck4.setBrand("Scania");
    truck4.setLoadCapacity(24.5);
    truck4.print();

    return 0;
}