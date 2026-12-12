#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> x, y;

double best = DBL_MAX;
double curr_cost = 0.0;
vector<bool> has_team;

void search(int t) {
    if(t == n) {
        best = curr_cost;
        return;
    }

    int i = 0;
    while(has_team[i]) i++;

    has_team[i] = true;

    for(int j = 0; j < 2 * n; j++) {
        if(has_team[j]) continue;

        double cost = hypot(x[i] - x[j], y[i] - y[j]);

        if(curr_cost + cost >= best) continue;

        has_team[j] = true;
        curr_cost += cost;

        search(t + 1);

        has_team[j] = false;
        curr_cost -= cost;
    }

    has_team[i] = false;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int c = 0;

    while(cin >> n) {
        if(n == 0) break;

        x.assign(2 * n, 0);
        y.assign(2 * n, 0);
        has_team.assign(2 * n, false);

        for(int i = 0; i < 2 * n; i++) {
            string name;
            cin >> name >> x[i] >> y[i];
        }

        search(0);

        cout << "Case " << ++c << ": " << fixed << setprecision(2) << best << '\n';

        best = DBL_MAX;
        curr_cost = 0.0;
    }
}
