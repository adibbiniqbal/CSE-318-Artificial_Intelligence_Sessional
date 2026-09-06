#include <bits/stdc++.h>
using namespace std;

const int PLAYER1_STORE = 6;
const int PLAYER2_STORE = 13;
const int TOTAL_PITS = 14;

struct GameState
{
	vector<int> board;
	bool isPlayer1Turn;
	int p1ExtraMoves, p2ExtraMoves, p1StonesCaptured, p2StonesCaptured;
	GameState()
	{
		board = {4, 4, 4, 4, 4, 4, 0, 4, 4, 4, 4, 4, 4, 0};
		isPlayer1Turn = true;
		p1ExtraMoves = 0;
		p2ExtraMoves = 0;
		p1StonesCaptured = 0;
		p2StonesCaptured = 0;
	}
};

class HeuristicStrategy
{
public:
	virtual int evaluate(const GameState &state, bool maxPlayer) = 0;
	virtual void print(ostream &os) const = 0;

	friend ostream &operator<<(ostream &os, const HeuristicStrategy &heuristic)
	{
		heuristic.print(os);
		return os;
	}
};

class Heuristic1 : public HeuristicStrategy
{
	int evaluate(const GameState &state, bool maxPlayer) override
	{
		int p1Store = state.board[PLAYER1_STORE];
		int p2Store = state.board[PLAYER2_STORE];
		return maxPlayer ? (p1Store - p2Store) : (p2Store - p1Store);
	}
	void print(ostream &os) const override
	{
		os << "(stones_in_my_storage - stones_in_opponents_storage)";
	}
};

class Heuristic2 : public HeuristicStrategy
{
protected:
	int w1, w2;

public:
	Heuristic2(int weight1 = 1, int weight2 = 1) : w1(weight1), w2(weight2) {}
	int evaluate(const GameState &state, bool maxPlayer) override
	{
		int myStore = maxPlayer ? state.board[PLAYER1_STORE] : state.board[PLAYER2_STORE];
		int oppStore = maxPlayer ? state.board[PLAYER2_STORE] : state.board[PLAYER1_STORE];

		int myStones = 0, oppStones = 0;
		int myStart = maxPlayer ? 0 : 7;
		int oppStart = maxPlayer ? 7 : 0;

		for (int i = 0; i < 6; i++)
		{
			myStones += state.board[myStart + i];
			oppStones += state.board[oppStart + i];
		}

		return w1 * (myStore - oppStore) + w2 * (myStones - oppStones);
	}
	void print(ostream &os) const override
	{
		os << "W1 = " << w1 << " * (stones_in_my_storage - stones_in_opponents_storage) + W2 = " << w2 << " * (stones_on_my_side - stones_on_opponents_side)";
	}
};

class Heuristic3 : public Heuristic2
{
protected:
	int w3;

public:
	Heuristic3(int weight1 = 1, int weight2 = 1, int weight3 = 2) : Heuristic2(weight1, weight2), w3(weight3) {}
	int evaluate(const GameState &state, bool maxPlayer) override
	{
		int baseEval = Heuristic2::evaluate(state, maxPlayer);
		int myExtraMoves = maxPlayer ? state.p1ExtraMoves : state.p2ExtraMoves;
		return baseEval + w3 * myExtraMoves;
	}
	void print(ostream &os) const override
	{
		os << "W1 = " << w1 << " * (stones_in_my_storage - stones_in_opponents_storage) + W2 = " << w2 << " * (stones_on_my_side - stones_on_opponents_side) + W3 = " << w3 << " * (additional_move_earned)";
	}
};

class Heuristic4 : public Heuristic3
{
protected:
	int w4;

public:
	Heuristic4(int weight1 = 1, int weight2 = 1, int weight3 = 2, int weight4 = 3) : Heuristic3(weight1, weight2, weight3), w4(weight4) {}
	int evaluate(const GameState &state, bool maxPlayer) override
	{
		int baseEval = Heuristic3::evaluate(state, maxPlayer);
		int myCaptured = maxPlayer ? state.p1StonesCaptured : state.p2StonesCaptured;
		return baseEval + w4 * myCaptured;
	}
	void print(ostream &os) const override
	{
		os << "W1 = " << w1 << " * (stones_in_my_storage - stones_in_opponents_storage) + W2 = " << w2 << " * (stones_on_my_side - stones_on_opponents_side) + W3 = " << w3 << " * (additional_move_earned) + W4 = " << w4 << " * (stones_captured)";
	}
};

class Heuristic5 : public HeuristicStrategy
{
public:
	int evaluate(const GameState &state, bool maxPlayer) override
	{
		int myStart = maxPlayer ? 0 : 7;
		int oppStart = maxPlayer ? 7 : 0;

		int myFurthest = -1;
		int oppFurthest = -1;

		for (int i = 0; i < 6; i++)
		{
			if (state.board[myStart + i] > 0)
				myFurthest = i;

			if (state.board[oppStart + i] > 0)
				oppFurthest = i;
		}

		return myFurthest - oppFurthest;
	}

	void print(ostream &os) const override
	{
		os << "(furthest_valid_pit_of_my_side - furthest_valid_pit_of_opponents_side)";
	}
};

class Heuristic6 : public HeuristicStrategy
{
	int calculateCloseStones(const GameState &state, int start)
	{
		int result = 0;

		for (int i = 0; i < 6; i++)
			result += (i + 1) * state.board[start + i];

		return result;
	}

public:
	int evaluate(const GameState &state, bool maxPlayer) override
	{
		int myStart = maxPlayer ? 0 : 7;
		int oppStart = maxPlayer ? 7 : 0;

		int myCloseStones = calculateCloseStones(state, myStart);
		int oppCloseStones = calculateCloseStones(state, oppStart);

		return myCloseStones - oppCloseStones;
	}

	void print(ostream &os) const override
	{
		os << "(weighted_stones_close_to_my_storage - weighted_stones_close_to_opponents_storage)";
	}
};

class Mancala
{
private:
	int orginalMoves, orderedMoves;
public:

	bool isGameOver(const GameState &state)
	{
		bool p1Empty = true, p2Empty = true;
		for (int i = 0; i < 6; i++)
		{
			if (state.board[i] > 0)
				p1Empty = false;
			if (state.board[7 + i] > 0)
				p2Empty = false;
		}
		return p1Empty || p2Empty;
	}

	vector<int> getValidMoves(const GameState &state)
	{
		vector<int> moves;
		int start = state.isPlayer1Turn ? 0 : 7;
		for (int i = 0; i < 6; i++)
		{
			if (state.board[start + i] > 0)
				moves.push_back(start + i);
		}
		return moves;
	}

	GameState makeMove(const GameState &state, int pitIdx)
	{
		GameState newState = state;
		bool isP1 = state.isPlayer1Turn;
		int stones = newState.board[pitIdx];
		newState.board[pitIdx] = 0;
		int currentIdx = pitIdx;
		while (stones > 0)
		{
			currentIdx = (currentIdx + 1) % TOTAL_PITS;
			if ((isP1 && currentIdx == PLAYER2_STORE) || (!isP1 && currentIdx == PLAYER1_STORE))
				continue;
			newState.board[currentIdx]++;
			stones--;
		}
		bool extraTurn = false;
		if ((isP1 && currentIdx == PLAYER1_STORE) || (!isP1 && currentIdx == PLAYER2_STORE))
		{
			extraTurn = true;
			if (isP1)
				newState.p1ExtraMoves++;
			else
				newState.p2ExtraMoves++;
		}
		else if (((isP1 && currentIdx >= 0 && currentIdx < 6) || (!isP1 && currentIdx >= 7 && currentIdx < 13)) && newState.board[currentIdx] == 1)
		{
			int oppositeIdx = 12 - currentIdx;
			int oppStones = newState.board[oppositeIdx];
			if (oppStones > 0)
			{
				newState.board[oppositeIdx] = 0;
				int storeIdx = isP1 ? PLAYER1_STORE : PLAYER2_STORE;
				int totalCaptured = 1 + oppStones;
				newState.board[storeIdx] += totalCaptured;
				newState.board[currentIdx] = 0;

				if (isP1)
					newState.p1StonesCaptured += totalCaptured;
				else
					newState.p2StonesCaptured += totalCaptured;
			}
		}
		newState.isPlayer1Turn = extraTurn ? isP1 : !isP1;
		return newState;
	}

	GameState finalizeGame(const GameState &state)
	{
		GameState finalState = state;
		int p1Remaining = 0, p2Remaining = 0;
		for (int i = 0; i < 6; i++)
		{
			p1Remaining += finalState.board[i];
			p2Remaining += finalState.board[7 + i];
			finalState.board[i] = 0;
			finalState.board[7 + i] = 0;
		}
		finalState.board[PLAYER1_STORE] += p1Remaining;
		finalState.board[PLAYER2_STORE] += p2Remaining;
		return finalState;
	}

	int minimax(const GameState &state, int depth, int alpha, int beta, bool maxPlayer, HeuristicStrategy &strategy)
	{
		if (depth == 0 || isGameOver(state))
		{
			GameState evalState = isGameOver(state) ? finalizeGame(state) : state;
			return strategy.evaluate(evalState, maxPlayer);
		}

		vector<int> validMoves = getValidMoves(state);
		if (validMoves.empty())
		{
			GameState evalState = finalizeGame(state);
			return strategy.evaluate(evalState, maxPlayer);
		}

		if (state.isPlayer1Turn == maxPlayer)
		{
			int maxEval = INT_MIN;
			for (int move : validMoves)
			{
				GameState res = makeMove(state, move);
				int eval = minimax(res, depth - 1, alpha, beta, maxPlayer, strategy);
				maxEval = max(maxEval, eval);
				alpha = max(alpha, eval);
				if (beta <= alpha)
					break;
			}
			return maxEval;
		}
		else
		{
			int minEval = INT_MAX;
			for (int move : validMoves)
			{
				GameState res = makeMove(state, move);
				int eval = minimax(res, depth - 1, alpha, beta, maxPlayer, strategy);
				minEval = min(minEval, eval);
				beta = min(beta, eval);
				if (beta <= alpha)
					break;
			}
			return minEval;
		}
	}

	int minimaxOrdered(const GameState &state, int depth, int alpha, int beta, bool maxPlayer, HeuristicStrategy &strategy)
	{
		if (depth == 0 || isGameOver(state))
		{
			GameState evalState = isGameOver(state) ? finalizeGame(state) : state;
			return strategy.evaluate(evalState, maxPlayer);
		}

		vector<int> validMoves = getValidMoves(state);
		if (validMoves.empty())
		{
			GameState evalState = finalizeGame(state);
			return strategy.evaluate(evalState, maxPlayer);
		}

		vector<pair<int, GameState>> movesEval;

		for(int move: validMoves){
			GameState res = makeMove(state, move);
			int eval = minimax(res, depth - 1, alpha, beta, maxPlayer, strategy);
			movesEval.push_back({eval, res});
		}

		if (state.isPlayer1Turn == maxPlayer)
		{
			sort(movesEval.begin(), movesEval.end());
			int maxEval = INT_MIN;
			for (auto move : movesEval)
			{
				// GameState res = makeMove(state, move);
				// int eval = minimax(res, depth - 1, alpha, beta, maxPlayer, strategy);
				maxEval = max(maxEval, move.first);
				alpha = max(alpha, move.first);
				if (beta <= alpha)
					break;
			}
			return maxEval;
		}
		else
		{
			sort(movesEval.rbegin(), movesEval.rend());
			int minEval = INT_MAX;
			for (auto move : movesEval)
			{
				// GameState res = makeMove(state, move);
				// int eval = minimax(res, depth - 1, alpha, beta, maxPlayer, strategy);
				minEval = min(minEval, move.first);
				beta = min(beta, move.first);
				if (beta <= alpha)
					break;
			}
			return minEval;
		}
	}

	GameState iterativeDeepeningBestMoveResult(const GameState &state, int maxDepth, HeuristicStrategy &strategy)
	{
		GameState bestResult = state;
		bool maxPlayer = state.isPlayer1Turn;
		bool found = false;
		for (int currentDepth = 1; currentDepth <= maxDepth; currentDepth++)
		{
			int bestScore = INT_MIN;
			GameState currentBestResult = state;
			vector<int> validMoves = getValidMoves(state);
			if (validMoves.empty())
				break;
			for (int move : validMoves)
			{
				GameState res = makeMove(state, move);
				orginalMoves++;
				int score = minimax(res, currentDepth - 1, INT_MIN, INT_MAX, maxPlayer, strategy);
				if (score > bestScore)
				{
					bestScore = score;
					currentBestResult = res;
					found = true;
				}
			}
			if (found)
				bestResult = currentBestResult;
		}
		return bestResult;
	}

	GameState iterativeDeepeningBestMoveResultOrdered(const GameState &state, int maxDepth, HeuristicStrategy &strategy)
	{
		GameState bestResult = state;
		bool maxPlayer = state.isPlayer1Turn;
		bool found = false;
		for (int currentDepth = 1; currentDepth <= maxDepth; currentDepth++)
		{
			int bestScore = INT_MIN;
			GameState currentBestResult = state;
			vector<int> validMoves = getValidMoves(state);
			if (validMoves.empty())
				break;
			for (int move : validMoves)
			{
				GameState res = makeMove(state, move);
				orderedMoves++;
				int score = minimaxOrdered(res, currentDepth - 1, INT_MIN, INT_MAX, maxPlayer, strategy);
				if (score > bestScore)
				{
					bestScore = score;
					currentBestResult = res;
					found = true;
				}
			}
			if (found)
				bestResult = currentBestResult;
		}
		return bestResult;
	}

	

	void runSimulation(int totalGames, int maxDepth, bool player1First, HeuristicStrategy &p1Strategy, HeuristicStrategy &p2Strategy)
	{
		orginalMoves = 0;
		orderedMoves = 0;
		int p1Wins = 0, p2Wins = 0, draws = 0;
		for (int game = 0; game < totalGames; game++)
		{
			GameState state;
			state.isPlayer1Turn = player1First;
			while (!isGameOver(state))
			{
				vector<int> validMoves = getValidMoves(state);
				if (validMoves.empty())
					break;

				GameState res;
				if (state.isPlayer1Turn)
					res = iterativeDeepeningBestMoveResult(state, maxDepth, p1Strategy);
				else
					res = iterativeDeepeningBestMoveResult(state, maxDepth, p2Strategy);
				state = res;
			}

			if (isGameOver(state))
				state = finalizeGame(state);
			int p1Score = state.board[PLAYER1_STORE], p2Score = state.board[PLAYER2_STORE];

			if (p1Score > p2Score)
				p1Wins++;
			else if (p2Score > p1Score)
				p2Wins++;
			else
				draws++;
			player1First = !player1First;
		}

		cout << "Simulation Result (" << totalGames << " Games)" << endl;
		cout << "Player 1 (Max) Heuristic: " << p1Strategy << endl;
		cout << "Player 2 (Min) Heuristic: " << p2Strategy << endl;
		cout << "Player 1 Wins: " << p1Wins << endl;
		cout << "Player 2 Wins: " << p2Wins << endl;
		cout << "Draws: " << draws << endl;
		cout << "Moves in original: " << orginalMoves << endl << endl;
	}

	void runSimulationOrdered(int totalGames, int maxDepth, bool player1First, HeuristicStrategy &p1Strategy, HeuristicStrategy &p2Strategy)
	{
		int p1Wins = 0, p2Wins = 0, draws = 0;
		for (int game = 0; game < totalGames; game++)
		{
			GameState state;
			state.isPlayer1Turn = player1First;
			while (!isGameOver(state))
			{
				vector<int> validMoves = getValidMoves(state);
				if (validMoves.empty())
					break;

				GameState res;
				if (state.isPlayer1Turn)
					res = iterativeDeepeningBestMoveResultOrdered(state, maxDepth, p1Strategy);
				else
					res = iterativeDeepeningBestMoveResultOrdered(state, maxDepth, p2Strategy);
				state = res;
			}

			if (isGameOver(state))
				state = finalizeGame(state);
			int p1Score = state.board[PLAYER1_STORE], p2Score = state.board[PLAYER2_STORE];

			if (p1Score > p2Score)
				p1Wins++;
			else if (p2Score > p1Score)
				p2Wins++;
			else
				draws++;
			player1First = !player1First;
		}

		cout << "Simulation Result (" << totalGames << " Games)" << endl;
		cout << "Player 1 (Max) Heuristic: " << p1Strategy << endl;
		cout << "Player 2 (Min) Heuristic: " << p2Strategy << endl;
		cout << "Player 1 Wins: " << p1Wins << endl;
		cout << "Player 2 Wins: " << p2Wins << endl;
		cout << "Draws: " << draws << endl;
		cout << "Moves in ordered: " << orderedMoves << endl << endl;
	}
};

int main()
{
	Heuristic1 h1;
	Heuristic2 h2(5, 1);
	Heuristic3 h3(5, 1, 3);
	Heuristic4 h4(5, 1, 3, 2);
	Heuristic5 h5;
	Heuristic6 h6;
	Mancala mancala;

	vector<HeuristicStrategy *> heuristics = {&h1, &h2, &h3, &h4, &h5, &h6};
	// for (int i = 0; i < heuristics.size(); i++)
	// {
	// 	for (int j = 0; j < heuristics.size(); j++)
	// 	{
	// 		mancala.runSimulation(100, 4, true, *heuristics[i], *heuristics[j]);
	// 	}
	// }

	mancala.runSimulation(1, 4, true, h1, h3);
	mancala.runSimulationOrdered(1, 4, true, h1, h3);

}