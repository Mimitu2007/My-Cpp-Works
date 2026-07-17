#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

class TQMatrix {
private:
    vector<vector<double>> matrix;
    int size;

public:
    TQMatrix() : size(0) {}
    TQMatrix(int n) : size(n) {
        matrix.resize(n, vector<double>(n, 0));
    }

    void input() {
        cout << "Введiть елементи матрицi " << size << "x" << size << ":" << endl;
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                cout << "[" << i << "][" << j << "]: ";
                cin >> matrix[i][j];
            }
        }
    }

    void display() const {
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                cout << setw(10) << matrix[i][j] << " ";
            }
            cout << endl;
        }
    }

    double average() const {
        if (size == 0) return 0;
        double sum = 0;
        for (const auto& row : matrix)
            for (double val : row) sum += val;
        return sum / (size * size);
    }

    double trace() const {
        double sum = 0;
        for (int i = 0; i < size; i++) sum += matrix[i][i];
        return sum;
    }

    TQMatrix operator-(const TQMatrix& other) const {
        TQMatrix result(size);
        for (int i = 0; i < size; i++)
            for (int j = 0; j < size; j++)
                result.matrix[i][j] = this->matrix[i][j] - other.matrix[i][j];
        return result;
    }

    TQMatrix operator*(const TQMatrix& other) const {
        TQMatrix result(size);
        for (int i = 0; i < size; i++)
            for (int j = 0; j < size; j++)
                for (int k = 0; k < size; k++)
                    result.matrix[i][j] += this->matrix[i][k] * other.matrix[k][j];
        return result;
    }
};

int main() {
    setlocale(LC_ALL, "Ukrainian");

    int n;
    cout << "Введiть розмiр матрицi: ";
    cin >> n;

    TQMatrix A(n), B(n);
    A.input();
    B.input();

    cout << "\nМатриця A - B:" << endl;
    (A - B).display();

    cout << "\nМатриця A * B:" << endl;
    (A * B).display();

    cout << "\nСлiд матрицi A: " << A.trace() << endl;
    cout << "Середнє значення матрицi A: " << A.average() << endl;

    return 0;
}