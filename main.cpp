#include <iostream>
#include <cmath>

class Equation {
public:
    virtual ~Equation() {
        std::cout << "[Деструктор Equation]" << std::endl;
    }

    virtual void findRoots() const = 0; 
};

class LinearEquation : public Equation {
private:
    double a;
    double b;

public:
    LinearEquation(double a_val, double b_val) : a(a_val), b(b_val) {}

    ~LinearEquation() override {
        std::cout << "[Деструктор LinearEquation]" << std::endl;
    }

    void findRoots() const override {
        std::cout << "--- Лінійне рівняння " << a << "x + " << b << " = 0 ---" << std::endl;
        
        if (a == 0) {
            if (b == 0) {
                std::cout << "Результат: Рівняння має безліч коренів." << std::endl;
            } else {
                std::cout << "Результат: Рівняння не має коренів." << std::endl;
            }
        } else {
            double root = -b / a;
            std::cout << "Результат: Корінь рівняння x = " << root << std::endl;
        }
        std::cout << std::endl;
    }
};

class QuadraticEquation : public Equation {
private:
    double a;
    double b;
    double c;

public:
    QuadraticEquation(double a_val, double b_val, double c_val) : a(a_val), b(b_val), c(c_val) {}

    ~QuadraticEquation() override {
        std::cout << "[Деструктор QuadraticEquation]" << std::endl;
    }

    void findRoots() const override {
        std::cout << "--- Квадратне рівняння " << a << "x^2 + " << b << "x + " << c << " = 0 ---" << std::endl;
        
        if (a == 0) {
            std::cout << "Коефіцієнт 'a' дорівнює нулю. Це лінійне рівняння." << std::endl;
            LinearEquation lin(b, c);
            lin.findRoots();
            return;
        }

        double discriminant = b * b - 4 * a * c;

        if (discriminant > 0) {
            double x1 = (-b + std::sqrt(discriminant)) / (2 * a);
            double x2 = (-b - std::sqrt(discriminant)) / (2 * a);
            std::cout << "Результат: Рівняння має два дійсні корені:" << std::endl;
            std::cout << "x1 = " << x1 << std::endl;
            std::cout << "x2 = " << x2 << std::endl;
        } else if (discriminant == 0) {
            double x = -b / (2 * a);
            std::cout << "Результат: Рівняння має один дійсний корінь:" << std::endl;
            std::cout << "x = " << x << std::endl;
        } else {
            std::cout << "Результат: Рівняння не має дійсних коренів (дискримінант < 0)." << std::endl;
        }
        std::cout << std::endl;
    }
};

int main() {
    setlocale(LC_ALL, "uk_UA.UTF-8");

    Equation* eq1 = new LinearEquation(2.5, -5.0);
    Equation* eq2 = new QuadraticEquation(1.0, -3.0, 2.0);
    Equation* eq3 = new QuadraticEquation(1.0, 2.0, 5.0);

    eq1->findRoots();
    eq2->findRoots();
    eq3->findRoots();

    delete eq1;
    delete eq2;
    delete eq3;

    return 0;
}