#include <iostream>
#include <vector>

using namespace std;
int k;
long long ans = 0;

void dfs(int node, int parent, const vector<vector<int>>& adj, vector<vector<int>>& dp) {
	dp[node][0]++; //it's at distance 1 from itself
	for (int neigh : adj[node]) {
		if (neigh == parent)
			continue;
		dfs(neigh, node, adj, dp);
		//COUNTING
		for (int i = 0; i < k; i++)
			ans += 1LL * dp[node][k - i - 1] * dp[neigh][i];
		//MERGING
		for (int i = 1; i <= k; i++) {
			dp[node][i] += dp[neigh][i - 1];
		}
	}
}


void distinctPairsOfDistK() {
	int n;
	cin >> n >> k;

	vector<vector<int>> edges(n + 1);
	int a, b;
	for (int i = 0; i < n-1; i++) {
		cin >> a >> b;
		edges[a].push_back(b);
		edges[b].push_back(a);
	}

	vector<vector<int>> dp(n + 1, vector<int>(k+1, 0)); 
	//dp[u][d] = #nodes at dist d (in edges) from u

	dfs(1, 0, edges, dp);

	cout << ans << "\n";
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	distinctPairsOfDistK();
}