#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int swappingPairs(vector<int>& permutation, int left, int right) {
	if (right - left + 1 == 2) {
		if (abs(permutation[left] - permutation[right]) != 1) {
			return -1;
		}
		if (permutation[left] > permutation[right]) {
			swap(permutation[left], permutation[right]);
			return 1;
		}
		return 0;
	}

	int ans = 0, leftAns, rightAns;
	int mid = left + (right - left) / 2;

	leftAns = swappingPairs(permutation, left, mid); 
	if (leftAns == -1) return -1;
	ans += leftAns; 

	rightAns = swappingPairs(permutation, mid + 1, right);
	if (rightAns == -1) return -1;
	ans += rightAns;

	if (abs(permutation[left] - permutation[mid + 1]) != mid - left + 1) { 
		return -1; 
	}
	if (permutation[left] > permutation[mid + 1]) {
		
		for (int i = 0; i < mid - left + 1; i++)
			swap(permutation[left + i], permutation[mid + 1 + i]);
			
		ans += 1;
	}
	return ans;
}

void masha() {
	int m;
	cin >> m;

	vector<int> permutation(m);
	for (int i = 0; i < m; i++) {
		cin >> permutation[i];
	}

	cout << swappingPairs(permutation, 0, m - 1) << "\n";

}

int main() {
	int nCases;
	cin >> nCases;
	for (int i = 0; i < nCases; i++)
		masha();
}