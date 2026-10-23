#include <print>
#include <thread>

using namespace std;

int main() {
  thread job1{[]() { println("Hello from thread1"); }};
  thread job2{[]() { println("Hello from thread2"); }};
  thread job3{[]() { println("Hello from thread3"); }};

  job1.join();
  job2.join();
  job3.join();
}
