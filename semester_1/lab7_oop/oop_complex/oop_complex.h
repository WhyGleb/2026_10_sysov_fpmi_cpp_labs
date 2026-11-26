#pragma once

#include <iostream>
#include <cmath>

class Complex {
public:
    Complex();
    Complex(double re, double im_v = 0.0);
    Complex(const Complex& other);
    Complex& operator=(const Complex& other);

    double Real() const;
    void Real(double value);
    double Imag() const;
    void Imag(double value);
    double Abs() const;

    bool operator==(const Complex& other) const;
    bool operator!=(const Complex& other) const;

    Complex operator+() const;
    Complex operator-() const;

    Complex operator+(const Complex& o) const;
    Complex operator-(const Complex& o) const;
    Complex operator*(const Complex& o) const;
    Complex operator/(const Complex& o) const;

    Complex operator+(double s) const;
    Complex operator-(double s) const;
    Complex operator*(double s) const;
    Complex operator/(double s) const;

    Complex& operator+=(const Complex& o);
    Complex& operator-=(const Complex& o);
    Complex& operator*=(const Complex& o);
    Complex& operator/=(const Complex& o);

    Complex& operator+=(double s);
    Complex& operator-=(double s);
    Complex& operator*=(double s);
    Complex& operator/=(double s);

    friend std::ostream& operator<<(std::ostream& out, const Complex& c);
    friend std::istream& operator>>(std::istream& in, Complex& c);

private:
    double real;
    double im;
};

Complex operator+(double s, const Complex& c);
Complex operator-(double s, const Complex& c);
Complex operator*(double s, const Complex& c);
Complex operator/(double s, const Complex& c);