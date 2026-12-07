#include <iostream>
#include <vector>
#include <stack>

using namespace std;

int dfs(int m, int cont, int node, const vector<vector<int>>& edges, const vector<int>& a) {
	if (cont > m) 
		return 0;
	if (edges[node].size() == 0) //leaf node w cont <= m
		return 1;
	int ans = 0;
	for (int child : edges[node]) {
		if (a[child] == 0)
			ans += dfs(m, 0, child, edges, a);
		else
			ans += dfs(m, cont + a[child], child, edges, a);
	}

	return ans;
}

int iterative_dfs(int n, int m, int cont, int root, const vector<vector<int>>& edges, const vector<int>& a) {
	vector<bool> visited(n + 1, false);
	stack<pair<int, int>> q;
	q.push({ root, a[root]});
	visited[root] = true;
	int ans = 0;

	while (!q.empty()) {
		auto [node, cont] = q.top();
		q.pop();
		if (cont > m)
			continue;
		if (edges[node].size() == 1 && node != root) {
			ans += 1;
			continue;
		}

		for (int child : edges[node]) {
			if (visited[child]) continue;
			visited[child] = true;
			if (a[child] == 0) //breaks the "consecutive" cats streak
				q.push({ child, 0 });
			else
				q.push({ child, cont + 1 });
		}
	}

	return ans;
}

void kefa() {
	int n, m;
	cin >> n >> m;

	vector<int> a(n+1, 0);
	for (int i = 1; i <= n; i++)
		cin >> a[i]; 

	vector<vector<int>> edges(n + 1, vector<int>(0));
	int u, v;
	for (int i = 0; i < n - 1; i++) {
		cin >> u >> v;
		edges[u].push_back(v);
		edges[v].push_back(u);
	}

	//cout << dfs(m, 0, 1, edges, a) << "\n";
	cout << iterative_dfs(n, m, 0, 1, edges, a) << "\n";
}

int main() {
	kefa();
	return 0;
}