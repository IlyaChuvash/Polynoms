#pragma once
#include <unordered_map>
#include <stdexcept>
#include <string>
#include <cmath>

struct MonomialKey {
    int x, y, z;
    MonomialKey(int x = 0, int y = 0, int z = 0) : x(x), y(y), z(z) {
        if (x < 0 || x > 1000 || y < 0 || y > 1000 || z < 0 || z > 1000) {
            throw std::out_of_range("Degree must be between 0 and 1000.");
        }
    }
    bool operator==(const MonomialKey& o) const { return x == o.x && y == o.y && z == o.z; }
};

struct MonomialKeyHash {
    std::size_t operator()(const MonomialKey& k) const {
        return std::hash<int>()(k.x) ^ (std::hash<int>()(k.y) << 1) ^ (std::hash<int>()(k.z) << 2);
    }
};

class Polynomial {
private:
    std::unordered_map<MonomialKey, double, MonomialKeyHash> terms;

public:
    void addTerm(double coeff, int x, int y, int z);
    
    bool removeTerm(int x, int y, int z);
    
    Polynomial operator+(const Polynomial& other) const;
    Polynomial operator-(const Polynomial& other) const;
    Polynomial operator*(const Polynomial& other) const;
    Polynomial operator*(double scalar) const;
    friend Polynomial operator*(double scalar, const Polynomial& p) { return p * scalar; }
    
    double getCoefficient(int x, int y, int z) const;
    size_t size() const { return terms.size(); }
    std::string toString() const;
};
