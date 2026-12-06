#include <iostream>
#include <vector>
#include <queue>

using namespace std;

const vector<pair<int, int>> dirs = { {1, 0}, {-1, 0}, {0, 1}, {0, -1} };

int largestLake(int i, int j, int rows, int cols, vector<vector<int>>& grid) {
	int volume = grid[i][j];
	grid[i][j] = -1; // marking it as seen
	queue<pair<int, int>> q;
	q.push({ i, j });

	while (!q.empty()) {
		int iCurr = q.front().first, jCurr = q.front().second; 
		q.pop();

		for (auto [dr, dc] : dirs) {
			int r = iCurr + dr, c = jCurr + dc;
			if (r < 0 || r >= rows || c < 0 || c >= cols || grid[r][c] == -1 || grid[r][c] == 0) continue;
			volume += grid[r][c];
			q.push({ r, c });
			grid[r][c] = -1;
		}
	}
	

	return volume;
}

void lakes() {
	int rows, cols;
	cin >> rows >> cols;

	vector<vector<int>> grid(rows, vector<int>(cols));
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			cin >> grid[i][j];
		}
	}

	int ans = 0;
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			if(grid[i][j] > 0)
				ans = max(ans, largestLake(i, j, rows, cols, grid));
		}
	}

	cout << ans << "\n";
}

int main() {
	int nCases;
	cin >> nCases;
	for (int i = 0; i < nCases; i++) lakes();
	return 0;
}