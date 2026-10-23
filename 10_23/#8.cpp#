#include <chrono>
#include <future>
#include <print>
#include <thread>
#include <vector>

using namespace std;

int Fibonacci(int n) {
  if (n == 0) {
    return 0;
  }
  if (n == 1) {
    return 1;
  }
  vector<int> fib_array(n + 1);
  fib_array[0] = 0;
  fib_array[1] = 1;
  for (int i = 2; i <= n; ++i) {
    fib_array[i] = fib_array[i - 1] + fib_array[i - 2];
  }
  return fib_array[n];
}

int main() {
  packaged_task task{Fibonacci};
  auto myFuture{task.get_future()};
  jthread my_thread{std::move(task), 20};
  int result{myFuture.get()};

  println("Result: {}", result);
}
