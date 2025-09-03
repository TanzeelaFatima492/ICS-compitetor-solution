

#include <bits/stdc++.h>
using namespace std;

vector<int> cake_calculator(int flour, int sugar) {
    const int flourNeeded = 100;
    const int sugarNeeded = 50;
    // maximum cakes deterministically:
    int cakes = min(flour / flourNeeded, sugar / sugarNeeded);
    int flourLeft = flour - cakes * flourNeeded;
    int sugarLeft = sugar - cakes * sugarNeeded;
    return {cakes, flourLeft, sugarLeft};
}

// Example usage with simple I/O:
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int flour, sugar;
    // Example: read two integers from input
    // Input format (example): "250 180"
    if (!(cin >> flour >> sugar)) {
        cerr << "Please provide two integers: flour sugar value in nubmer\n";
        return 1;
    }

    vector<int> res = cake_calculator(flour, sugar);
    cout << "Cakes: " << res[0] << "\n";
    cout << "Remaining flour: " << res[1] << "\n";
    cout << "Remaining sugar: " << res[2] << "\n";

    return 0;
}
