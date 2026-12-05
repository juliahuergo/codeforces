#include <iostream>
#include <vector>
#include <cmath>

using namespace std;
//(minutes del point <= al query) 
// + distancia al siguiente * 
// (minutos hasta la siguiente /distancia entre ambos points)

void casoDePrueba() {
	int end, nPoints, nQueries;
	cin >> end >> nPoints >> nQueries;

	vector<int> points(nPoints+1);
	points[0] = 0;
	for (int i = 1; i < nPoints+1; i++) {
		cin >> points[i];
	}

	vector<int> minutes(nPoints+1);
	minutes[0] = 0;
	for (int i = 1; i < nPoints+1; i++) {
		cin >> minutes[i];
	}

	vector<int> queries(nQueries);
	for (int i = 0; i < nQueries; i++)
		cin >> queries[i];

	for (int i = 0; i < nQueries; i++) {
		int query = queries[i];
		long long ans;
		
		if (query == 0) {
			ans = minutes[0];
		}
		else if (query == end)
			ans = minutes[nPoints];

		else {
			int left = 0, right = nPoints;

			while (left <= right) {
				int mid = (left + right) / 2;
				if (points[mid] > query) {
					right = mid - 1;
				}
				else if (points[mid] < query) {
					left = mid + 1;
				}
				else {
					right = mid;
					break;
				}
			}

			int distPQ = query - points[right];
			int timePP = minutes[right + 1] - minutes[right];
			int distPP = points[right + 1] - points[right];
			ans = minutes[right] + (1LL * distPQ * timePP / distPP);

		}
		
		if (i != nQueries - 1)
			cout << ans << " ";
		else
			cout << ans;
	}
	cout << "\n";
}

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	int nCases;
	cin >> nCases;
	for (int i = 0; i < nCases; i++)
		casoDePrueba();
}
