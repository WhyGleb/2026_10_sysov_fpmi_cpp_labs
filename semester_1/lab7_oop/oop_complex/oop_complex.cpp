#include "oop_complex.h"
#include <cmath>
#include <stdexcept>

Complex::Complex() : real(0.0), im(0.0) {
}

Complex::Complex(double re, double im_v) : real(re), im(im_v) {
}

Complex::Complex(const Complex& other) : real(other.real), im(other.im) {
}

Complex& Complex::operator=(const Complex& other) {
    if (this != &other) {
        real = other.real;
        im = other.im;
    }
    return *this;
}

double Complex::Real() const {
    return real;
}
void Complex::Real(double value) {
    real = value;
}

double Complex::Imag() const {
    return im;
}
void Complex::Imag(double value) {
    im = value;
}

double Complex::Abs() const {
    return std::sqrt(real * real + im * im);
}

bool Complex::operator==(const Complex& other) const {
    return real == other.real && im == other.im;
}

bool Complex::operator!=(const Complex& other) const {
    return !(*this == other);
}

Complex Complex::operator+() const {
    return *this;
}

Complex Complex::operator-() const {
    return Complex(-real, -im);
}

Complex Complex::operator+(const Complex& o) const {
    return Complex(real + o.real, im + o.im);
}

Complex Complex::operator-(const Complex& o) const {
    return Complex(real - o.real, im - o.im);
}

Complex Complex::operator*(const Complex& o) const {
    return Complex(real * o.real - im * o.im, real * o.im + im * o.real);
}

Complex Complex::operator/(const Complex& o) const {
    double d = o.real * o.real + o.im * o.im;
    if (d == 0.0)
        throw std::runtime_error("division by zero");
    return Complex((real * o.real + im * o.im) / d, (im * o.real - real * o.im) / d);
}

Complex Complex::operator+(double s) const {
    return Complex(real + s, im);
}

Complex Complex::operator-(double s) const {
    return Complex(real - s, im);
}

Complex Complex::operator*(double s) const {
    return Complex(real * s, im * s);
}

Complex Complex::operator/(double s) const {
    if (s == 0.0)
        throw std::runtime_error("division by zero");
    return Complex(real / s, im / s);
}

Complex& Complex::operator+=(const Complex& o) {
    real += o.real;
    im += o.im;
    return *this;
}

Complex& Complex::operator-=(const Complex& o) {
    real -= o.real;
    im -= o.im;
    return *this;
}

Complex& Complex::operator*=(const Complex& o) {
    *this = *this * o;
    return *this;
}

Complex& Complex::operator/=(const Complex& o) {
    *this = *this / o;
    return *this;
}

Complex& Complex::operator+=(double s) {
    real += s;
    return *this;
}

Complex& Complex::operator-=(double s) {
    real -= s;
    return *this;
}

Complex& Complex::operator*=(double s) {
    real *= s;
    im *= s;
    return *this;
}

Complex& Complex::operator/=(double s) {
    if (s == 0.0)
        throw std::runtime_error("division by zero");
    real /= s;
    im /= s;
    return *this;
}

std::ostream& operator<<(std::ostream& out, const Complex& c) {
    out << c.real;
    if (c.im >= 0)
        out << "+";
    out << c.im << "i";
    return out;
}

std::istream& operator>>(std::istream& in, Complex& c) {
    in >> c.real >> c.im;
    return in;
}

Complex operator+(double s, const Complex& c) {
    return c + s;
}

Complex operator-(double s, const Complex& c) {
    return Complex(s - c.Real(), -c.Imag());
}

Complex operator*(double s, const Complex& c) {
    return c * s;
}

Complex operator/(double s, const Complex& c) {
    return Complex(s, 0.0) / c;
}