#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
	int n;
	cin >> n;
	vector<int> prices(n);
	for (int i = 0; i < n; i++)
		cin >> prices[i];

	sort(prices.begin(), prices.end()); 

	int q;
	cin >> q;
	int coins;
	for (int i = 0; i < q; i++) {
		cin >> coins;

		int left = 0, right = n - 1, shops = 0; 

		while (left <= right) {
			int mid = (left + right) / 2;

			if (prices[mid] <= coins) {
				shops += (mid - left + 1);
				left = mid + 1;
			}
			else {
				right = mid - 1;
			}
		}

		cout << shops << "\n";
	}

	return 0;
}