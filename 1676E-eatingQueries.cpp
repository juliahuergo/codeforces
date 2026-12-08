#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void nCandies() {
	int n, q;
	cin >> n >> q;

	vector<int> candies(n);
	for (int i = 0; i < n; i++)
		cin >> candies[i];

	sort(candies.rbegin(), candies.rend()); // 9 5 4 4 3 3 1 1 
	for (int i = 1; i < n; i++) {
		candies[i] += candies[i - 1]; // 9 14 18 22 25 28 29 30
	}

	int quant; // 30
	for (int i = 0; i < q; i++) {
		cin >> quant; 
		int left = 0, right = n - 1; // 7
		int ans = 0;
		while (left <= right) {  // 7 <= 7
			int mid = (left + right) / 2; // 7
			if (candies[mid] > quant) // 30
				right = mid - 1;
			else if (candies[mid] < quant) // 30
				left = mid + 1;
			else {
				ans = mid + 1;
				break; 
			}
				
		}
		if (ans == 0) {
			if (left + 1 <= n)
				cout << left + 1 << "\n";
			else
				cout << -1 << "\n";
		}	
		
		else {
			cout << ans << "\n"; 
		}
			
	}
}

int main() {
	int nCases;
	cin >> nCases;
	for (int i = 0; i < nCases; i++)
		nCandies();
	return 0;
}