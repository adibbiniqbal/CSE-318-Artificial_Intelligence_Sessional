#include <bits/stdc++.h>

using namespace std;

struct SAResult
{
    vector<int> bestTour;
    int bestCost;
    int initialCost;
    vector<int> initialTour;
    int totalIterations;
    int acceptedMoves;
    int worseMovesAccepted;
    double executionTime;
    int worstCost;
    double avgCost;
};

void readInput(const string &filename, int &N, vector<vector<int>> &costMatrix)
{
    ifstream inFile(filename);
    if (!inFile.is_open())
    {
        throw runtime_error("Could not open input file: " + filename);
    }
    inFile >> N;
    costMatrix.resize(N, vector<int>(N));
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            inFile >> costMatrix[i][j];
        }
    }
    inFile.close();
}

int calculateTourCost(const vector<int> &tour, const vector<vector<int>> &costMatrix)
{
    int totalCost = 0;
    int n = tour.size();
    for (int i = 0; i < n; i++)
    {
        int u = tour[i];
        int v = tour[(i + 1) % n];
        totalCost += costMatrix[u][v];
    }
    return totalCost;
}

vector<int> greedyTSP(int N, const vector<vector<int>> &costMatrix, int &greedyCost)
{
    vector<int> tour;
    vector<bool> visited(N, false);
    int currentCity = 0;
    tour.push_back(currentCity);
    visited[currentCity] = true;

    for (int step = 1; step < N; step++)
    {
        int nextCity = -1;
        int minCost = INT_MAX;
        for (int j = 0; j < N; j++)
        {
            if (!visited[j] && costMatrix[currentCity][j] < minCost)
            {
                minCost = costMatrix[currentCity][j];
                nextCity = j;
            }
        }
        visited[nextCity] = true;
        tour.push_back(nextCity);
        currentCity = nextCity;
    }
    greedyCost = calculateTourCost(tour, costMatrix);
    return tour;
}

vector<int> generateRandomTour(int N, unsigned int seedOffset = 0)
{
    vector<int> tour(N);
    for (int i = 0; i < N; ++i)
        tour[i] = i;
    unsigned seed = chrono::system_clock::now().time_since_epoch().count() + seedOffset;
    shuffle(tour.begin() + 1, tour.end(), default_random_engine(seed));
    return tour;
}

vector<int> generateNeighbor(const vector<int> &currentTour, int i, int j)
{
    int n = currentTour.size();
    vector<int> newTour = currentTour;
    if (i > j)
        swap(i, j);
    if (i == j)
    {
        if (j < n - 1)
            j++;
        else if (i > 1)
            i--;
    }

    reverse(newTour.begin() + i, newTour.begin() + j + 1);
    return newTour;
}

SAResult simulatedAnnealing(int N, const vector<vector<int>> &costMatrix, const vector<int> &initialTour, double T0, double alpha, double Tmin, int iterPerTemp, int maxIter, int seed)
{
    auto startTime = chrono::high_resolution_clock::now();
    vector<int> currentTour = initialTour;
    int currentCost = calculateTourCost(currentTour, costMatrix);

    vector<int> bestTour = currentTour;
    int bestCost = currentCost;
    int initialCost = currentCost;

    double T = T0;
    int totalIterations = 0;
    int acceptedMoves = 0;
    int worseMovesAccepted = 0;

    mt19937 gen(seed);
    uniform_int_distribution<> posDis(1, N - 1);
    uniform_real_distribution<> probDis(0.0, 1.0);

    while (T > Tmin && totalIterations < maxIter)
    {
        for (int iter = 0; iter < iterPerTemp && totalIterations < maxIter; iter++)
        {
            totalIterations++;
            int i = posDis(gen);
            int j = posDis(gen);
            vector<int> newTour = generateNeighbor(currentTour, i, j);
            int newCost = calculateTourCost(newTour, costMatrix);
            int delta = newCost - currentCost;

            if (delta <= 0)
            {
                currentTour = newTour;
                currentCost = newCost;
                acceptedMoves++;
                if (currentCost < bestCost)
                {
                    bestTour = currentTour;
                    bestCost = currentCost;
                }
            }
            else
            {
                double probability = exp(-delta / T);
                if (probDis(gen) < probability)
                {
                    currentTour = newTour;
                    currentCost = newCost;
                    acceptedMoves++;
                    worseMovesAccepted++;
                }
            }
        }
        T *= alpha;
    }

    auto endTime = chrono::high_resolution_clock::now();
    double execTime = chrono::duration<double>(endTime - startTime).count();
    return {bestTour, bestCost, initialCost, initialTour, totalIterations, acceptedMoves, worseMovesAccepted, execTime, bestCost, (double)bestCost};
}

void printResults(ostream &out, int N, const vector<int> &greedyTour, int greedyCost, double greedyTime, const SAResult &saResult, double T0, double alpha)
{
    out << "========================================\n";
    out << "        TRAVELLING SALESMAN PROBLEM      \n";
    out << "========================================\n";
    out << "Number of Cities: " << N << "\n\n";

    out << "---------- GREEDY METHOD ----------\n";
    out << "Tour:\n";
    for (int i = 0; i < greedyTour.size(); i++)
    {
        out << greedyTour[i] << " -> ";
    }
    out << greedyTour[0] << "\n";
    out << "Total Cost: " << greedyCost << "\n";
    out << "Execution Time: " << fixed << setprecision(4) << greedyTime << " seconds\n\n";

    out << "---------- SIMULATED ANNEALING ----------\n";
    out << "Initial Tour:\n";
    for (int i = 0; i < saResult.initialTour.size(); i++)
    {
        out << saResult.initialTour[i] << " -> ";
    }
    out << saResult.initialTour[0] << "\n";
    out << "\nInitial Cost: " << saResult.initialCost << "\n";
    out << "\nBest Tour Found:\n";
    for (int i = 0; i < saResult.bestTour.size(); i++)
    {
        out << saResult.bestTour[i] << " -> ";
    }
    out << saResult.bestTour[0] << "\n";
    out << "\nBest Cost: " << saResult.bestCost << "\n";
    out << "\nInitial Temperature: " << T0 << "\n";
    out << "Cooling Rate: " << alpha << "\n";
    out << "Total Iterations: " << saResult.totalIterations << "\n";
    out << "\nAccepted Moves: " << saResult.acceptedMoves << "\n";
    out << "Worse Moves Accepted: " << saResult.worseMovesAccepted << "\n";
    out << "\nExecution Time: " << saResult.executionTime << " seconds\n\n";

    out << "---------- COMPARISON ----------\n";
    out << "Greedy Cost: " << greedyCost << "\n";
    out << "Simulated Annealing Cost: " << saResult.bestCost << "\n";
    out << "\nBest Method for This Run:\n";
    if (greedyCost < saResult.bestCost)
    {
        out << "Greedy Method\n";
    }
    else if (saResult.bestCost < greedyCost)
    {
        out << "Simulated Annealing\n";
    }
    else
    {
        out << "Both methods produced the same cost.\n";
    }
    out << "========================================\n";
}

void runSingleSimulation(const string &inputFilename, const string &outputFilename, double T0, double alpha, double Tmin, int iterPerTemp, int maxIter, int seed, bool useGreedyInit)
{
    int N;
    vector<vector<int>> costMatrix;
    readInput(inputFilename, N, costMatrix);

    auto startGreedy = chrono::high_resolution_clock::now();
    int greedyCost = 0;
    vector<int> greedyTour = greedyTSP(N, costMatrix, greedyCost);
    auto endGreedy = chrono::high_resolution_clock::now();
    double greedyTime = chrono::duration<double>(endGreedy - startGreedy).count();

    vector<int> initialTour;
    if (useGreedyInit)
    {
        initialTour = greedyTour;
    }
    else
    {
        initialTour = generateRandomTour(N, seed);
    }

    SAResult saResult = simulatedAnnealing(N, costMatrix, initialTour, T0, alpha, Tmin, iterPerTemp, maxIter, seed);

    ofstream outFile(outputFilename);
    printResults(outFile, N, greedyTour, greedyCost, greedyTime, saResult, T0, alpha);
    printResults(cout, N, greedyTour, greedyCost, greedyTime, saResult, T0, alpha);
    outFile.close();
}

void runExperimentsCSV(const vector<string> &testFiles, const string &csvFilename)
{
    ofstream csvFile(csvFilename);
    csvFile << "Instance,Cities,T0,Alpha,InitType,GreedyCost,SABest,SAAvg,SAWorst,Improvement(%),GTime,SATime\n";

    int testIndex = 1;
    for (const string &file : testFiles)
    {
        int N;
        vector<vector<int>> costMatrix;
        try
        {
            readInput(file, N, costMatrix);
        }
        catch (...)
        {
            continue;
        }

        auto startG = chrono::high_resolution_clock::now();
        int gCost = 0;
        vector<int> gTour = greedyTSP(N, costMatrix, gCost);
        auto endG = chrono::high_resolution_clock::now();
        double gTime = chrono::duration<double>(endG - startG).count();

        vector<double> temperatures = {100.0, 1000.0, 5000.0};
        vector<double> coolingRates = {0.90, 0.95, 0.995};
        vector<string> initTypes = {"Greedy", "Random"};

        for (double t0 : temperatures)
        {
            for (double alpha : coolingRates)
            {
                for (const string &initType : initTypes)
                {
                    int runs = 5;
                    int bestCost = 1e9;
                    int worstCost = -1e9;
                    double totalCost = 0;
                    double totalTime = 0;

                    for (int r = 0; r < runs; ++r)
                    {
                        vector<int> initialTour;
                        if (initType == "Greedy")
                        {
                            initialTour = gTour;
                        }
                        else
                        {
                            initialTour = generateRandomTour(N, r);
                        }

                        SAResult res = simulatedAnnealing(N, costMatrix, initialTour, t0, alpha, 0.001, 200, 100000, 42 + r);
                        if (res.bestCost < bestCost)
                            bestCost = res.bestCost;
                        if (res.bestCost > worstCost)
                            worstCost = res.bestCost;
                        totalCost += res.bestCost;
                        totalTime += res.executionTime;
                    }

                    double avgCost = totalCost / runs;
                    double avgTime = totalTime / runs;
                    double improvement = ((double)(gCost - bestCost) / gCost) * 100.0;

                    csvFile << "Test" << testIndex << "," << N << "," << t0 << "," << alpha << ","
                            << initType << ","
                            << gCost << "," << bestCost << "," << fixed << setprecision(2) << avgCost << ","
                            << worstCost << "," << setprecision(2) << improvement << "%,"
                            << setprecision(4) << gTime << "," << avgTime << "\n";
                }
            }
        }
        testIndex++;
    }
    csvFile.close();
}

int main()
{
    double T0 = 1000.0;
    double alpha = 0.995;
    double Tmin = 0.001;
    int iterPerTemp = 100;
    int maxIter = 100000;
    int seed = 42;
    bool useGreedyInit = false;

    runSingleSimulation("input.txt", "output.txt", T0, alpha, Tmin, iterPerTemp, maxIter, seed, useGreedyInit);

    // vector<string> benchmarkFiles = {"input.txt"};
    // vector<string> benchmarkFiles;
    // for(int i = 1; i <= 5; i++){
    //     benchmarkFiles.push_back(("input/input" + to_string(i) + ".txt"));
    // }
    // runExperimentsCSV(benchmarkFiles, "experimental_results.csv");

    return 0;
}