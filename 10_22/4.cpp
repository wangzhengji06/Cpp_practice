#include <chrono>
#include <print>

using namespace std;
using namespace std::chrono;
int main() {
  auto start{high_resolution_clock::now()};
  auto end{high_resolution_clock::now()};
  auto diff{end - start};
  println("Total: {}", duration<double, ratio<1>>{diff});
}
