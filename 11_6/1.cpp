
#include <iostream>
#include <vector>
using namespace std;

constexpr long long MOD = 1'000'000'007LL;

long long mod_pow(long long a, long long e) {
  long long res = 1;
  while (e > 0) {
    if (e & 1)
      res = res * a % MOD;
    a = a * a % MOD;
    e >>= 1;
  }
  return res;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cin >> n;

  vector<long long> a(n);
  for (auto &x : a)
    cin >> x;

  // 每4轮可以合并成一次组合数运算
  int k = (n - 1) / 4;
  int t = 2 * k;
  int r = n - 4 * k;

  // 预处理阶乘及逆元阶乘
  vector<long long> fact(t + 1, 1);
  vector<long long> invFact(t + 1, 1);

  for (int i = 1; i <= t; ++i)
    fact[i] = fact[i - 1] * i % MOD;

  invFact[t] = mod_pow(fact[t], MOD - 2);

  for (int i = t; i >= 1; --i)
    invFact[i - 1] = invFact[i] * i % MOD;

  // 一次性完成前4k轮，剩余1~4个元素
  vector<long long> b(r, 0);

  for (int j = 0; j <= t; ++j) {
    long long c = fact[t] * invFact[j] % MOD * invFact[t - j] % MOD;

    for (int i = 0; i < r; ++i)
      b[i] = (b[i] + c * a[i + 2 * j]) % MOD;
  }

  // 最后最多3轮，直接展开
  long long ans;

  if (r == 1)
    ans = b[0];
  else if (r == 2)
    ans = b[0] + b[1];
  else if (r == 3)
    ans = b[0] + 2 * b[1] - b[2];
  else
    ans = b[0] - b[1] + b[2] - b[3];

  cout << (ans % MOD + MOD) % MOD << '\n';
}
