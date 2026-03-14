#include <gtest/gtest.h>
#include "Polynomial.h"

TEST(PolynomialTests, AddValidTerms) {
    Polynomial p;
    p.addTerm(5.0, 1, 2, 3);
    EXPECT_EQ(p.size(), 1);
    EXPECT_DOUBLE_EQ(p.getCoefficient(1, 2, 3), 5.0);
}

TEST(PolynomialTests, AddEliminatesZeroValues) {
    Polynomial p;
    p.addTerm(5.0, 1, 1, 1);
    p.addTerm(-5.0, 1, 1, 1);
    EXPECT_EQ(p.size(), 0);
}

TEST(PolynomialTests, RemoveTerm_Existing) {
    Polynomial p;
    p.addTerm(3.5, 5, 5, 5);
    p.addTerm(2.0, 1, 0, 0);

    EXPECT_TRUE(p.removeTerm(5, 5, 5));
    EXPECT_EQ(p.size(), 1);
    EXPECT_DOUBLE_EQ(p.getCoefficient(5, 5, 5), 0.0);
    EXPECT_DOUBLE_EQ(p.getCoefficient(1, 0, 0), 2.0);
}

TEST(PolynomialTests, RemoveTerm_NonExisting) {
    Polynomial p;
    p.addTerm(3.5, 5, 5, 5);

    EXPECT_FALSE(p.removeTerm(1, 1, 1));
    EXPECT_EQ(p.size(), 1);
}

TEST(PolynomialTests, RemoveTerm_OutOfBounds) {
    Polynomial p;
    EXPECT_FALSE(p.removeTerm(-1, 0, 0)); 
    EXPECT_FALSE(p.removeTerm(1001, 0, 0));
}

TEST(PolynomialTests, OperatorAdd_Polynomials) {
    Polynomial p1, p2;
    p1.addTerm(1.0, 1, 1, 1);
    p1.addTerm(2.0, 0, 0, 0);

    p2.addTerm(-1.0, 1, 1, 1);
    p2.addTerm(3.0, 2, 0, 0);

    Polynomial p3 = p1 + p2;
    EXPECT_EQ(p3.size(), 2);
    EXPECT_DOUBLE_EQ(p3.getCoefficient(0, 0, 0), 2.0);
    EXPECT_DOUBLE_EQ(p3.getCoefficient(2, 0, 0), 3.0);
    EXPECT_DOUBLE_EQ(p3.getCoefficient(1, 1, 1), 0.0);
}

TEST(PolynomialTests, OperatorSub_Polynomials) {
    Polynomial p1, p2;
    p1.addTerm(5.0, 2, 2, 2);
    p2.addTerm(3.0, 2, 2, 2);

    Polynomial diff = p1 - p2;
    EXPECT_EQ(diff.size(), 1);
    EXPECT_DOUBLE_EQ(diff.getCoefficient(2, 2, 2), 2.0);
}

TEST(PolynomialTests, OperatorMul_Constant) {
    Polynomial p;
    p.addTerm(2.5, 1, 0, 0);
    
    Polynomial res = p * 4.0;
    EXPECT_DOUBLE_EQ(res.getCoefficient(1, 0, 0), 10.0);
    EXPECT_DOUBLE_EQ((0.0 * p).size(), 0);
}

TEST(PolynomialTests, OperatorMul_Polynomials) {
    Polynomial p1, p2;
    p1.addTerm(2.0, 1, 0, 0);
    p1.addTerm(3.0, 0, 1, 0);

    p2.addTerm(4.0, 2, 0, 0);

    Polynomial p3 = p1 * p2;
    EXPECT_DOUBLE_EQ(p3.getCoefficient(3, 0, 0), 8.0);
    EXPECT_DOUBLE_EQ(p3.getCoefficient(2, 1, 0), 12.0);
    EXPECT_EQ(p3.size(), 2);
}

TEST(PolynomialTests, MultiplicationThrowsOnOverflow) {
    Polynomial p1, p2;
    p1.addTerm(1.0, 600, 0, 0);
    p2.addTerm(1.0, 500, 0, 0);

    EXPECT_THROW(p1 * p2, std::overflow_error);
}

TEST(PolynomialTests, ToStringFormatting) {
    Polynomial p;
    EXPECT_EQ(p.toString(), "0");

    p.addTerm(-2.5, 0, 1, 0);
    EXPECT_EQ(p.toString(), "-2.5x^0y^1z^0");

    p.addTerm(3.0, 2, 0, 0);
    EXPECT_EQ(p.toString(), "3x^2y^0z^0 - 2.5x^0y^1z^0");
}
