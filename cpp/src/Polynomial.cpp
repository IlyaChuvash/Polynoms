#include "Polynomial.h"
#include <sstream>
#include <vector>
#include <algorithm>
#include <cmath>

void Polynomial::addTerm(double coeff, int x, int y, int z) {
    if (std::abs(coeff) < 1e-10) return;
    MonomialKey key(x, y, z);
    double newCoeff = terms[key] + coeff;
    if (std::abs(newCoeff) < 1e-10) {
        terms.erase(key);
    } else {
        terms[key] = newCoeff;
    }
}

bool Polynomial::removeTerm(int x, int y, int z) {
    if (x < 0 || x > 1000 || y < 0 || y > 1000 || z < 0 || z > 1000) return false;
    MonomialKey key(x, y, z);
    return terms.erase(key) > 0;
}

double Polynomial::getCoefficient(int x, int y, int z) const {
    MonomialKey key(x, y, z);
    auto it = terms.find(key);
    return it != terms.end() ? it->second : 0.0;
}

Polynomial Polynomial::operator+(const Polynomial& other) const {
    Polynomial result = *this;
    for (const auto& [k, v] : other.terms) result.addTerm(v, k.x, k.y, k.z);
    return result;
}

Polynomial Polynomial::operator-(const Polynomial& other) const {
    Polynomial result = *this;
    for (const auto& [k, v] : other.terms) result.addTerm(-v, k.x, k.y, k.z);
    return result;
}

Polynomial Polynomial::operator*(const Polynomial& other) const {
    Polynomial result;
    for (const auto& [k1, v1] : terms) {
        for (const auto& [k2, v2] : other.terms) {
            if (k1.x + k2.x > 1000 || k1.y + k2.y > 1000 || k1.z + k2.z > 1000) {
                throw std::overflow_error("Degree exceeds 1000 in multiplication.");
            }
            result.addTerm(v1 * v2, k1.x + k2.x, k1.y + k2.y, k1.z + k2.z);
        }
    }
    return result;
}

Polynomial Polynomial::operator*(double scalar) const {
    Polynomial result;
    if (std::abs(scalar) < 1e-10) return result;
    for (const auto& [k, v] : terms) {
        result.addTerm(v * scalar, k.x, k.y, k.z);
    }
    return result;
}

std::string Polynomial::toString() const {
    if (terms.empty()) return "0";
    
    std::vector<std::pair<MonomialKey, double>> st(terms.begin(), terms.end());
    std::sort(st.begin(), st.end(), [](const auto& a, const auto& b) {
        if (a.first.x != b.first.x) return a.first.x > b.first.x;
        if (a.first.y != b.first.y) return a.first.y > b.first.y;
        return a.first.z > b.first.z;
    });

    std::ostringstream oss;
    bool first = true;
    for (const auto& [k, v] : st) {
        if (!first) {
            oss << (v > 0 ? " + " : " - ");
        } else {
            if (v < 0) oss << "-";
        }
        first = false;
        oss << std::abs(v) << "x^" << k.x << "y^" << k.y << "z^" << k.z;
    }
    return oss.str();
}
