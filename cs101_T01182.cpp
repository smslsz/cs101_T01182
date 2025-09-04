#include <iostream>
using namespace std;
const int N = 500005;
int parent[N], weight[N] = {};

int find(int x) {
	if (parent[x] == x) { return x; }
	else {
		int root = find(parent[x]);//递归查询
		weight[x] += weight[parent[x]];/*从根回到子叠加权重，
		在带权并查集中，weight[x] 通常表示节点 x 相对于其直接父节点的权重（或差值）当进行路径压缩时，
		节点 x 的父节点会被直接设置为根节点，因此需要更新 x 相对于新父节点（即根节点）的权重
		*/
		return parent[x] = root;
	}
}

void combine(int x, int y) {
	int rx = find(x);
	int ry = find(y);
	if (rx != ry) {
		parent[rx] = ry;
		return;
	}
}

int main() {
	int n, k, lie = 0;
	cin >> n >> k;
	for (int i = 1; i <= n; i++) {
		parent[i] = i;
	}

	while (k--) {
		int z, x, y;
		cin >> z >> x >> y;
		if (x > n || y > n) {
			lie++;
			continue;
		}
		int rx = find(x);
		int ry = find(y);
		switch (z) {
		case 1:
			if (rx == ry && (weight[x] - weight[y] + 6) % 3 != 0) {
				lie++;
				break;
			}
			else {
				if (rx != ry) {/*若不在同一棵树，那么必定是真话*/
					combine(x, y);
					weight[rx] = (weight[y] - weight[x] + 3) % 3;
					/* 
					恒等式wx+wrx=wy mod3，因为combine函数把y当作x的父亲，
					而x和y相对于新树根（rooty）的weight要保持一致（二者为同类）
					所以要满足x到原先的树根wx+树根rootx到新树根rooty的weight == y到树根rooty的权重
					即上述恒等式
					*/
					break;
				}
				break;
			}
		case 2:
			if (x == y) {
				lie++;
				break;
			}
			else {
				if (rx != ry || (rx == ry && (weight[x] - weight[y] + 6) % 3 == 1)) {
					combine(x, y);
					weight[rx] = (weight[y] - weight[x] + 1 + 9) % 3;
					break;
				}
				else {
					lie++;
					break;
				}
			}
		}
	}
	cout << lie << endl;
	return 0;
}