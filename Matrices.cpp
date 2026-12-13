#include "Matrices.h"
#include <stdexcept>
#include <cmath>
#include <iostream>
#include <vector>
#include <iomanip>

const double EPSILON = 0.01; //for float comparisons

namespace Matrices {
    ///Construct a matrix of the specified size.
    ///Initialize each element to 0.
    Matrix::Matrix(int _rows, int _cols)
        : rows(_rows), cols(_cols)
        , a(_rows, std::vector<double>(_cols, 0.0))
    {}


    ///Add each corresponding element.
    ///usage:  c = a + b;
    Matrix operator+(const Matrix& a, const Matrix& b) {
        if (a.getRows() != b.getRows() || a.getCols() != b.getCols()) {
            throw std::runtime_error("To add matrices a and b, they must be the same size.");
        }

        Matrix c(a.getRows(), a.getCols());
        for (int i = 0; i < a.getRows(); i++) {     // i == row
            for (int j = 0; j < a.getCols(); j++)   // j == col
            {
                c(i, j) = a(i, j) + b(i, j);
            }
        }
        return c;
    }

    ///Matrix multiply.  Each element will be the dot product of its a matrices row vector by its b matrices column vector
    ///usage:  c = a * b;
    Matrix operator*(const Matrix& a, const Matrix& b) {
        if (a.getCols() != b.getRows()) {
            throw std::runtime_error("To multiply matrices a * b, a's columns must equal b's rows.");
        }

        Matrix c(a.getRows(), b.getCols());

        for (int i = 0; i < c.getRows(); i++) {         //i == row
            for (int j = 0; j < c.getCols(); j++) {     //j == col
                for (int k = 0; k < a.getCols(); k++) {
                    c(i, j) += a(i, k) * b(k, j);
                }
            }
        }
        return c;
    }

    ///Matrix comparison.  See description.
    ///usage:  a == b
    bool operator==(const Matrix& a, const Matrix& b) {
        if (a.getRows() != b.getRows() || a.getCols() != b.getCols()) {
            return false;
        }

        for (int i = 0; i < a.getRows(); i++) {         //i == row
            for (int j = 0; j < a.getCols(); j++) {     //j == col
                if (abs(a(i, j) - b(i, j)) > EPSILON) {
                    return false;
                }
            }
        }
        return true;
    }

    bool operator!=(const Matrix& a, const Matrix& b) {return !(a == b);}

    ostream& operator<<(ostream& os, const Matrix& a) {
        for (int i = 0; i < a.getRows(); i++) {         //i == row
            for (int j = 0; j < a.getCols(); j++) {     //j == col
                os << a(i, j) << ' ';
            }
            os << endl;
        }
        return os;
    }


    RotationMatrix::RotationMatrix(double theta) : Matrix(2, 2) {
        /*
        cos(theta)  -sin(theta)
        sin(theta)   cos(theta)
        */
        a.at(0).at(0) =  cos(theta);
        a.at(0).at(1) = -sin(theta);
        a.at(1).at(0) =  sin(theta);
        a.at(1).at(1) =  cos(theta);
    }

    ScalingMatrix::ScalingMatrix(double scale) : Matrix(2, 2) {
    /*
    scale   0
    0       scale
    */
        a.at(0).at(0) = scale;
        a.at(1).at(0) = 0;
        a.at(0).at(1) = 0;
        a.at(1).at(1) = scale;
    }

    TranslationMatrix::TranslationMatrix(double xShift, double yShift, int nCols) : Matrix (2, nCols) {
        for (int i = 0; i < nCols; i++) {a.at(0).at(i) = xShift;}
        for (int i = 0; i < nCols; i++) {a.at(1).at(i) = yShift;}
    }
}
