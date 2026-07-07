#include <bits/stdc++.h>
using namespace std;

struct vectorHash
{
    size_t operator()(const vector<int> &board) const
    {
        size_t hashVal = 0;
        for (int val : board)
        {
            hashVal = hashVal * 31 + val;
        }
        return hashVal;
    }
};

struct Node
{
    vector<int> board;
    int g;
    double h, f;
    shared_ptr<Node> parent;

    Node(const vector<int> &b, int g_val, float h_val, double w, shared_ptr<Node> p = nullptr) : board(b), g(g_val), h(h_val), parent(p)
    {
        f = g_val + w * h_val;
    }
};

struct compareNode
{
    bool operator()(const shared_ptr<Node> &a, const shared_ptr<Node> &b)
    {
        return (abs(a->f - b->f) < 1e-9) ? a->g > b->g : a->f > b->f;
    }
};

class Heuristic
{
public:
    virtual double calculate(const vector<int> &board, int k) = 0;
    virtual string getName() = 0;
    virtual ~Heuristic() {}
};

class HammingDistance : public Heuristic
{
public:
    double calculate(const vector<int> &board, int k) override
    {
        int count = 0;
        int n = k * k;
        for (int i = 0; i < n; i++)
        {
            if (board[i] == 0)
                continue;
            if (board[i] != i + 1)
                count++;
        }
        return count;
    }
    string getName() override
    {
        return "Hamming Distance";
    }
};

class ManhattanDistance : public Heuristic
{
public:
    double calculate(const vector<int> &board, int k) override
    {
        int distance = 0;
        int n = k * k;
        for (int i = 0; i < n; i++)
        {
            int val = board[i];
            if (board[i] == 0)
                continue;
            int currR = i / k;
            int currC = i % k;
            int targetR = (val - 1) / k;
            int targetC = (val - 1) % k;
            distance += abs(currR - targetR) + abs(currC - targetC);
        }
        return distance;
    }
    string getName() override
    {
        return "Manhattan Distance";
    }
};

class WeightedManhattanDistance : public Heuristic
{
public:
    double calculate(const vector<int> &board, int k) override
    {
        int distance = 0;
        int n = k * k;
        for (int i = 0; i < n; i++)
        {
            int val = board[i];
            if (board[i] == 0)
                continue;
            int currR = i / k;
            int currC = i % k;
            int targetR = (val - 1) / k;
            int targetC = (val - 1) % k;
            distance += val * (abs(currR - targetR) + abs(currC - targetC));
        }
        return distance;
    }
    string getName() override
    {
        return "Manhattan Distance";
    }
};

class EuclideanDistance : public Heuristic
{
public:
    double calculate(const vector<int> &board, int k) override
    {
        int distance = 0;
        int n = k * k;
        for (int i = 0; i < n; i++)
        {
            int val = board[i];
            if (board[i] == 0)
                continue;
            int currR = i / k;
            int currC = i % k;
            int targetR = (val - 1) / k;
            int targetC = (val - 1) % k;
            distance += sqrt(pow(currR - targetR, 2) + pow(currC - targetC, 2));
        }
        return distance;
    }
    string getName() override
    {
        return "Euclidean Distance";
    }
};

class LinearConflict : public Heuristic
{
public:
    double calculate(const vector<int> &board, int k) override
    {
        ManhattanDistance manhattan;
        double baseManhattan = manhattan.calculate(board, k);
        int conflicts = 0;

        for (int r = 0; r < k; r++)
        {
            for (int c1 = 0; c1 < k; c1++)
            {
                int t1 = board[r * k + c1];
                if (t1 == 0 || (t1 - 1) / k != r)
                    continue;
                for (int c2 = c1 + 1; c2 < k; c2++)
                {
                    int t2 = board[r * k + c2];
                    if (t2 == 0 || (t2 - 1) / k != r)
                        continue;
                    if ((t1 - 1) % k > (t2 - 1) % k)
                        conflicts++;
                }
            }
        }

        for (int c = 0; c < k; c++)
        {
            for (int r1 = 0; r1 < k; r1++)
            {
                int t1 = board[r1 * k + c];
                if (t1 == 0 || (t1 - 1) % k != c)
                    continue;
                for (int r2 = r1 + 1; r2 < k; r2++)
                {
                    int t2 = board[r2 * k + c];
                    if (t2 == 0 || (t2 - 1) % k != c)
                        continue;
                    if ((t1 - 1) / k > (t2 - 1) / k)
                        conflicts++;
                }
            }
        }
        return baseManhattan + 2.0 * conflicts;
    }
    string getName() override
    {
        return "Linear Conflict";
    }
};

class CustomHeuristic : public Heuristic
{
public:
    double calculate(const vector<int> &board, int k) override
    {
        int count = 0;
        int n = k * k;
        for (int i = 0; i < n; i++)
        {
            int val = board[i];
            if (board[i] == 0)
                continue;
            int currR = i / k;
            int currC = i % k;
            int targetR = (val - 1) / k;
            int targetC = (val - 1) % k;
            if (currR != targetR)
                count++;
            if (currC != targetC)
                count++;
        }
        return count;
    }
    string getName() override { return "Custom Heuristic"; }
};

int countInversions(const vector<int> &board, int n)
{
    int inversions = 0;
    for (int i = 0; i < n; i++)
    {
        if (board[i] == 0)
            continue;
        for (int j = i + 1; j < n; j++)
        {
            if (board[j] == 0)
                continue;
            if (board[i] > board[j])
                inversions++;
        }
    }
    return inversions;
}

bool isSolvable(const vector<int> &board, int k)
{
    int n = k * k;
    int inversions = countInversions(board, n);
    if (k & 1)
    {
        return (inversions & 1) == 0;
    }
    else
    {
        int blankIdx = 0;
        for (int i = 0; i < n; i++)
        {
            if (board[i] == 0)
            {
                blankIdx = i;
                break;
            }
        }
        int blankRowBottom = k - (blankIdx / k);
        return (blankRowBottom & 1) ? (inversions & 1) == 0 : (inversions & 1);
    }
}

bool isGoalState(const vector<int> &board)
{
    int n = board.size();
    for (int i = 0; i < n - 1; i++)
    {
        if (board[i] != i + 1)
            return false;
    }
    return board[n - 1] == 0;
}

vector<vector<int>> getNeighbors(const vector<int> &board, int k, int &g, long long &move)
{
    vector<vector<int>> neighbors;
    int blankIdx = 0;
    while (board[blankIdx] != 0)
        blankIdx++;
    int r = blankIdx / k;
    int c = blankIdx % k;

    int dr[] = {1, -1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    for (int i = 0; i < 4; i++)
    {
        int nr = r + dr[i];
        int nc = c + dc[i];
        if (nr >= 0 && nr < k && nc >= 0 && nc < k)
        {
            vector<int> nextBoard = board;
            swap(nextBoard[r * k + c], nextBoard[nr * k + nc]);
            g += (nextBoard[r * k + c] + nextBoard[nr * k + nc]) * move;
            neighbors.push_back(nextBoard);
        }
    }
    return neighbors;
}

void printBoard(ostream &out, const vector<int> &board, int k)
{
    for (int i = 0; i < k; i++)
    {
        for (int j = 0; j < k; j++)
        {
            out << board[i * k + j] << (j == k - 1 ? "" : " ");
        }
        out << endl;
    }
}

void printPath(ostream &out, shared_ptr<Node> goalNode, int k)
{
    vector<vector<int>> path;
    vector<int> cost;
    shared_ptr<Node> curr = goalNode;
    while (curr != nullptr)
    {
        path.push_back(curr->board);
        cost.push_back(curr->g);
        curr = curr->parent;
    }
    reverse(path.begin(), path.end());
    reverse(cost.begin(), cost.end());
    out << "Minimum number of moves = " << path.size() - 1 << endl;
    out << "Total path cost = " << cost[cost.size() - 1] << endl << endl;;
    // for (const auto &board : path)
    // {
    //     printBoard(out, board, k);
    //     out << endl;
    // }
    for (int i=0; i<cost.size();i++){
        printBoard(out, path[i],k);
        out << "Total cost = " <<  cost[i] << endl;
        out << endl;
    }
}

struct searchResult
{
    shared_ptr<Node> goalNode;
    long long expandedNodes;
};

searchResult aStarSearch(const vector<int> &initialBoard, int k, Heuristic &heuristic, double weight = 1.0)
{
    priority_queue<shared_ptr<Node>, vector<shared_ptr<Node>>, compareNode> openList;
    unordered_set<vector<int>, vectorHash> closedList;
    unordered_map<vector<int>, int, vectorHash> visitedCost;

    shared_ptr<Node> root = make_shared<Node>(initialBoard, 0, heuristic.calculate(initialBoard, k), weight, nullptr);
    openList.push(root);
    visitedCost[initialBoard] = 0;
    long long expandedCount = 0;
    long long move = 1;

    while (!openList.empty())
    {
        shared_ptr<Node> current = openList.top();
        openList.pop();
        if (closedList.count(current->board))
            continue;
        closedList.insert(current->board);
        expandedCount++;
        if (isGoalState(current->board))
            return {current, expandedCount};
        int tentativeG;
        for (const vector<int> &neighbor : getNeighbors(current->board, k, tentativeG, move))
        {
            if (closedList.count(neighbor))
                continue;
            // int tentativeG = current->g + 1;
            if (visitedCost.find(neighbor) != visitedCost.end() && tentativeG >= visitedCost[neighbor])
                continue;
            visitedCost[neighbor] = tentativeG;
            double h_val = heuristic.calculate(neighbor, k);
            shared_ptr<Node> childNode = make_shared<Node>(neighbor, tentativeG, h_val, weight, current);
            openList.push(childNode);
            move++;
        }
    }
    return {nullptr, expandedCount};
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        cerr << "Usage: " << argv[0] << " <input_file> <output_file>\n";
        return 1;
    }

    ifstream fin(argv[1]);
    if (!fin)
    {
        cerr << "Error: Cannot open input file " << argv[1] << "\n";
        return 1;
    }

    ofstream fout(argv[2]);
    if (!fout)
    {
        cerr << "Error: Cannot open output file " << argv[2] << "\n";
        return 1;
    }

    int k;
    if (!(fin >> k))
        return 0;

    vector<int> board(k * k);
    for (int i = 0; i < k * k; i++)
    {
        fin >> board[i];
    }

    if (!isSolvable(board, k))
    {
        fout << "Unsolvable puzzle\n";
        return 0;
    }

    HammingDistance hamming;
    ManhattanDistance manhattan;
    WeightedManhattanDistance weightedManhateen;
    EuclideanDistance euclidean;
    LinearConflict linearConflict;
    CustomHeuristic custom;

    searchResult result = aStarSearch(board, k, weightedManhateen, 1.0);
    printPath(fout, result.goalNode, k);

    return 0;
}