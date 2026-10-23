#include <chrono>
#include <print>

using namespace std;
using namespace std::chrono;

int main() {
  auto tp = system_clock::now();
  println("{:%Y-%m-%d %H:%M:%S}", tp);
}
