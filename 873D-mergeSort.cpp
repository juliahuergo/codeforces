#include <iostream>
#include <vector>

using namespace std;

void unMerge(vector<int>& permutation, int l, int r, int& cont) {
	if (r - l <= 1 || cont < 2)
		return;
	
	int mid = (l + r) / 2;
	swap(permutation[mid - 1], permutation[mid]);
	cont -= 2;

	unMerge(permutation, l, mid, cont);
	unMerge(permutation, mid, r, cont);
}

int main() {
	int n, k;
	cin >> n >> k;

	if (k % 2 == 0) {
		cout << -1 << "\n"; //bc each call inside unMerge creates 2 (+we need to count the root call)
		return 0;
	}
	
	vector<int> permutation;
	for (int i = 1; i <= n; i++)
		permutation.push_back(i);

	int aux = k - 1;
	unMerge(permutation, 0, n, aux);

	if (aux == 0) {
		for (int i = 0; i < permutation.size(); i++) {
			cout << permutation[i];
			if (i != permutation.size() - 1)
				cout << " ";
		}
	}
	else
		cout << -1;

	cout << "\n";

	return 0;
}