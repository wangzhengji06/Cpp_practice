#include <chrono>
#include <print>

using namespace std;
using namespace std::chrono;

int main() {
  auto s1 = system_clock::now();
  auto s2 = system_clock::now();
  auto system_diff = s2 - s1;

  auto t1 = steady_clock::now();
  auto t2 = steady_clock::now();
  auto steady_diff = t2 - t1;

  println("system_diff: {}", duration<double, ratio<1>>{system_diff});
  println("steady_diff: {}", duration<double, ratio<1>>{steady_diff});
}
