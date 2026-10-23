#include <mutex>
#include <thread>

using namespace std;

static int counter;

int main() {
  mutex my_mutex;
  thread job1{[&]() {
    for (int i = 0; i < 10000; ++i) {
      lock_guard lock{my_mutex};
      ++counter;
    }
  }};
  thread job2{[&]() {
    for (int i = 0; i < 10000; ++i) {
      lock_guard lock{my_mutex};
      ++counter;
    }
  }};

  job1.join();
  job2.join();
}
