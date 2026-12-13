#include "Matrices.h"

namespace Matrices
{
    Matrix::Matrix(int _rows, int _cols)
    {
        a.resize(_rows);
        for (int i = 0; i < _rows; i++)
        {
            a.at(i).resize(_cols);
        }
        rows = _rows;
        cols = _cols;
    }

    Matrix operator+(const Matrix& a, const Matrix& b)
    {
        if (!(a.getRows() == b.getRows() && a.getCols() == b.getCols())) throw new runtime_error("Error: dimensions must agree");
        Matrix c(a.getRows(), a.getCols());
        for (int i = 0; i < c.getRows(); i++)
        {
            for (int j = 0; j < c.getCols(); j++)
            {
                c(i, j) = a(i, j) + b(i, j);
            }
        }
        return c;
    }


    Matrix operator*(const Matrix& a, const Matrix& b)
    {
        if (a.getCols() != b.getRows()) throw new runtime_error("Error: dimensions must agree");

        // int largerRows;
        // int largerCols;

        // if(a.getRows() > b.getRows()) { largerRows = a.getRows(); }
        // else largerRows = b.getRows();
        // if(a.getCols() > b.getCols()) { largerCols = a.getCols(); }
        // else largerCols = b.getCols();

        Matrix c(a.getRows(), b.getCols());
        for (int i = 0; i < a.getRows(); i++)
        {
            for (int j = 0; j < b.getCols(); j++)
            {
                double sum = 0.0;
                for (int k = 0; k < b.getRows(); k++)
                {
                    sum += a(i, k) * b(k, j);
                }
                c(i, j) = sum;
            }
        }
        return c;
    }

    bool operator==(const Matrix& a, const Matrix& b)
    {
        bool isEqual = true;

        //test if the rows and colums are equal
        if (a.getRows() != b.getRows() || a.getCols() != b.getCols())
        {
            isEqual = false;
        }

        bool isEachEqual = true;
        //test if all corresponding elements match
        for (int i = 0; i < a.getRows() && isEachEqual && isEqual; i++)
        {
            for (int j = 0; j < b.getCols(); j++)
            {
                if (abs(a(i, j) - b(i, j)) > 0.001)
                {
                    isEqual = false;
                    isEachEqual = false;
                }
            }
        }

        return isEqual;
    }

    bool operator!=(const Matrix& a, const Matrix& b)
    {
        return !(a == b);
    }

    ostream& operator<<(ostream& os, const Matrix& a)
    {
        for (int i = 0; i < a.getRows(); i++)
        {
            for (int j = 0; j < a.getCols(); j++)
            {
                os << setw(10) << a(i, j) << ' ';
            }
            os << endl << endl;
        }
        return os;
    }
    TranslationMatrix::TranslationMatrix(double xShift, double yShift, int nCols)
        : Matrix(2, nCols)
    {
        for (int i = 0; i < nCols; i++)
        {
            a.at(0).at(i) += xShift;
            a.at(1).at(i) += yShift;
        }
    }
    ScalingMatrix::ScalingMatrix(double scale) : Matrix(2, 2)
    {
        a.at(0).at(0) = scale;
        a.at(1).at(0) = 0;
        a.at(0).at(1) = 0;
        a.at(1).at(1) = scale;
    }
    RotationMatrix::RotationMatrix(double theta) : Matrix(2, 2)
    {
        a.at(0).at(0) = cos(theta);
        a.at(1).at(0) = -1 * sin(theta);
        a.at(0).at(1) = sin(theta);
        a.at(1).at(1) = cos(theta);
    }
}
