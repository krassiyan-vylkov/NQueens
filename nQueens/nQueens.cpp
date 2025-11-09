#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <chrono>

const int stepsMultiplier = 3;


int getColWithMaxConf(std::vector<int>& queensPositions, std::vector<int>& queensPerRow,
    std::vector<int>& queensPerPrimaryDiagonal, std::vector<int>& queensPerSecondaryDiagonal, int chessBoardSize) {
    int maxConf = 0;

    for (int column = 0; column < chessBoardSize; column++) {
        int currConflicts = queensPerRow[queensPositions[column]] + queensPerPrimaryDiagonal[queensPositions[column] + column] +
            queensPerSecondaryDiagonal[column - queensPositions[column] + chessBoardSize - 1] - 3;
        if (currConflicts > maxConf) {
            maxConf = currConflicts;
        }
    }

    std::vector<int> candidates;
    for (int column = 0; column < chessBoardSize; column++) {
        int currConflicts = queensPerRow[queensPositions[column]] + queensPerPrimaryDiagonal[queensPositions[column] + column] +
            queensPerSecondaryDiagonal[column - queensPositions[column] + chessBoardSize - 1] - 3;
        if (currConflicts == maxConf) {
            candidates.push_back(column);
        }
    }

    int chooseRandomColumn = rand() % candidates.size();
    return candidates[chooseRandomColumn];

}

int getRowWithMinConf(std::vector<int>& queensPositions, std::vector<int>& queensPerRow, std::vector<int>& queensPerPrimaryDiagonal,
    std::vector<int>& queensPerSecondaryDiagonal, int chessBoardSize, int selectedQueenColumn) {

    int minConf = chessBoardSize;

    for (int row = 0; row < chessBoardSize; row++) {
        int currConflicts = queensPerRow[row] + queensPerPrimaryDiagonal[row + selectedQueenColumn] +
            queensPerSecondaryDiagonal[selectedQueenColumn - row + chessBoardSize - 1];
        if (currConflicts < minConf) {
            minConf = currConflicts;
        }
    }

    std::vector<int> candidateRows;
    for (int row = 0; row < chessBoardSize; row++) {
        int currConflicts = queensPerRow[row] + queensPerPrimaryDiagonal[row + selectedQueenColumn] +
            queensPerSecondaryDiagonal[selectedQueenColumn - row + chessBoardSize - 1];
        if (currConflicts == minConf) {
            candidateRows.push_back(row);
        }
    }

    int chooseRandomRow = rand() % candidateRows.size();
    return candidateRows[chooseRandomRow];

}

void printBoard(std::vector<int>& queensPositions) {
    std::cout << "[" << queensPositions[0];
    for (int i = 1; i < queensPositions.size(); i++) {
        std::cout << ", " << queensPositions[i];
    }
    std::cout << "]";
}

bool isSolved(std::vector<int>& queensPositions, std::vector<int>& queensPerRow, std::vector<int>& queensPerPrimaryDiagonal,
    std::vector<int>& queensPerSecondaryDiagonal, int chessBoardSize) {
    for (int column = 0; column < chessBoardSize; column++) {
        int currConflicts = queensPerRow[queensPositions[column]] + queensPerPrimaryDiagonal[queensPositions[column] + column] +
            queensPerSecondaryDiagonal[column - queensPositions[column] + chessBoardSize - 1] - 3;
        if (currConflicts != 0) {
            return false;
        }
    }
    return true;
}

void solve(const int chessBoardSize) {
    std::vector<int> queensPositions(chessBoardSize, 0);
    std::vector<int> queensPerRow(chessBoardSize, 0);
    std::vector<int> queensPerPrimaryDiagonal(chessBoardSize* 2 - 1, 0);
    std::vector<int> queensPerSecondaryDiagonal(chessBoardSize * 2 - 1, 0);

    for (int column = 0; column < chessBoardSize; column++) {
        int assignRow = rand() % chessBoardSize;
        queensPositions[column] = assignRow;
        queensPerRow[assignRow]++;
        queensPerPrimaryDiagonal[assignRow + column]++;
        queensPerSecondaryDiagonal[column - assignRow + chessBoardSize - 1]++;
    }

    for (int i = 0; i < stepsMultiplier * chessBoardSize; i++) {

        if (isSolved(queensPositions, queensPerRow, queensPerPrimaryDiagonal, queensPerSecondaryDiagonal, chessBoardSize)) {
            const char* fmiTimeOnly = std::getenv("FMI_TIME_ONLY=1");
            if (fmiTimeOnly == nullptr) {
                printBoard(queensPositions);
            }
            break;
        }

        int candidateColumn = getColWithMaxConf(queensPositions, queensPerRow, queensPerPrimaryDiagonal, queensPerSecondaryDiagonal, chessBoardSize);
        int candidateRow = getRowWithMinConf(queensPositions, queensPerRow, queensPerPrimaryDiagonal, queensPerSecondaryDiagonal, chessBoardSize, candidateColumn);

        int oldRow = queensPositions[candidateColumn];
        queensPositions[candidateColumn] = candidateRow;
        queensPerRow[oldRow]--;
        queensPerRow[candidateRow]++;
        queensPerPrimaryDiagonal[oldRow + candidateColumn]--;
        queensPerPrimaryDiagonal[candidateRow + candidateColumn]++;
        queensPerSecondaryDiagonal[candidateColumn - oldRow + chessBoardSize - 1]--;
        queensPerSecondaryDiagonal[candidateColumn - candidateRow + chessBoardSize - 1]++;
    }

    if (!isSolved(queensPositions, queensPerRow, queensPerPrimaryDiagonal, queensPerSecondaryDiagonal, chessBoardSize)) {
        solve(chessBoardSize);
    }
}

int main()
{
    int chessBoardSize;
    std::cin >> chessBoardSize;
    srand(time(0));

    if (chessBoardSize > 1 && chessBoardSize < 4) {
        std::cout << -1;
    }else{
        solve(chessBoardSize);
    }

    return 0;
}
