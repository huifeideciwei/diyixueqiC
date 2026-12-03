//#define _CRT_SECURE_NO_WARNINGS
//#include <stdio.h>
//
//int main(void)
//{
//	int t;
//	scanf("%d", &t);
//
//	while (t--)
//	{
//		long long n;
//		scanf("%lld", &n);
//
//		long long inner = n > 2 ? n - 2 : 0;
//		printf("%lld\n", n * n * n - inner * inner * inner);
//	}
//
//	return 0;
//}
//#define _CRT_SECURE_NO_WARNINGS
//#include <stdio.h>
//
//int main(void)
//{
//	int n, m;
//	int maxDifficulty = 0;
//	int maxAbility = 0;
//
//	scanf("%d %d", &n, &m);
//
//	for (int i = 0; i < n; i++)
//	{
//		int difficulty;
//		scanf("%d", &difficulty);
//		if (difficulty > maxDifficulty)
//			maxDifficulty = difficulty;
//	}
//
//	for (int i = 0; i < m; i++)
//	{
//		int ability;
//		scanf("%d", &ability);
//		if (ability > maxAbility)
//			maxAbility = ability;
//	}
//
//	if (maxDifficulty > maxAbility)
//		printf("YES\n");
//	else
//		printf("NO\n");
//
//	return 0;
//}
//#define _CRT_SECURE_NO_WARNINGS
//#include <stdio.h>
//
//int main(void)
//{
//	int t;
//	scanf("%d", &t);
//
//	while (t--)
//	{
//		int n;
//		char s[200005];
//		scanf("%d %s", &n, s);
//
//		int count[26] = { 0 };
//		for (int i = 0; i < n; i++)
//			count[s[i] - 'a']++;
//
//		for (int i = 0; i < 25; i++)
//		{
//			count[i + 1] += count[i] / 2;
//			count[i] %= 2;
//		}
//
//		printf("%s\n", count[25] >= 2 ? "YES" : "NO");
//	}
//
//	return 0;
//}

//#define _CRT_SECURE_NO_WARNINGS
//#include <stdio.h>
//
//#if 0
//int parent[5005];
//
//int findRoot(int x)
//{
//	if (parent[x] != x)
//		parent[x] = findRoot(parent[x]);
//	return parent[x];
//}
//
//void unite(int a, int b)
//{
//	int rootA = findRoot(a);
//	int rootB = findRoot(b);
//	if (rootA != rootB)
//		parent[rootA] = rootB;
//}
//
//int main(void)
//{
//	int t;
//	scanf("%d", &t);
//
//	while (t--)
//	{
//		int n, m, r;
//		int bombs[5005], pigs[5005];
//		scanf("%d %d %d", &n, &m, &r);
//
//		for (int i = 0; i < n; i++)
//		{
//			scanf("%d", &bombs[i]);
//			parent[i] = i;
//		}
//		for (int i = 0; i < m; i++)
//			scanf("%d", &pigs[i]);
//
//		for (int i = 0; i < n; i++)
//		{
//			for (int j = i + 1; j < n; j++)
//			{
//				int distance = bombs[i] - bombs[j];
//				if (distance < 0)
//					distance = -distance;
//				if (distance <= r)
//					unite(i, j);
//			}
//		}
//
//		int minPig = pigs[0], maxPig = pigs[0];
//		for (int i = 1; i < m; i++)
//		{
//			if (pigs[i] < minPig) minPig = pigs[i];
//			if (pigs[i] > maxPig) maxPig = pigs[i];
//		}
//
//		int minBomb[5005], maxBomb[5005];
//		for (int i = 0; i < n; i++)
//		{
//			minBomb[i] = 100000;
//			maxBomb[i] = -100000;
//		}
//		for (int i = 0; i < n; i++)
//		{
//			int root = findRoot(i);
//			if (bombs[i] < minBomb[root]) minBomb[root] = bombs[i];
//			if (bombs[i] > maxBomb[root]) maxBomb[root] = bombs[i];
//		}
//
//		int canExplodeAll = 0;
//		for (int i = 0; i < n; i++)
//		{
//			if (findRoot(i) == i &&
//				minBomb[i] - r <= minPig && maxBomb[i] + r >= maxPig)
//			{
//				canExplodeAll = 1;
//				break;
//			}
//		}
//
//		printf("%s\n", canExplodeAll ? "YES" : "NO");
//	}
//
//	return 0;
//}
//#endif
//
//int price[200005];
//long long prefixGain[200005];
//
//int main(void)
//{
//	int t;
//	scanf("%d", &t);
//
//	while (t--)
//	{
//		int n, q;
//		scanf("%d %d", &n, &q);
//
//		for (int i = 1; i <= n; i++)
//			scanf("%d", &price[i]);
//
//		prefixGain[1] = 0;
//		for (int i = 2; i <= n; i++)
//		{
//			int gain = price[i] - price[i - 1];
//			if (gain < 0)
//				gain = 0;
//			prefixGain[i] = prefixGain[i - 1] + gain;
//		}
//
//		while (q--)
//		{
//			int L, R;
//			scanf("%d %d", &L, &R);
//			printf("%lld\n", (long long)price[L] + prefixGain[R] - prefixGain[L]);
//		}
//	}
//
//	return 0;
//}
