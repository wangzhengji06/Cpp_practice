#include <atomic>
#include <print>
#include <thread>

using namespace std;

atomic<int> counter = 0;

int main() {
  thread job{[]() { ++counter; }};

  thread job2{[]() { ++counter; }};

  thread job3{[]() { ++counter; }};

  thread job4{[]() { ++counter; }};

  thread job5{[]() { ++counter; }};

  job.join();
  job2.join();
  job3.join();
  job4.join();
  job5.join();

  println("{}", counter.load());
}
