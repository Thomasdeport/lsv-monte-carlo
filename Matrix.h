// include guard
#ifndef MATRIX_H
#define MATRIX_H

#include <vector>

// Small matrix class with the interface asked in the assignment.
// here I decided to store the values row by row in one std::vector, it's easier than a 2D array
// It's used for the correlation of the two normals ((2x2) matrix = 4 coeff), and for the (S, L) table of the bonus.
class Matrix {
public:
    Matrix(int rows, int cols);

    // accessor (const, only reads) and mutator (changes a value)
    double get(int i, int j) const;
    void set(int i, int j, double value);

    // both return a new matrix and don't change the current one, hence the const
    Matrix transpose() const;
    // other is passed by const reference: no copy of the matrix, and we promise not to modify it
    Matrix multiply(const Matrix& other) const;

    void display() const;

    int getRows() const;
    int getCols() const;

private:
    int rows;
    int cols;
    std::vector<double> data;
};

#endif
