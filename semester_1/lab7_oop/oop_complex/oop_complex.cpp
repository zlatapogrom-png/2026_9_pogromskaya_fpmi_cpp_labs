#include "oop_complex.h"

#include <iostream>
#include <stdexcept>


Complex::Complex() : real_(0), imag_(0) {
}

Complex::Complex(double real, double imag) : real_(real), imag_(imag) {
}

Complex::Complex(const Complex& other) : real_(other.real_), imag_(other.imag_) {
}


Complex& Complex::operator=(const Complex& other) {
    if (this != &other) {
        real_ = other.real_;
        imag_ = other.imag_;
    }

    return *this;
}


double Complex::Real() const {
    return real_;
}

double Complex::Imag() const {
    return imag_;
}

double Complex::Abs() const {
    return std::sqrt(real_ * real_ + imag_ * imag_);
}

void Complex::Real(double value) {
    real_ = value;
}

void Complex::Imag(double value) {
    imag_ = value;
}


bool Complex::operator==(const Complex& other) const {
    return real_ == other.real_ && imag_ == other.imag_;
}

bool Complex::operator!=(const Complex& other) const {
    return !(*this == other);
}


Complex Complex::operator+() const {
    return *this;
}

Complex Complex::operator-() const {
    return Complex(-real_, -imag_);
}


Complex& Complex::operator+=(const Complex& other) {
    real_ += other.real_;
    imag_ += other.imag_;

    return *this;
}

Complex& Complex::operator-=(const Complex& other) {
    real_ -= other.real_;
    imag_ -= other.imag_;

    return *this;
}


Complex& Complex::operator*=(const Complex& other) {
    double newReal = real_ * other.real_ - imag_ * other.imag_;
    double newImag = real_ * other.imag_ + imag_ * other.real_;

    real_ = newReal;
    imag_ = newImag;

    return *this;
}

Complex& Complex::operator/=(const Complex& other) {
    double denominator = other.real_ * other.real_ + other.imag_ * other.imag_;

    if (denominator == 0) {
        throw std::domain_error("Division by zero");
    }

    double newReal = (real_ * other.real_ + imag_ * other.imag_) / denominator;

    double newImag = (imag_ * other.real_ - real_ * other.imag_) / denominator;

    real_ = newReal;
    imag_ = newImag;

    return *this;
}


Complex& Complex::operator+=(double value) {
    real_ += value;
    return *this;
}

Complex& Complex::operator-=(double value) {
    real_ -= value;
    return *this;
}

Complex& Complex::operator*=(double value) {
    real_ *= value;
    imag_ *= value;
    return *this;
}

Complex& Complex::operator/=(double value) {
    if (value == 0) {
        throw std::domain_error("Division by zero");
    }

    real_ /= value;
    imag_ /= value;

    return *this;
}


std::ostream& operator<<(std::ostream& out, const Complex& z) {
    out << z.real_;

    if (z.imag_ >= 0) {
        out << " + " << z.imag_ << "i";
    } else {
        out << " - " << -z.imag_ << "i";
    }

    return out;
}

std::istream& operator>>(std::istream& in, Complex& z) {
    double real;
    double imag;

    if (in >> real >> imag) {
        z.real_ = real;
        z.imag_ = imag;
    }

    return in;
}


Complex operator+(const Complex& a, const Complex& b) {
    return Complex(a.real_ + b.real_, a.imag_ + b.imag_);
}

Complex operator-(const Complex& a, const Complex& b) {
    return Complex(a.real_ - b.real_, a.imag_ - b.imag_);
}

Complex operator*(const Complex& a, const Complex& b) {
    return Complex(a.real_ * b.real_ - a.imag_ * b.imag_, a.real_ * b.imag_ + a.imag_ * b.real_);
}

Complex operator/(const Complex& a, const Complex& b) {
    double denominator = b.real_ * b.real_ + b.imag_ * b.imag_;

    if (denominator == 0) {
        throw std::domain_error("Division by zero");
    }

    return Complex((a.real_ * b.real_ + a.imag_ * b.imag_) / denominator,
                   (a.imag_ * b.real_ - a.real_ * b.imag_) / denominator);
}


Complex operator+(const Complex& a, double b) {
    return Complex(a.real_ + b, a.imag_);
}

Complex operator+(double a, const Complex& b) {
    return Complex(a + b.real_, b.imag_);
}


Complex operator-(const Complex& a, double b) {
    return Complex(a.real_ - b, a.imag_);
}

Complex operator-(double a, const Complex& b) {
    return Complex(a - b.real_, -b.imag_);
}


Complex operator*(const Complex& a, double b) {
    return Complex(a.real_ * b, a.imag_ * b);
}

Complex operator*(double a, const Complex& b) {
    return Complex(a * b.real_, a * b.imag_);
}


Complex operator/(const Complex& a, double b) {
    if (b == 0) {
        throw std::domain_error("Division by zero");
    }

    return Complex(a.real_ / b, a.imag_ / b);
}

Complex operator/(double a, const Complex& b) {
    double denominator = b.real_ * b.real_ + b.imag_ * b.imag_;

    if (denominator == 0) {
        throw std::domain_error("Division by zero");
    }

    return Complex(a * b.real_ / denominator, -a * b.imag_ / denominator);
}