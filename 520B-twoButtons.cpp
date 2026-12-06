#include <iostream>
#include <queue>
#include <unordered_set>

using namespace std;

int twoButtons(int start, int end) {
	queue<pair<int, int>> q;
	unordered_set<int> seen;
	q.push({ end, 0 });

	while (!q.empty()) {
		auto [num, moves] = q.front();
		q.pop();
		if (num == start) return moves;

		if (num % 2 == 0 && !seen.contains(num/2)) { 
			q.push({ num / 2, moves + 1 });
			seen.insert(num / 2);
		}
		if (!seen.contains(num+1)) { 
			q.push({ num + 1, moves + 1 });
			seen.insert(num + 1);
		}
	}
}

int main() {
	int n, m;
	cin >> n >> m;

	cout << twoButtons(n, m) << "\n";

	return 0;
}