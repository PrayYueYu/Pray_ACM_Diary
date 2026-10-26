#include <bits/stdc++.h>
using namespace std;

using int64 = long long;
using i128 = __int128_t;

int64 countLE(const vector<int64>& a, int64 x) {
    return upper_bound(a.begin(), a.end(), x) - a.begin();
}


bool query(int64 mid, const vector<int64>& a, int64& total) {
    cout << "? " << mid << '\n' << flush;
    cout << countLE(a, mid) << '\n' << flush;
    string broadcastLine;
    string totalLine;

    getline(cin, broadcastLine);
    getline(cin, totalLine);

    total = stoll(totalLine);
    return true;
}

int main(int argc, char* argv[]) {
    int id = (argc > 1) ? atoi(argv[1]) : 0;

    int64 n;
    if (!(cin >> n)) return 0;

    vector<int64> a(static_cast<size_t>(n));
    for (int64& x : a) cin >> x;

    int64 All;
    cin >> All;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (id == 0) {
        int64 left = numeric_limits<int64>::min();
        int64 right = numeric_limits<int64>::max();

        int64 need = All / 2 + 1;

        while (left < right) {
            i128 mid128 = static_cast<i128>(left) +
                          (static_cast<i128>(right) - static_cast<i128>(left)) / 2;
            int64 mid = static_cast<int64>(mid128);

            int64 total;
            query(mid, a, total);

            if (total >= need) right = mid;
            else left = mid + 1;
        }

        cout << "! " << left << '\n' << flush;
        string finalBroadcast;
        if (!getline(cin, finalBroadcast)) return 0;

        cout << left << '\n' << flush;
    } else {
        string line;
        while (getline(cin, line)) {
            istringstream iss(line);
            char op;
            int64 x;
			iss >> op >> x;

            if (op == '?') {
                cout << countLE(a, x) << '\n' << flush;
            } else if (op == '!') {
                cout << x << '\n' << flush;
                break;
            }
        }
    }

    return 0;
}
