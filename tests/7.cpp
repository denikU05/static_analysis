#include <bits/stdc++.h>
using namespace std;


int qd(int n, vector<int> &a)
{
	vector<vector<int>> mp(2 * n + 1);
	for (int i = 0; i < n; i++)
	{
		if (a[i] <= 2 * n)
		{
			mp[a[i]].push_back(i);
		}
	}

	int count = 0;
	for (int ai = 1; ai * ai <= n; ai++)
	{
		if (mp[ai].empty())
			continue;

		for (int aj = ai; ai * aj <= n; aj++)
		{
			if (mp[aj].empty())
				continue;

			int diff = ai * aj;


			for (int i : mp[ai])
			{

				int j1 = i + diff;
				if (j1 < n && a[j1] == aj)
					count++;

				if (ai != aj)
				{
					int j2 = i - diff;
					if (j2 >= 0 && a[j2] == aj)
						count++;
				}
			}
		}
	}
	return count;
}
int main()
{
	int t;
	cin >> t;
	while (t--)
	{
		int n;
		cin >> n;
		vector<int> a(n);
		for (int i = 0; i < n; i++)
			cin >> a[i];

		cout << qd(n, a) << '\n';
	}
	return 0;
}