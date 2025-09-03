// Problem D: Word Search Puzzle (C++)

#include <bits/stdc++.h>
using namespace std;

using Grid = vector<vector<char>>;

struct Dir { int dr, dc; };
const vector<Dir> directions = {
    {0,1},  // right
    {0,-1}, // left
    {1,0},  // down
    {-1,0}, // up
    {1,1},  // down-right
    {1,-1}, // down-left
    {-1,1}, // up-right
    {-1,-1} // up-left
};

bool can_place(const Grid &g, const string &w, int r, int c, const Dir &d) {
    int n = 10;
    for (int i = 0; i < (int)w.size(); ++i) {
        int rr = r + i * d.dr;
        int cc = c + i * d.dc;
        if (rr < 0 || rr >= n || cc < 0 || cc >= n) return false;
        if (g[rr][cc] != '.' && g[rr][cc] != w[i]) return false;
    }
    return true;
}

void place_word(Grid &g, const string &w, int r, int c, const Dir &d) {
    for (int i = 0; i < (int)w.size(); ++i) {
        int rr = r + i * d.dr;
        int cc = c + i * d.dc;
        g[rr][cc] = w[i];
    }
}

Grid create_crossword(vector<string> words) {
    const int n = 10;
    Grid grid(n, vector<char>(n, '.'));

    // Shuffle word order to help packing
    random_device rd;
    mt19937 gen(rd());
    shuffle(words.begin(), words.end(), gen);

    uniform_int_distribution<int> posDist(0, n-1);
    uniform_int_distribution<int> dirDist(0, (int)directions.size()-1);

    for (const string &word : words) {
        bool placed = false;
        // Try several attempts per word
        for (int attempt = 0; attempt < 200 && !placed; ++attempt) {
            int r = posDist(gen);
            int c = posDist(gen);
            Dir d = directions[dirDist(gen)];
            if (can_place(grid, word, r, c, d)) {
                place_word(grid, word, r, c, d);
                placed = true;
            }
        }
        // If not placed after attempts, try deterministic scan fallback
        if (!placed) {
            for (int r = 0; r < n && !placed; ++r) {
                for (int c = 0; c < n && !placed; ++c) {
                    for (const Dir &d : directions) {
                        if (can_place(grid, word, r, c, d)) {
                            place_word(grid, word, r, c, d);
                            placed = true;
                            break;
                        }
                    }
                }
            }
        }
        // If still not placed, word is too long or grid is full — skip (rare).
        if (!placed) {
            // As a fallback we could resize grid or break. For this problem, just continue.
            cerr << "Warning: Could not place word: " << word << "\n";
        }
    }

    // Fill remaining cells with random uppercase letters
    uniform_int_distribution<int> letterDist(0, 25);
    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < n; ++c) {
            if (grid[r][c] == '.') {
                grid[r][c] = char('A' + letterDist(gen));
            }
        }
    }

    return grid;
}

// Example I/O driver: read words from input (one per line), end with an empty line or EOF.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> words;
    string line;
    // Input format: number of words N, followed by N words (no spaces in words).
    // Example:
    // 3
    // LEARNING
    // SCIENCE
    // FUN
    
    cout << "Enter number and put on that range of word:";
    int N;
    if (!(cin >> N)) {
        cerr << "Provide number of words followed by each word.\n";
        return 1;
    }
    words.reserve(N);
    for (int i = 0; i < N; ++i) {
        string w;
        cin >> w;
        // Convert to uppercase and remove non-alpha if needed
        for (char &ch : w) ch = toupper(ch);
        words.push_back(w);
    }

    Grid g = create_crossword(words);
    // Print 10x10 grid
    for (int r = 0; r < 10; ++r) {
        for (int c = 0; c < 10; ++c) {
            cout << g[r][c] << ' ';
        }
        cout << '\n';
    }
    return 0;
}
