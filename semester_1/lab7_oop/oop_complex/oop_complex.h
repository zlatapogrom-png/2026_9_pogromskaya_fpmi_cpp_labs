#pragma once

#include <cmath>
#include <iosfwd>

class Complex {
private:
    double real_;
    double imag_;

public:
    Complex();
    Complex(double real, double imag = 0);
    Complex(const Complex& other);

    Complex& operator=(const Complex& other);

    double Real() const;
    double Imag() const;
    double Abs() const;

    void Real(double value);
    void Imag(double value);

    bool operator==(const Complex& other) const;
    bool operator!=(const Complex& other) const;

    Complex operator+() const;
    Complex operator-() const;

    Complex& operator+=(const Complex& other);
    Complex& operator-=(const Complex& other);
    Complex& operator*=(const Complex& other);
    Complex& operator/=(const Complex& other);

    Complex& operator+=(double value);
    Complex& operator-=(double value);
    Complex& operator*=(double value);
    Complex& operator/=(double value);

    friend std::ostream& operator<<(std::ostream& out, const Complex& z);
    friend std::istream& operator>>(std::istream& in, Complex& z);

    friend Complex operator+(const Complex& a, const Complex& b);
    friend Complex operator-(const Complex& a, const Complex& b);
    friend Complex operator*(const Complex& a, const Complex& b);
    friend Complex operator/(const Complex& a, const Complex& b);

    friend Complex operator+(const Complex& a, double b);
    friend Complex operator+(double a, const Complex& b);

    friend Complex operator-(const Complex& a, double b);
    friend Complex operator-(double a, const Complex& b);

    friend Complex operator*(const Complex& a, double b);
    friend Complex operator*(double a, const Complex& b);

    friend Complex operator/(const Complex& a, double b);
    friend Complex operator/(double a, const Complex& b);
};
