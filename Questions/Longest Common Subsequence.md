## Question Statement

Given two strings `text1` and `text2`, return the length of their longest common subsequence. If there is no common subsequence, return 0.
> A subsequence of a string is a new string generated from the original string with some characters (can be none) deleted without changing the relative order of the remaining characters.

For example, "ace" is a subsequence of "abcde".
A common subsequence of two strings is a subsequence that is common to both strings.
## Examples
Example 1:
>Input: text1 = "abcde", text2 = "ace" 
>Output: 3  
>Explanation: The longest common subsequence is "ace" and its length is 3.

Example 2:
>Input: text1 = "abc", text2 = "abc"
>Output: 3
>Explanation: The longest common subsequence is "abc" and its length is 3.

Example 3:
>Input: text1 = "abc", text2 = "def"
>Output: 0
>Explanation: There is no such common subsequence, so the result is 0.

## Intuition
For two text strings we start from the end of the strings with pointers assumed i and j. Defining solve(i,j) as the LCS between text1\[0...i\] and text2\[0...j\] there can be three cases.
### Case 1: The characters match `text1[i] == text2[j]`
```cpp
if (text1[i] == text2[i]){
	return 1 + solve(i-1, j-1);
}
```
If we find a common character then we do a plus 1 to our total result and recur with moving both pointers backward so that now we are doing a LCS for reduced word length for both texts.
### Case 2: The characters do not match `text1[i] != text2[j]`
```cpp
if (tex1[i] != text2[j]){
	return max(solve(i-1,j), solve(i, j-1))
}
```
Since we do not know reducing which string's pointer will yield the better LCS we call the solve recur for both strings and return the max of the return values.
### Case 3: At least one of the strings is exhausted
```cpp
if (i < 0 || j < 0) return 0;
```
If either string is empty there cannot be a proper subsequence hence we need to return 0 value.
## Recursion Tree & Overlapping Subproblems
Plain recursion will make the time complexity reach up to $O(2^{m+n})$ and different branches of the recursion tree will eventually solve the same overlapping subproblems hence increasing time coomplexity.
## Approach 1: Memoization (Top-Down DP)
Memoization keeps the same recursion logic but avoids recomputing the same problems again.
We need to maintain a DP table dp\[m]\[n] initially filled with invalid values (here -1). 
- `-1` then not calculated yet
- `>= 0` already calculated and stored
## Code
```cpp
int solve(int i, int j, const string &text1, const string &text2,
          vector<vector<int>> &dp) {
  if (i < 0 || j < 0)
    return 0;
  if (dp[i][j] != -1)
    return dp[i][j];
  if (text1[i] == text2[j])
    return dp[i][j] = 1 + solve(i - 1, j - 1, text1, text2, dp);
  return dp[i][j] = max(solve(i - 1, j, text1, text2, dp),
                        solve(i, j - 1, text1, text2, dp));
}
int lcs(string text1, string text2) {
  int m = text1.size(), n = text2.size();
  vector<vector<int>> dp(m, vector<int>(n, -1));
  return solve(m - 1, n - 1, text1, text2, dp);
}
```
 Time Complexity: $O(n \cdot m)$
 Space Complexity: $O(n \cdot m) + O(n + m)$ (DP table + recursion stack)
## Approach 2: Tabulation (Bottom-Up DP)
Now instead of starting from the end of the string we can start from the starting of the strings and build by finding smaller prefixes and adding to them.
Shift indices by 1 so `dp[i][j]` represents LCS of length `text1[0...i-1]` and `text2[0...j-1]`. The extra row `0` and column `0` represent empty strings. 
-  Matching letters will give `dp[i][j] = 1 + dp[i-1][j-1]`. 1 more than diagonal because now both pointers are supposed to move forward in case of a match.
- Mismatch will give `dp[i][j] = max(dp[i-1][j],dp[i][j-1])` so that either of the cases can be taken and then maxed to give the proper value in the cell (i,j).

Every cell depends on the top, left, and diagonal values so it is always required to move from top to bottom and left to right.
## Code
```cpp
int lcs(string text1, string text2) {
  int m = text1.size(), n = text2.size();
  vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
  for (int i = 1; i <= m; i++) {
    for (int j = 1; j <= n; j++) {
      if (text1[i - 1] == text2[j - 1])
        dp[i][j] = 1 + dp[i - 1][j - 1];
      else
        dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
    }
  }
  return dp[m][n];
}
```
Time Complexity: $O(n \cdot m)$
Space Complexity: $O(n \cdot m)$
## Approach 3: Space Optimization
If we look into the Tabulation approach we will observe that we only always require the previous row to continue, hence a single row is enough.
Rows before `i-1` are never needed again, so we only maintain two 1D arrays `prev` and `curr` of size `m + 1`, assigning `prev = curr` after completing each row.
## Code
```cpp
int lcs(string text1, string text2) {
  int m = text1.size(), n = text2.size();
  vector<int> prev(n + 1, 0);
  vector<int> curr(n + 1, 0);
  for (int i = 1; i <= m; i++) {
    fill(curr.begin(), curr.end(), 0);
    for (int j = 1; j <= n; j++) {
      if (text1[i - 1] == text2[j - 1])
        curr[j] = 1 + prev[j - 1];
      else
        curr[j] = max(prev[j], curr[j - 1]);
    }
    prev = curr;
  }
  return prev[n];
}
```
Time Complexity: $O(n \cdot m)$
Space Complexity: $O(m)$ (or $O(\min(n, m))$ if you iterate over the longer string and size `prev`/`curr` to the shorter string)
Tags: [[Dynamic Programming]], [[Strings]]