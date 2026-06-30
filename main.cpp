#include <iostream>
#include <thread>
#include <vector>
#include <mutex>
#include <chrono>
#include <windows.h>
using namespace std;
mutex mtx; // М'ютекс для синхронізації доступу до матриці

// замінятиме кожен додатний елемент масиву на 0
void replacePositiveWithZero(vector <vector <double>>& matrix) {
	for (size_t i = 0; i < matrix.size(); ++i) {
		for (size_t j = 0; j < matrix[i].size(); ++j) {
			lock_guard<mutex> lock(mtx);
			if (matrix[i][j] > 0) {
				matrix[i][j] = 0;
			}
		}
		this_thread::sleep_for(chrono::milliseconds(10));
	}
}

// виводитиме на екран рядки, у яких є принаймні один нульовий елемент
void printRowsWithZero(vector<vector<double>>& matrix) {
	for (size_t i = 0; i < matrix.size(); ++i) {
		bool hasZero = false;
		{
			lock_guard<mutex> lock(mtx);
			for (size_t j = 0; j < matrix[i].size(); ++j) {
				if (matrix[i][j] == 0) {
					hasZero = true;
					break;
				}
			}
		}
		if (hasZero) {
			lock_guard<mutex> lock(mtx);
			cout << "Рядок " << i << " містить 0: ";
			for (const auto& elem : matrix[i]) {
				cout << elem << " ";
			}
			cout << "\n";
		}
		this_thread::sleep_for(chrono::milliseconds(50));
	}
}

int main() {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	vector<vector<double>> matrix = {
			{1.5, -2.0, 3.7, 0.0, 4.1},
			{-1.2, 2.3, -3.4, 5.6, 7.8},
			{0.0, 1.9, -2.5, 3.3, -4.4},
			{2.2, -1.1, 0.0, 4.5, 6.7}
	};

	cout << "Початкова матриця:\n";
	for (const auto& row : matrix) {
		for (const auto& elem : row) {
			cout << elem << "\t";
		}
		cout << "\n";
	}

	thread t1(replacePositiveWithZero, ref(matrix));
	thread t2(printRowsWithZero, ref(matrix));

	t1.join();
	t2.join();

	cout << "Кінцева матриця:\n";
	for (const auto& row : matrix) {
		for (const auto& elem : row) {
			cout << elem << "\t";
		}
		cout << "\n";
	}
	return 0;
}