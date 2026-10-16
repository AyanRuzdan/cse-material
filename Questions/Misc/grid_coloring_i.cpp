#include <bits/stdc++.h>
using namespace std;
int main() {
  int m, n;
  cin >> n >> m;
  vector<string> orig(n);
  vector<string> res(n, string(m, ' '));
  for (int i = 0; i < n; i++) {
    cin >> orig[i];
  }
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      bool used[4] = {};
      used[orig[i][j] - 'A'] = true;
      if (i > 0)
        used[res[i - 1][j] - 'A'] = true;
      if (j > 0)
        used[res[i][j - 1] - 'A'] = true;
      for (int k = 0; k < 4; k++) {
        if (!used[k]) {
          res[i][j] = k + 'A';
          break;
        }
      }
    }
  }
  for (auto row : res) {
    for (auto item : row)
      cout << item;
    cout << endl;
  }
  return 0;
}
