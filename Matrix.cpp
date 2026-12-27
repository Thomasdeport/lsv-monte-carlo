#include "Matrix.h"

#include <iomanip>  
#include <iostream>
#include <stdexcept> 

using namespace std;

Matrix::Matrix(int rows, int cols) {
    this->rows = rows;
    this->cols = cols;
    data = vector<double>(rows * cols, 0.0);  // rows*cols values, all set to 0 at the start
}

// the element (i, j) is at position i * cols + j in the vector, i.e. we just flatten the matrix : (m,n) => (1, m*n)
// e.g. in a 2x2 matrix: (0,0) -> 0, (0,1) -> 1, (1,0) -> 2, (1,1) -> 3
double Matrix::get(int i, int j) const {
    return data[i * cols + j];
}

void Matrix::set(int i, int j, double value) {
    data[i * cols + j] = value;
}

int Matrix::getRows() const {
    return rows;
}

int Matrix::getCols() const {
    return cols;
}

// rows become columns: element (i, j) goes to (j, i)
Matrix Matrix::transpose() const {
    Matrix result(cols, rows);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result.set(j, i, get(i, j));
        }
    }
    return result;
}

// usual matrix product: result(i, j) = sum over k of this(i, k) * other(k, j)
Matrix Matrix::multiply(const Matrix& other) const {
    // the product only makes sense if (rows x cols) * (cols x something) otherwise we raise an exception
    if (cols != other.rows) {
        throw invalid_argument("Matrix::multiply: incompatible dimensions");
    }
    Matrix result(rows, other.cols); // init the output matrix using the input dimensions ((i,k)(k,j) = (i,j)) 
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < other.cols; j++) {
            double sum = 0.0;
            for (int k = 0; k < cols; k++) {
                sum += get(i, k) * other.get(k, j);
            }
            result.set(i, j, sum);
        }
    }
    return result;
}

// prints the matrix on the screen, setw(12) so that the columns are aligned
void Matrix::display() const {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << setw(12) << fixed << setprecision(4) << get(i, j);
        }
        cout << endl;
    }
}
