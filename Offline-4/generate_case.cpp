#include <iostream>
#include <vector>
#include <fstream>
#include <cmath>
#include <random>

using namespace std;

void generateTestCase(int N, const string& filename, unsigned int seed) {
    mt19937 gen(seed);
    uniform_int_distribution<> dis(0, 50);

    vector<pair<int, int>> coords(N);
    for (int i = 0; i < N; ++i) {
        coords[i] = {dis(gen), dis(gen)};
    }

    vector<vector<int>> costMatrix(N, vector<int>(N, 0));
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (i != j) {
                double dx = coords[i].first - coords[j].first;
                double dy = coords[i].second - coords[j].second;
                costMatrix[i][j] = (int)round(sqrt(dx * dx + dy * dy));
            }
        }
    }

    ofstream outFile(filename);
    if (!outFile.is_open()) {
        cerr << "Error creating file: " << filename << endl;
        return;
    }

    outFile << N << "\n";
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            outFile << costMatrix[i][j] << (j == N - 1 ? "" : " ");
        }
        outFile << "\n";
    }
    outFile.close();

    cout << "Generated test case for N = " << N << " at " << filename << endl;
}

int main() {
    vector<int> sizes = {10, 20, 50, 100, 200};
    int i = 1;
    for (int size : sizes) {
        string filename = "input/input" + to_string(i) + ".txt";
        generateTestCase(size, filename, 42 + size);
        i++;
    }
    return 0;
}