#include "hw1.h"
#include <vector>
#include <random>
#include <iostream>
#include <iomanip>
#include <cmath>

namespace algebra {
    Matrix zeros(size_t n, size_t m) {
        return Matrix(n, std::vector<double>(m, 0.0));
    }

    Matrix ones(size_t n, size_t m) {
        return Matrix(n, std::vector<double>(m, 1.0));
    }

    Matrix random(size_t n, size_t m, double min, double max) {
        if (min >= max) {
            throw std::logic_error("Invalid range for random matrix generation.");
        }

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<> dist(min, max);

        Matrix matrix(n, std::vector<double>(m));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                matrix[i][j] = dist(gen);
            }
        }
        return matrix;
    }

    void show(const Matrix& matrix) {
        for (const auto& row : matrix) {
            for (double val : row) {
                std::cout << std::fixed << std::setprecision(3) << std::setw(8) << val;
            }
        }
        std::cout << '\n';
    }

    Matrix multiply(const Matrix& matrix, double c) {
        int rows = matrix.size();
        int m = matrix[0].size();
        Matrix result(rows, std::vector<double>(m, 0.0));
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < m; j++) {
                result[i][j] = matrix[i][j] * c;
            }
        }
        return result;
    }

    Matrix multiply(const Matrix& matrix1, const Matrix& matrix2) {
        int n1 = matrix1.size();
        int m1 = matrix1[0].size();
        int n2 = matrix2.size();
        int m2 = matrix2[0].size();

        if (m1 != n2) {
            throw std::logic_error("Invalid matrixs for matrix multiply");
        }

        Matrix result(n1, std::vector<double>(m2, 0.0));
        for (int i = 0; i < n1; i++) {
            for (int j = 0; j < m2; j++) {
                for (int k = 0; k < m1; k++) {
                    result[i][j] += matrix1[i][k] * matrix2[k][j];
                }
            }
        }
        return result;
    }

    Matrix sum(const Matrix& matrix, double c) {
        for (const auto& row : matrix) {
            for (double val : row) {
                val += c;
            }
        }
        return matrix;
    }

    Matrix sum(const Matrix& matrix1, const Matrix& matrix2) {
        int rows1 = matrix1.size();
        int cols1 = matrix1[0].size();
        int rows2 = matrix2.size();
        int cols2 = matrix2[0].size();

        if (rows1 != rows2 || cols1 != cols2) {
            throw std::logic_error("Invalid matrix2 for matrix sum");
        }

        Matrix result(rows1, std::vector<double>(cols1, 0.0));
        for (int i = 0; i < rows1; i++) {
            for (int j = 0; j < cols2; j++) {
                result[i][j] = matrix1[i][j] + matrix2[i][j];
            }
        }
        return result;
    }

    Matrix transpose(const Matrix& matrix) {
        int n = matrix.size();
        int m = matrix[0].size();
        Matrix transMatrix(m, std::vector<double>(n, 0.0));
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                transMatrix[i][j] = matrix[j][i];
            }
        }
        return transMatrix;
    }

    Matrix minor(const Matrix& matrix, size_t n, size_t m) {
        int rows = matrix.size();
        int cols = matrix[0].size();

        if (n < 0 || n >= rows || m < 0 || m >= cols) {
            throw std::logic_error("Invalid n or m for minor matrix");
        }

        Matrix minorMatrix;
        for (int i = 0; i < rows; i++) {
            if (i == n) {
                continue;
            }
            std::vector<double> row;
            for (int j = 0; j < cols; j++) {
                if (j == m) {
                    continue;
                }
                row.push_back(matrix[i][j]);
            }
            minorMatrix.push_back(row);
        }
        return minorMatrix;
    }

    double determinant(const Matrix& matrix) {
        int rows = matrix.size();
        int cols = matrix[0].size();
        if (rows == 1 && cols == 1) {
            return matrix[0][0];
        }
        
        double result = 0.0;
        for (int j = 0; j < cols; j++) {
            result += std::pow(-1, j) * matrix[0][j] * determinant(minor(matrix, 0, j));
        }
        return result;
    }

    Matrix inverse(const Matrix& matrix) {
        int rows = matrix.size();
        int cols = matrix[0].size();
        if (rows != cols || rows == 0) {
            throw std::logic_error("Invalid matrix for inverse");
        }

        double determiant = determinant(matrix);
        Matrix transAdjMatrix(rows, std::vector<double>(cols, 0.0));
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                transAdjMatrix[i][j] = std::pow(-1, (i + j)) * determinant(minor(matrix, i, j));
            }
        }
        Matrix adjMatrix = transpose(transAdjMatrix);
        return multiply(adjMatrix, std::pow(determiant, -1));
    }

    Matrix concatenate(const Matrix& matrix1, const Matrix& matrix2, int axis) {
        int rows1 = matrix1.size();
        int cols1 = matrix1[0].size();
        int rows2 = matrix2.size();
        int cols2 = matrix2[0].size();
        if ((axis == 0 && cols1 != cols2) || (axis == 1&& rows1 != rows2)) {
            throw std::logic_error("Invalid matrixs for concatenate");
        }

        Matrix result;
        if (axis == 0) {
            result = Matrix(rows1 + rows2, std::vector<double>(cols1, 0.0));
            for (int i = 0; i < rows1; i++) {
                result[i] = matrix1[i];
            }
            for (int i = rows1; i < rows1 + rows2; i++) {
                result[i] = matrix2[i - rows1];
            }
            
        } else {
            result = Matrix(rows1, std::vector<double>(cols1, cols2));
            for (int i = 0; i < rows1; i++) {
                std::copy(matrix1[i].begin(), matrix1[i].end(), result[i].begin());
                std::copy(matrix2[i].begin(), matrix2[i].end(), result[i].begin() + cols1);
            }
        }
        return result;
    }

    Matrix ero_swap(const Matrix& matrix, size_t r1, size_t r2) {
        int rows = matrix.size();
        if (r1 >= rows || r2 >= rows || r1 < 0 || r2 < 0) {
            throw std::logic_error("Invalid r1 or r2");
        }

        Matrix swapedMatrix = matrix;
        swapedMatrix[r1] = matrix[r2];
        swapedMatrix[r2] = matrix[r1];
        return swapedMatrix;
    }

    Matrix ero_multiply(const Matrix& matrix, size_t r, double c) {
        int rows = matrix.size();
        if (r >= rows || r < 0) {
            throw std::logic_error("Invalid r");
        }

        Matrix multiMatrix = matrix;
        for (int i = 0; i < matrix[0].size(); i++) {
            multiMatrix[r][i] = matrix[r][i] * c;
        }
        return multiMatrix;
    }

    Matrix ero_sum(const Matrix& matrix, size_t r1, double c, size_t r2) {
        int rows = matrix.size();
        if (r1 >= rows || r2 >= rows || r1 < 0 || r2 < 0) {
            throw std::logic_error("Invalid r1 or r2");
        }

        Matrix sumedMatrix = matrix;
        for (int i = 0; i < matrix[0].size(); i++) {
            sumedMatrix[r2][i] += matrix[r1][i] * c;
        }
        return sumedMatrix;
    }

    Matrix upper_triangular(const Matrix& matrix) {
        Matrix triMatrix = matrix;
        int rows = triMatrix.size();
        int cols = triMatrix[0].size();
        if (rows != cols) {
            throw std::logic_error("Invalid matrix for upper_triangular");
        }

        for (int i = 0; i < rows - 1; i++) {
            if (triMatrix[i][i] == 0.0) {
                for (int j = i + 1; j < rows; j++) {
                    if (triMatrix[j][i] != 0.0) {
                        triMatrix = ero_swap(triMatrix, i, j);
                        break;
                    }
                }
            }
        }

        for (int i = 0; i < rows - 1; i++) {
            for (int j = i + 1; j < cols; j++) {
                triMatrix = ero_sum(triMatrix, i, -(triMatrix[j][i]/triMatrix[i][i]), j);
            }
        }
        return triMatrix;
    }

}