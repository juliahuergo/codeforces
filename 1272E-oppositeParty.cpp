#include <iostream>
#include <queue>
#include <vector>

using namespace std;

const int MAX_DIM = 2e5 + 1;

void nearestOpp(int n) {
	int arr[MAX_DIM];
	for (int i = 1; i <= n; i++)
		cin >> arr[i];

	//1) Save reversed graph
	vector<vector<int>> reversedAdj(n+1, vector<int>(0));
	
	for (int i = 1; i <= n; i++) { //from index to index
		int pos1 = i - arr[i], pos2 = i + arr[i];
		if (pos1 >= 1) {
			reversedAdj[pos1].push_back(i);
		}
		if (pos2 <= n) {
			reversedAdj[pos2].push_back(i); 
		}
	}

	vector<int> ans(n + 1, -1);

	//2) BFS: from even to odd
	vector<int> dist(n + 1, -1); 
	queue<pair<int, int>> q; //queue of indices
	for (int i = 1; i <= n; i++) {
		if (arr[i] % 2 == 0) {
			dist[i] = 0;
			q.push({ i, 0 });
		}
	}

	while (!q.empty()) {
		auto [u, moves] = q.front(); q.pop();
		for (int v : reversedAdj[u]) {
			if (dist[v] != -1) continue;
			dist[v] = dist[u] + 1;
			q.push({ v, moves + 1 });
			
		}
	}

	for (int i = 1; i <= n; i++) {
		if (arr[i] % 2 != 0 && dist[i] != -1)
			ans[i] = dist[i];
	}


	//3) BFS: from odd to even
	dist.assign(n + 1, -1); 
	for (int i = 1; i <= n; i++) {
		if (arr[i] % 2 != 0) {
			dist[i] = 0;
			q.push({ i, 0 });
		}
	}

	while (!q.empty()) {
		auto [u, moves] = q.front(); q.pop();
		for (int v : reversedAdj[u]) {
			if (dist[v] != -1) continue;
			dist[v] = dist[u] + 1;
			q.push({ v, moves + 1 });

		}
	}

	for (int i = 1; i <= n; i++) {
		if (arr[i] % 2 == 0 && dist[i] != -1)
			ans[i] = dist[i];
	}
	
	for (int i = 1; i <= n; i++) {
		cout << ans[i];
		if (i != n)
			cout << " ";
		else
			cout << "\n";
	}
}

int main() {
	int n;
	cin >> n;
	nearestOpp(n);
}