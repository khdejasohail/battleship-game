#include <iostream>
using namespace std;

const int MAX = 10;

void intro() {
    cout << "=========================================\n";
    cout << "\n~~~ BATTLESHIP GAME ~~~\n\n";
    cout << "=========================================\n";
    cout << "\n";
    cout << "|\\___/|\n";
    cout << "| o o | READY FOR WAR!\n";
    cout << "( T )\n";
    cout << "/--m-m-------------------\\\n";
    cout << "~~~~/__________________________\\~~~~\n\n";
    cout << "=========================================\n\n";
}

void clearScreen() {
    for (int i = 0; i < 50; i++)
        cout << "\n";
}

void showGrid(char grid[MAX][MAX], int size, bool reveal) {
    cout << "  ";
    for (int c = 0; c < size; c++)
        cout << c << " ";
    cout << endl;

    for (int r = 0; r < size; r++) {
        cout << r << " ";
        for (int c = 0; c < size; c++) {
            if (!reveal && grid[r][c] == 'S')
                cout << ". ";
            else
                cout << grid[r][c] << " ";
        }
        cout << endl;
    }
}

void showLives(int lives, int maxLives) {
    cout << "Lives: [";
    for (int i = 0; i < maxLives; i++) {
        if (i < lives)
            cout << "";
        else
            cout << "x";
    }
    cout << "] " << lives << "/" << maxLives << "\n";
}

int main() {
    intro();

    int size;
    while (true) {
        cout << "Enter grid size (5 to 10): ";
        cin >> size;
        if (size >= 5 && size <= 10)
            break;
        cout << "Invalid grid size. Must be between 5 and 10.\n";
    }

    char grid[MAX][MAX];
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            grid[i][j] = '.';

    int ships = size / 2;
    cout << "Grid Size: " << size << "x" << size << endl;
    cout << "Ships to place: " << ships << endl;
    cout << "\nPLAYER 1 - Place Your Ships\n";

    for (int s = 0; s < ships; s++) {
        int length = (s % 3) + 2;
        int row, col, dir;

        while (true) {
            showGrid(grid, size, true);
            cout << "\nShip " << s + 1 << " (size = " << length << ")\n";
            cout << "Enter row, column, direction (0=Horizontal, 1=Vertical): ";
            cin >> row >> col >> dir;

            if (row < 0 || col < 0 || (dir != 0 && dir != 1)) {
                cout << "Invalid input. No negative numbers and direction must be 0 or 1.\n";
                continue;
            }
            if (row >= size || col >= size) {
                cout << "Out of bounds. Try again.\n";
                continue;
            }

            bool valid = true;

            if (dir == 0) {
                if (col + length > size) {
                    valid = false;
                } else {
                    for (int i = 0; i < length; i++)
                        if (grid[row][col + i] != '.')
                            valid = false;
                }
                if (valid) {
                    for (int i = 0; i < length; i++)
                        grid[row][col + i] = 'S';
                    break;
                }
            } else {
                if (row + length > size) {
                    valid = false;
                } else {
                    for (int i = 0; i < length; i++)
                        if (grid[row + i][col] != '.')
                            valid = false;
                }
                if (valid) {
                    for (int i = 0; i < length; i++)
                        grid[row + i][col] = 'S';
                    break;
                }
            }

            cout << "Invalid placement. Ship doesn't fit or overlaps. Try again.\n";
        }
    }

    clearScreen();
    cout << "PLAYER 2 - Attack Time!\n";
    cout << "Find and sink all ships!\n\n";

    int hits = 0;
    int misses = 0;
    int totalShipParts = 0;

    // Lives system: 10 lives for 5x5, +2 for each extra row/col
    int maxLives = 10 + (size - 5) * 2;
    int lives = maxLives;

    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            if (grid[i][j] == 'S')
                totalShipParts++;

    while (hits < totalShipParts && lives > 0) {
        clearScreen();
        cout << "PLAYER 2 - Attack!\n";
        cout << "Hits: " << hits << " / " << totalShipParts << "   Misses: " << misses << "\n";
        showLives(lives, maxLives);
        cout << "\n";
        showGrid(grid, size, false);

        int row, col;
        cout << "\nEnter attack row and column: ";
        cin >> row >> col;

        if (row < 0 || col < 0) {
            cout << "No negative numbers allowed. Press enter to try again.";
            continue;
        }
        if (row >= size || col >= size) {
            cout << "Out of bounds. Press enter to try again.";
            continue;
        }

        if (grid[row][col] == 'S') {
            grid[row][col] = 'X';
            hits++;
            clearScreen();
            cout << "PLAYER 2 - Attack!\n";
            cout << "Hits: " << hits << " / " << totalShipParts << "   Misses: " << misses << "\n";
            showLives(lives, maxLives);
            cout << "\n";
            showGrid(grid, size, false);
            cout << "\n*** HIT at (" << row << ", " << col << ")! ***\n";
            cout << "Press enter to continue...";
            cin.ignore();
            cin.get();
        } else if (grid[row][col] == '.') {
            grid[row][col] = 'O';
            misses++;
            lives--;   // lose a life on miss
            clearScreen();
            cout << "PLAYER 2 - Attack!\n";
            cout << "Hits: " << hits << " / " << totalShipParts << "   Misses: " << misses << "\n";
            showLives(lives, maxLives);
            cout << "\n";
            showGrid(grid, size, false);
            cout << "\n--- MISS at (" << row << ", " << col << "). ---\n";
            if (lives == 0) {
                cout << "\n!!! NO LIVES LEFT - GAME OVER !!!\n";
            }
            cout << "Press enter to continue...";
            cin.ignore();
            cin.get();
        } else {
            cout << "\nAlready attacked this cell! Choose another.\n";
            cout << "Press enter to continue...";
            cin.ignore();
            cin.get();
        }
    }

    clearScreen();

    if (lives == 0) {
        // Game over - lives ran out
        cout << "\n========== GAME OVER! ==========\n\n";
        cout << "You ran out of lives! The ships survived!\n\n";
        showGrid(grid, size, true);   // reveal ships on loss
        cout << "\nHits:   " << hits << endl;
        cout << "Misses: " << misses << endl;
        cout << "Lives left: 0/" << maxLives << "\n";
    } else {
        // Victory - all ships sunk
        cout << "\n========== ALL SHIPS SUNK! ==========\n\n";
        showGrid(grid, size, true);
        cout << "\nHits:   " << hits << endl;
        cout << "Misses: " << misses << endl;
        cout << "Lives left: " << lives << "/" << maxLives << "\n";

        double accuracy = (double)hits / (hits + misses) * 100;
        cout << "Accuracy: " << accuracy << "%\n";
    }

    cout << "\n======================================\n";

    return 0;
}
